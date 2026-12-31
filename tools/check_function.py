"""One-command exact candidate check. Compiler and emulator details stay behind this API."""
from names import read_source_text, read_source, source_path, split_source_ref, identity as source_identity, mechanical
import argparse
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
from common import require,sha256,write_json,FormatError,json_bytes
from analysis_support import ROOT
from game_image import game
from recovery_state import evidence,recovery,LEDGER,save_rank,write_recovery
from compile_queue import compile_many
from compiler_oracle import PROFILES,identity
from recovery_transaction import ledger_lock
from function_compare import compare_function
from evidence_snapshot import scoped
from repo_paths import candidate_path,active_files


def validated_function(fid):
    import dead_code_extents
    root=dead_code_extents.replay_root(ROOT)
    ledger=dead_code_extents.current_analysis() or evidence();blob,model,_=game()
    require(sha256(blob)==ledger['game_sha256'],'stale function ledger: game changed')
    import curated_unreferenced_entries
    require(ledger.get('unreferenced_entry_identity',{})==curated_unreferenced_entries.identity(root),
            'stale uncalled entry input: run tools/function_census.py')
    import function_pointer_evidence
    require(not ledger.get('analysis_identity') or ledger.get('callback_reference_identity',{})==function_pointer_evidence.identity(root),
            'stale callback ABI evidence: run tools/function_census.py')
    f=next((f for f in ledger['functions'] if f['id']==fid),None)
    require(f is not None,'unknown function '+fid)
    h=next(h for h in model['hunks'] if h['number']==f['hunk'])
    raw=blob[h['content_offset']+f['start']:h['content_offset']+f['end']]
    require(raw.hex()==f['raw_bytes'] and sha256(raw)==f['sha256'],'function evidence bytes changed')
    require(f['size']==len(raw),'function extent inconsistent')
    if f['extent_status']=='CLOSED_CFG':
        # A closed CFG normally consists entirely of decoded instructions.
        # The census may also prove a bounded PC-relative switch table inside
        # the extent; that table is executable-control evidence but DATA, so
        # it must cover its exact bytes without pretending to be code.
        covered=[]
        for item in f['instructions']:
            covered.append((item['offset']-f['start'],item['offset']-f['start']+item['size'],'instruction'))
        for table in f.get('jump_tables',[]):
            covered.append((table['table_start']-f['start'],table['table_end']-f['start'],'proven jump table'))
        covered.sort()
        cursor=0
        for lo,hi,kind in covered:
            require(lo==cursor and hi>lo,'closed function has unaccounted or overlapping '+kind+' bytes')
            cursor=hi
        require(cursor==f['size'],'closed function has unaccounted bytes')
        require(not f['boundary_stops'] and not f['undecoded_gaps'] and f['return_sites'],'closed function evidence not complete')
    import dead_code_extents
    root=dead_code_extents.replay_root(ROOT)
    require(ledger.get('dead_code_input_identity',{})==dead_code_extents.identity(root),
            'stale dead-code input: run tools/function_census.py')
    return dead_code_extents.selected_view(f,ledger,blob,model,root),ledger


FULL_PASS=ROOT/'build/regression/full-pass.json'
CANONICAL_TIER=('tools/census.py --check','tools/hybrid_image.py --check','tools/type_evidence.py --check')
# Tools whose output is the function census (evidence/functions/ledger.json).
ANALYSIS_TOOLS=('analysis_support.py','audio_sequence_data.py','curated_unreferenced_entries.py',
                'dead_code_extents.py','function_census.py','function_pointer_evidence.py')
# Modules whose behavior decides acceptance: verifiers, validators, accounting
# and publishers. Their transitive tools/ imports form the acceptance path.
ACCEPTANCE_ROOTS=('check_function','check_unit','census','hybrid_image','recovery_evidence','boundary_refresh',
                  'type_evidence','behavioral','promote_batch','promote_asm','promote_data','promote_code_data',
                  'dead_code_promotion','recovery_transaction')


def acceptance_closure(root=ROOT):
    """Tool modules reachable by import from the acceptance roots (text scan, lazy imports included)."""
    import re
    names={p.stem for p in (root/'tools').glob('*.py')}
    deps={}
    for name in names:
        text=(root/'tools'/(name+'.py')).read_text(encoding='utf-8',errors='replace')
        found=set(re.findall(r'^\s*(?:from|import)\s+([A-Za-z_]\w*)',text,re.M))
        found|={m for line in re.findall(r'^\s*import\s+([^\n#]+)',text,re.M) for m in re.findall(r'[A-Za-z_]\w*',line)}
        deps[name]={d for d in found if d in names and d!=name}
    seen=set();todo=[r for r in ACCEPTANCE_ROOTS if r in names]
    while todo:
        n=todo.pop()
        if n in seen:continue
        seen.add(n);todo.extend(deps.get(n,()))
    return seen


def gate_plan(before,stamp,root=ROOT):
    """('FULL'|'SCOPED'|'CANONICAL', changed test files) for the current tools/tests state."""
    previous=stamp.get('inputs')
    if not isinstance(previous,dict):return 'FULL',[]
    changed={p for p in set(before)|set(previous) if before.get(p)!=previous.get(p)}
    if not changed:return 'CANONICAL',[]
    closure=acceptance_closure(root)
    for path in changed:
        if path.startswith('tools/') and Path(path).stem in closure:return 'FULL',[]
        if path in ('tests/conftest.py',):return 'FULL',[]
    import re
    tests={p for p in changed if p.startswith('tests/') and p in before}
    leaves={Path(p).stem for p in changed if p.startswith('tools/') and p in before}
    for test in (root/'tests').glob('test_*.py'):
        text=test.read_text(encoding='utf-8',errors='replace')
        if any(re.search(r'^\s*(?:from|import)\s+'+re.escape(m)+r'(?![A-Za-z0-9_])',text,re.M) for m in leaves):
            tests.add(test.relative_to(root).as_posix())
    return 'SCOPED',sorted(tests)


def regression_receipt(full=None):
    """Run the promotion gate in proportion to what changed since the last full pass.

    FULL: the two-phase suite, when any acceptance-path module (verifiers,
    validators, accounting, publishers and their transitive tools/ imports)
    or the test harness changed. SCOPED: only leaf tools or tests changed;
    re-prove canonical state and run the changed test modules. CANONICAL:
    tools/ and tests/ are byte-equal to the last full pass; re-prove canonical
    state. TALES_FULL_GATE=1 or full=True forces FULL; commits that change the
    acceptance path follow a full pass.
    """
    import os
    def inputs():
        paths=sorted(list(active_files(ROOT/'tools','.py'))+list(active_files(ROOT/'tests','.py')))
        return {p.relative_to(ROOT).as_posix():sha256(p.read_bytes()) for p in paths}
    before=inputs();input_sha256=sha256(json_bytes(before))
    try:stamp=json.loads(FULL_PASS.read_text())
    except (OSError,ValueError):stamp={}
    tier,tests=('FULL',[]) if full or os.environ.get('TALES_FULL_GATE')=='1' else gate_plan(before,stamp)
    if tier!='FULL':
        commands=[[sys.executable,*c.split()] for c in CANONICAL_TIER]
        if tests:commands.append([sys.executable,'-m','pytest','-q','-p','no:cacheprovider',*tests])
        results=[subprocess.run(command,cwd=ROOT,capture_output=True,text=True) for command in commands]
        output=''.join(result.stdout+result.stderr for result in results)
        require(all(result.returncode==0 for result in results),'promotion '+tier.lower()+' checks failed: '+output)
        require(inputs()==before,'regression suite inputs changed during execution; rerun verification')
        display=lambda command:'python '+' '.join(command[1:])
        return dict(command=' && '.join(display(c) for c in commands),passed=True,tier=tier,
                    output_sha256=sha256(output.encode()),input_sha256=input_sha256,
                    full_pass=dict(output_sha256=stamp.get('output_sha256'),input_sha256=stamp.get('input_sha256')))
    if importlib.util.find_spec('pytest') is not None and importlib.util.find_spec('xdist') is not None:
        commands=[
            [sys.executable,'-m','pytest','-n',os.environ.get('TALES_GATE_WORKERS','16'),'-q','-p','no:cacheprovider',
             '--dist=loadscope','-m','not regression_serial','tests'],
            [sys.executable,'-m','pytest','-q','-p','no:cacheprovider',
             '-m','regression_serial','tests'],
        ]
    else:
        commands=[[sys.executable,'-m','unittest','discover','-s','tests']]
    # Analysis tool hashes are provenance only. When an analysis tool changed
    # since the last full pass, re-derive the function census (about 4 min)
    # instead of trusting it; otherwise its inputs are unchanged.
    previous=stamp.get('inputs') if isinstance(stamp.get('inputs'),dict) else {}
    if any(before.get('tools/'+n)!=previous.get('tools/'+n) for n in ANALYSIS_TOOLS):
        commands.append([sys.executable,'tools/function_census.py','--check'])
    results=[subprocess.run(command,cwd=ROOT,capture_output=True,text=True) for command in commands]
    output=''.join(result.stdout+result.stderr for result in results)
    require(all(result.returncode==0 for result in results),
            'promotion regression tests failed: '+output)
    require(inputs()==before,'regression suite inputs changed during execution; rerun verification')
    display=lambda command:'python '+' '.join(command[1:])
    receipt=dict(command=' && '.join(display(command) for command in commands),passed=True,tier='FULL',
                 output_sha256=sha256(output.encode()),input_sha256=input_sha256)
    FULL_PASS.parent.mkdir(parents=True,exist_ok=True)
    FULL_PASS.write_text(json.dumps(dict(receipt,inputs=before),indent=1),encoding='utf-8')
    return receipt


def promotion_proof(fid,source,report,compiled,f,state,regression,canonical_ref=None):
    """Construct the existing individual proof without canonical writes."""
    source_hash=sha256(source.encode('ascii'))
    path=ROOT/'src/recovered'/f['node']/(fid+'.c')
    proof=dict(schema_version=1,id=fid,state=state,source=canonical_ref or str(path.relative_to(ROOT)).replace('\\','/'),source_sha256=source_hash,
        evidence_extent={k:f[k] for k in ('hunk','start','end','size','sha256','extent_status')},
        compiler=compiled['identity'],object_hash=compiled['contribution']['object_sha256'],
        artifacts=compiled['artifacts'],cache_key=compiled['cache_key'],
        verifier_identity={p:sha256((ROOT/'tools'/p).read_bytes()) for p in ('check_function.py','function_compare.py','compiler_oracle.py','runtime_arithmetic.py')},
        comparison=report,relocation_proof=report['relocation_proof'],dependencies=f['direct_callees'],
        data_ownership=(report['owned_code_data'] if state=='FUNCTION_WITH_DATA_MATCH'
                        else 'External references only; no candidate-owned data or padding omitted'),
        compiler_selection='Matching candidate; historical release remains ambiguous',
        regression=regression)
    return proof


def durable_unit(report):
    """Promote only the re-derivable inputs of an accepted unit from scratch."""
    import shutil
    report=dict(report)
    if report.get('proposer'):
        proposal=dict(report['proposer'])
        source=(ROOT/proposal['receipt']).resolve()
        if source.is_relative_to(ROOT/'build/recovery/proposals'):
            require(sha256(source.read_bytes())==proposal['receipt_sha256'],'proposal receipt changed before retention')
            dest=ROOT/'recovery/proposals'/source.relative_to(ROOT/'build/recovery/proposals')
            dest.parent.mkdir(parents=True,exist_ok=True)
            require(not dest.exists() or dest.read_bytes()==source.read_bytes(),'durable proposal identity collision')
            if not dest.exists():shutil.copyfile(source,dest)
            proposal['receipt']=dest.relative_to(ROOT).as_posix();report['proposer']=proposal
    name=report.get('complete_unit_receipt')
    if not name:return report
    path=(ROOT/name).resolve()
    if not path.is_relative_to(ROOT/'build/recovery/units'):return report
    require(sha256(path.read_bytes())==report['complete_unit_receipt_sha256'],'unit receipt changed before retention')
    unit=json.loads(path.read_text())
    # A unit with recorded behavioral dependencies is durable only for the
    # exact members it accepted (recovery_evidence re-proves both kinds).
    from acceptance import accepted_unit
    require(accepted_unit(unit,[report.get('id')],require_inexact=True),'only exact units or exact members can become durable')
    destination=ROOT/'recovery/units'/path.parent.relative_to(ROOT/'build/recovery/units')
    destination.mkdir(parents=True,exist_ok=True)
    inputs=[path,path.parent/'unit.c']
    if unit.get('object_groups'):
        inputs+=list((path.parent/'parts').glob('*.c'))
    for source in inputs:
        dest=destination/source.relative_to(path.parent);dest.parent.mkdir(parents=True,exist_ok=True)
        require(not dest.exists() or dest.read_bytes()==source.read_bytes(),'durable unit identity collision')
        if not dest.exists():shutil.copyfile(source,dest)
    return dict(report,complete_unit_receipt=(destination/'receipt.json').relative_to(ROOT).as_posix())


def promote(fid,source,report,compiled,f,state='FUNCTION_CODE_MATCH',replace_canonical=False,regression=None,canonical_ref=None):
    """Write canonical source and proof.  ``regression`` lets a complete
    multi-member unit share one suite run taken before its first write."""
    for other,item in recovery()['functions'].items():
        e=item['evidence_extent']
        require(other==fid or e['hunk']!=f['hunk'] or e['end']<=f['start'] or e['start']>=f['end'],
                'promotion would overlap canonical source ownership: '+other)
    if canonical_ref is not None:
        physical=source_path(ROOT,canonical_ref)
        require(physical.is_relative_to(ROOT/'src'),'canonical source must be under src/')
        own_name=split_source_ref(canonical_ref)[1]
        require(own_name is not None,'explicit canonical reference requires path#name')
        require(source_identity(own_name,ROOT)==mechanical(fid),'canonical module name does not identify the verified function')
        require(read_source_text(ROOT, canonical_ref, encoding='ascii')==source,'canonical module unit differs from verified candidate')
    if regression is None:regression=regression_receipt()
    require(regression.get('passed') is True,'promotion requires a passing regression receipt')
    r=recovery();prior=r['functions'].get(fid)
    source_hash=sha256(source.encode('ascii'))
    require(not prior or prior['source_sha256']==source_hash or replace_canonical,
            'already promoted with another source; preserve canonical source')
    require(not prior or prior['state']!='FUNCTION_WITH_DATA_MATCH' or state=='FUNCTION_WITH_DATA_MATCH',
            'replacement may not discard an existing owned CODE-data proof')
    report=durable_unit(report)
    proof=promotion_proof(fid,source,report,compiled,f,state,regression,canonical_ref)
    path=source_path(ROOT,proof['source'])
    receipt_path=ROOT/'recovery/proofs'/(fid+'.json')
    with ledger_lock(LEDGER):
        r=recovery()
        prior=r['functions'].get(fid)
        require(not prior or prior['source_sha256']==source_hash or replace_canonical,
                'already promoted with another source; preserve canonical source')
        require(not prior or prior['state']!='FUNCTION_WITH_DATA_MATCH' or state=='FUNCTION_WITH_DATA_MATCH',
                'replacement may not discard an existing owned CODE-data proof')
        for other,item in r['functions'].items():
            e=item['evidence_extent']
            require(other==fid or e['hunk']!=f['hunk'] or e['end']<=f['start'] or e['start']>=f['end'],
                    'promotion would overlap canonical source ownership: '+other)
        if canonical_ref is not None:
            require(read_source_text(ROOT, canonical_ref, encoding='ascii')==source,
                    'canonical module unit changed during publication')
        raw_proof=json_bytes(proof)
        r['functions'][fid]={k:proof[k] for k in ('state','source','source_sha256','evidence_extent','compiler_selection')}
        r['functions'][fid]['proof']=receipt_path.relative_to(ROOT).as_posix()
        r['functions'][fid]['proof_sha256']=sha256(raw_proof)
        if prior:
            import consumer_rebinding
            from recovery_state import canonical_state
            # Include the physical module in the rollback graph without writing
            # an extracted or parallel source. Its bytes were checked above.
            artifacts={receipt_path:raw_proof}
            if canonical_ref is None:artifacts[path]=source.encode('ascii')
            consumer_rebinding.publish(ROOT,LEDGER,artifacts,canonical_state(r),prior,proof)
            return r['functions'][fid]
        if canonical_ref is None:
            path.parent.mkdir(parents=True,exist_ok=True)
            path.write_text(source,encoding='ascii',newline='\n')
        write_json(receipt_path,proof)
        # The immutable blocker package remains historical evidence; it must no
        # longer appear as an active queue blocker once a verified source owns it.
        r['blockers'].pop(fid,None)
        write_recovery(r,LEDGER)
        return r['functions'][fid]


def owned_code_data_boundary(f,ledger,report):
    """Require a proven CODE-data tail to stop exactly at the next entry.

    An intermediate data match becomes canonical source ownership only when its
    separately claimed literal/padding extent ends where the next discovered
    candidate begins.  This prevents a source literal from silently claiming
    unrelated bytes between functions.
    """
    owned=report['owned_code_data'];end=owned['end']
    starts=sorted(other['start'] for other in ledger['functions']
                  if other['hunk']==f['hunk'] and other['start']>=f['end'] and other['id']!=f['id'])
    if starts:
        require(starts[0]==end,
                'owned CODE-data extent is not bounded by the next discovered function entry')
        return
    # A final function may own a literal tail at the physical end of a CODE
    # hunk. HUNK CODE payloads are longword-aligned, so permit only the
    # immutable zero bytes needed to serialize that final tail; never use this
    # exception to absorb arbitrary undiscovered bytes.
    blob,model,_=game()
    hunk=next((h for h in model['hunks'] if h['number']==f['hunk']),None)
    require(hunk is not None,'owned CODE-data hunk is absent from immutable game model')
    physical_end=hunk['initialized_size']
    padding=physical_end-end
    require(0<=padding<=3 and (end+padding)%4==0,
            'owned CODE-data extent is not bounded by a next entry or terminal HUNK alignment')
    actual=blob[hunk['content_offset']+end:hunk['content_offset']+physical_end]
    require(actual==b'\0'*padding,
            'terminal HUNK padding after owned CODE-data extent is not immutable zero fill')


def isolated_output_root(output_dir):
    if output_dir is None:return None
    path=Path(output_dir).resolve();experiments=(ROOT/'experiments').resolve();build=(ROOT/'build').resolve()
    require(path.is_relative_to(experiments) or path.is_relative_to(build),
            'isolated output must be under experiments/ or build/')
    path.mkdir(parents=True,exist_ok=True)
    return path


@scoped
def check_many(requests,promote_equal=True,isolated=False,output_dir=None,regression=None):
    import dead_code_extents
    require(not dead_code_extents.mode_active() or isolated,'dead-code view requires isolated exact comparison')
    if isolated:promote_equal=False
    output_root=isolated_output_root(output_dir) if isolated else None
    prepared=[];trials=[]
    for req in requests:
        f,l=validated_function(req['id']);source=read_source_text(ROOT, req['source'], scratch=True, names_root=None, encoding=None, errors='strict')
        # Opt-in: canonical unit members compile with their own proof's
        # profile (separate objects only; see check_unit.member_profile_plan).
        per_member=bool(req.get('per_member_profiles'))
        target_node=f['hunk']-2 if f.get('node')!='resident' and f.get('hunk',0)>=3 else 0
        source_hash=sha256(source.encode())
        if not isolated:
            retained=ROOT/'build/recovery/candidates'/f['id']/(source_hash+'.c')
            retained.parent.mkdir(parents=True,exist_ok=True);retained.write_text(source,encoding='utf-8',newline='\n')
        unit=None;unit_blocker=None;compile_source=source;objects=None;local_functions=()
        # A PC-relative call into a proven library entry needs no dependency
        # unit: the harness stand-in binds it by mechanical identity, as for
        # every accepted function whose only local calls are library entries.
        from recovery_state import runtime_dependencies
        runtime=runtime_dependencies(l) if 'game_sha256' in l else {}
        if any(c['basis']=='PC_RELATIVE' and c['hunk']==f['hunk'] and c['id']!=f['id'] and
               runtime.get((c['hunk'],c.get('offset')),{}).get('kind')!='LIBRARY_MEMBER'
               for c in f.get('direct_callees',[])):
            from check_unit import prepare_unit
            try:
                from check_unit import partitioned_objects,proven_unit_groups,grouped_objects,external_stand_in_source
                members,names,parts,combined,_=prepare_unit(
                    f['id'],source,True,allow_gaps=True,remove_stale_externs=False)
                groups,_=proven_unit_groups(members,{f['id']})
                objects=grouped_objects(members,names,parts,False,groups,with_members=per_member)
                local_functions=tuple(names[m['id']] for m in members if m['id']!=f['id'])
                compile_source,merged=external_stand_in_source(combined,local_functions,target_node)
                from recovery_evidence import struct_view_source
                viewed=struct_view_source(compile_source);struct_views=viewed!=compile_source;compile_source=viewed
                # Retain every original per-object declaration in unit.c;
                # only the shared harness input removes conflicting views.
                # The strict proof consumer re-derives that removal itself.
                unit=(members,names,combined,True,merged,struct_views)
            except FormatError as exc:unit_blocker=str(exc)
            # A recovered dependency can sit across a real but still
            # unclaimed original gap.  Prove the compact source contribution
            # through normal separate objects, preserving only adjacent local
            # call pairs in one object for Manx BSR shortening.
            if unit is None and req.get('join_direct_callees',False):
                try:
                    from check_unit import gap_partitioned_objects
                    members,names,parts,compile_source,_=prepare_unit(
                        f['id'],source,True,allow_gaps=True,remove_stale_externs=False)
                    objects=gap_partitioned_objects(members,names,parts,with_members=per_member)
                    local_functions=tuple(names[m['id']] for m in members if m['id']!=f['id'])
                    unit=(members,names,compile_source,True)
                    unit_blocker=None
                except FormatError as gap_exc:unit_blocker=str(gap_exc)
        profiles=req.get('profiles',['aztec36'] if 'm.lib' in req.get('extra_libraries',()) else ['aztec36','aztec50-short'])
        from resident_interfaces import derive as resident_interface_recipe
        # ABI/harness controls use the immutable image; validated_function
        # already performed the strict canonical proof read.
        from census import advisory_image
        with advisory_image():original_blob,original_model,_=game()
        # Original A4 helper routes (and the complete FFP stub group) need the
        # runtime helper export control.
        import helper_exports
        helper_exports.register(compile_source,helper_exports.original_helpers(unit[0] if unit is not None else [f]))
        interfaces=resident_interface_recipe(unit[0] if unit is not None else [f],compile_source,
                                            original_blob,original_model,l['a4']['bias']) if target_node==0 else None
        for profile in profiles:
            require(profile in PROFILES,'unsupported compiler profile')
            try:
                # Validate the candidate source before batching.  The oracle
                # assigns stable object labels to the optional partition.
                extra_libraries=req.get('extra_libraries',())
                identity(compile_source,profile,target_node,local_functions=local_functions,
                         extra_libraries=extra_libraries,resident_data_interfaces=interfaces)
                trial=dict(source=compile_source,profile=profile,target_node=target_node,
                           objects=objects,local_functions=local_functions,extra_libraries=extra_libraries)
                if interfaces is not None:trial['resident_data_interfaces']=interfaces
                if unit is not None:
                    from check_unit import unit_export_roots
                    roots=unit_export_roots(unit[0],unit[1],f['id'])
                    if roots is not None:trial['same_overlay_exports']=roots
                if per_member and unit is not None:
                    from check_unit import member_profile_plan,apply_member_profiles
                    plan,klass=member_profile_plan(unit[0],profile,{f['id']})
                    trial['profile_record']=apply_member_profiles(trial,plan,klass,
                                                                  single_object=[m['id'] for m in unit[0]])
                    if trial.get('object_profiles'):
                        from mixed_profile_oracle import mixed_identity
                        mixed_identity(trial)
                slot=len(trials);trials.append(trial)
            except FormatError as exc:
                slot=dict(status='SOURCE_REJECTED',identity=dict(profile=profile,flags=PROFILES[profile]['flags'],
                                                                  extra_libraries=list(req.get('extra_libraries',()))),
                          cache_key=sha256((source_hash+profile+str(exc)+repr(req.get('extra_libraries',()))).encode()),cache_hit=False,
                          guest_returncodes=[],directory=str(ROOT/'build/source-rejections'),error=str(exc))
            prepared.append((req,f,l,source,profile,slot,unit,unit_blocker))
    if any(t.get('object_profiles') for t in trials) and getattr(compile_many,'supports_object_profiles',False) is not True:
        import mixed_profile_oracle
        results=mixed_profile_oracle.compile_many(trials,base=compile_many)
    else:results=compile_many(trials)
    reports=[]
    for req,f,l,source,profile,slot,unit,unit_blocker in prepared:
        compiled=results[slot] if isinstance(slot,int) else slot
        if unit and compiled['status']=='COMPILED' and not req.get('owned_static_data'):
            from check_unit import retain_unit
            members,names,combined,*unit_options=unit
            _,report=retain_unit(f['id'],source,members,names,combined,compiled,l['a4']['bias'],
                                 owned_code_data=bool(req.get('owned_code_data')),
                                 allow_gaps=bool(unit_options and unit_options[0]),isolated=isolated,
                                 merged_externals=unit_options[1] if len(unit_options)>1 else None,
                                 harness_struct_views=len(unit_options)>2 and unit_options[2],
                                 profile_record=trials[slot].get('profile_record') if isinstance(slot,int) else None)
        elif req.get('owned_code_data'):
            from owned_code_data import compare_owned_code_data
            report=compare_owned_code_data(f,compiled,l['a4']['bias'])
        elif req.get('owned_static_data'):
            from owned_static_data import compare_owned_static_data
            report=compare_owned_static_data(f,compiled,l['a4']['bias'])
        else:report=compare_function(f,compiled,l['a4']['bias'])
        report['id']=f['id'];report['source_sha256']=sha256(source.encode())
        if unit_blocker:report['unit_blocker']=unit_blocker
        verification_files=('check_function.py','function_compare.py','check_unit.py','runtime_arithmetic.py','owned_code_data.py','owned_static_data.py')
        report['comparison_identity']=sha256(b''.join(Path(__file__).with_name(p).read_bytes() for p in verification_files))
        if req.get('proposer_receipt'):
            proposal_path=(ROOT/req['proposer_receipt']).resolve()
            require(proposal_path.is_relative_to(ROOT/'build/recovery/proposals'),'proposer receipt escapes ledger')
            proposal=json.loads(proposal_path.read_text())
            require(proposal['id']==f['id'] and proposal['source_sha256']==report['source_sha256'],'proposer source identity differs')
            report['proposer']=dict(receipt=req['proposer_receipt'],receipt_sha256=sha256(proposal_path.read_bytes()),model=proposal['identity']['model'])
        if report['verdict']=='BLOCKED' and compiled['status']!='COMPILED':
            logs=[dict(file='harness-validation',text=compiled['error'])] if compiled.get('error') else []
            for p in sorted(Path(compiled['directory']).glob('*.log')):
                text=p.read_text(errors='replace')
                if text:logs.append(dict(file=p.name,text=text[:1800]))
            report['compiler_feedback']=logs
        if isolated:
            if output_root is not None:
                base=output_root/f['id'];base.mkdir(parents=True,exist_ok=True)
                stem=report['source_sha256']+'-'+profile+'-'+report['cache_key'][:12]
                (base/(stem+'.c')).write_text(source,encoding='utf-8',newline='\n')
                write_json(base/(stem+'.json'),report)
        else:
            path=ROOT/'build/recovery/attempts'/f['id']/(report['source_sha256']+'-'+profile+'-'+report['cache_key'][:12]+'-'+report['comparison_identity'][:12]+'.json')
            write_json(path,report)
            with ledger_lock(LEDGER):
                r=recovery();attempts=r['attempts'].setdefault(f['id'],[])
                short=dict(source_sha256=report['source_sha256'],profile=profile,verdict=report['verdict'],receipt=path.relative_to(ROOT).as_posix(),
                           expected_length=report['expected_length'],actual_length=report['actual_length'],first_difference=report.get('normalized_first_difference'),mnemonic_similarity=report.get('mnemonic_similarity'))
                if report['verdict']=='EQUAL':
                    short['state']=report.get('proof_level','CODEGEN_SIMILAR')
                else:
                    short['state']='CODEGEN_SIMILAR' if (report.get('mnemonic_similarity') or 0)>=0.75 else 'CANDIDATE_C'
                short.update(cache_key=report['cache_key'],comparison_identity=report['comparison_identity'])
                if not any(a.get('cache_key')==short['cache_key'] and a.get('comparison_identity')==short['comparison_identity'] for a in attempts):attempts.append(short)
                write_recovery(r,LEDGER)
        # Compiler-owned CODE data is promoted only when its independently
        # proved tail ends at the next discovered entry, so no unowned bytes
        # can be absorbed between the function and its natural literal bundle.
        proof_level=report.get('proof_level')
        if report['verdict']=='EQUAL' and proof_level in ('FUNCTION_CODE_MATCH','FUNCTION_WITH_DATA_MATCH') and promote_equal:
            if proof_level=='FUNCTION_WITH_DATA_MATCH':
                owned_code_data_boundary(f,l,report)
            canonical=recovery()['functions'].get(f['id'])
            canonical_ref=req.get('canonical_ref')
            if canonical_ref is not None:
                require(read_source_text(ROOT, canonical_ref, encoding='ascii')==source,'canonical module unit differs from verified candidate')
            if not canonical or canonical['source_sha256']==report['source_sha256']:
                if regression is None:regression=regression_receipt()
                report['promotion']=promote(f['id'],source,report,compiled,f,proof_level,regression=regression,canonical_ref=canonical_ref)
            elif req.get('replace_canonical'):
                if regression is None:regression=regression_receipt()
                import canonical_replacement
                report['dependent_reproofs']=[dict(id=r['id'],verdict=r['verdict']) for r in canonical_replacement.replace(
                    f['id'],lambda gate:report.__setitem__('promotion',promote(f['id'],source,report,compiled,f,proof_level,True,regression=gate,canonical_ref=canonical_ref)),regression=regression)]
        reports.append(report)
    if not isolated:save_rank()
    return reports


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('id',nargs='?');ap.add_argument('source',type=Path,nargs='?')
    ap.add_argument('--canonical-ref',help='publish a prewritten module unit as path#name; extracted text must equal the verified candidate')
    ap.add_argument('--profile',action='append',choices=sorted(PROFILES))
    ap.add_argument('--batch',type=Path,help='JSON array of {id,source,profiles}; one boot for all cache misses')
    ap.add_argument('--owned-code-data',action='store_true',help='strictly verify an adjacent compiler-owned PC-relative string tail; promotes only at a proved next-entry boundary')
    ap.add_argument('--owned-static-data',action='store_true',help='strictly verify a manifest-declared initialized static DATA contribution; never promotes alone')
    ap.add_argument('--with-m-lib',action='store_true',help='link pinned Aztec 3.6a m.lib after c.lib (3.6a profiles only)')
    ap.add_argument('--isolated',action='store_true',help='run exact comparison without writing recovery candidates, receipts, proofs, ledger, or ranking')
    ap.add_argument('--output-dir',type=Path,help='with --isolated, save source and JSON reports under experiments/ or build/')
    ap.add_argument('--no-promote',action='store_true');ap.add_argument('--replace-canonical',action='store_true',
        help='replace an already promoted source only after this exact proof succeeds')
    ap.add_argument('--per-member-profiles',action='store_true',
        help='in a separate-object dependency unit, compile each canonical member with the profile of its own proof '
             '(only link-compatible profiles mix)')
    ap.add_argument('--json',action='store_true');args=ap.parse_args()
    require(args.output_dir is None or args.isolated,'--output-dir requires --isolated')
    req=json.loads(args.batch.read_text()) if args.batch else [dict(id=args.id,source=str(args.source),profiles=args.profile or (['aztec36'] if args.with_m_lib else ['aztec36','aztec50-short']),owned_code_data=args.owned_code_data,owned_static_data=args.owned_static_data,replace_canonical=args.replace_canonical,canonical_ref=args.canonical_ref,**({'per_member_profiles':True} if args.per_member_profiles else {}))]
    if args.with_m_lib:
        for item in req:
            profiles=item.setdefault('profiles',['aztec36'])
            require(all(p=='aztec36' for p in profiles),'--with-m-lib is pinned to the standard aztec36 profile; other variants are unverified')
            extras=list(item.get('extra_libraries',()))
            if 'm.lib' not in extras:extras.append('m.lib')
            item['extra_libraries']=extras
    from evidence_snapshot import isolated_verification
    with isolated_verification(ROOT,args.isolated):
        if len(req)>1 and not args.isolated and not args.no_promote and any(r.get('canonical_ref') for r in req):
            # Replacement can change canonical dependency source hashes. Prepare
            # each target against the current inputs, sharing only the gate.
            gate=regression_receipt()
            reports=[]
            from recovery_transaction import replacement_scope
            from consumer_rebinding import pin_scope
            import census
            with replacement_scope(ROOT,LEDGER,lambda:census.derive(ROOT,promotion_evidence=True)), pin_scope(ROOT):
                for request in req:
                    result=check_many([request],regression=gate)
                    reports.extend(result)
                    require(all(r['verdict']=='EQUAL' and r.get('promotion') for r in result),
                            'module batch stopped at a failed exact publication')
        else:
            reports=check_many(req,not args.no_promote,args.isolated,args.output_dir)
    for r in reports:
        if args.json:print(json.dumps(r))
        else:
            diff=r.get('normalized_first_difference');where='none' if not diff else hex(diff['offset'])
            relocations=r.get('relocation_equal')
            print(f"{r['id']} {r['compiler']}: {r['verdict']} expected={r['expected_length']} actual={r['actual_length']} first_diff={where} relocations={relocations} cache_hit={r['cache_hit']}")
    return 0 if any(r['verdict']=='EQUAL' for r in reports) else 1

if __name__=='__main__':
    try:sys.exit(main())
    except (FormatError,OSError,ValueError) as e:print(json.dumps(dict(verdict='BLOCKED',reason=str(e))));sys.exit(2)
