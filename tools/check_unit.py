"""Prove a caller plus adjacent recovered callees as one complete natural object.

No code fragment is accepted alone: every byte in the full compiled unit must
belong to a closed function extent. Exact members must pass exact comparison;
canonical behavioral members must re-prove their separately recorded claim.
"""
from names import read_source_text, read_source
import argparse
from contextlib import contextmanager
from contextvars import ContextVar
import copy
import json
from pathlib import Path
import re
import sys
from acceptance import accepted_unit
from common import require,sha256,write_json,FormatError,json_bytes
from consumer_rebinding import covers
from analysis_support import ROOT
from dead_code_extents import replay_root
def verification_root():return replay_root(ROOT)
from recovery_state import recovery,evidence,save_rank
from check_function import validated_function,promote
from compile_queue import compile_many
from compiler_oracle import PROFILES
from function_compare import compare_function
from recovery_evidence import stand_in_source,struct_view_source,EXTERN_FUNCTION,proven_object_source,group_object_source
from recovery_evidence import joined_source as joined_texts


def unit_export_roots(members,names,fid):
    from game_image import game
    from recovery_evidence import same_overlay_exports
    # Export roots are immutable executable facts, not canonical ownership.
    from census import advisory_image
    with advisory_image():blob,model,_=game()
    return same_overlay_exports(members,names,fid,blob,model)
from evidence_snapshot import scoped
from repo_paths import candidate_path,canonical_path


_REWRITTEN=ContextVar('sources published together',default={})


@contextmanager
def rewritten_sources(references):
    """Link functions that are replaced in one transaction with each other's new sources.

    ``references`` maps function ids to source references. A receipt made here names the new
    sources, so it holds only when all of them become canonical: ``publish_module`` replays the
    canonical state before the transaction commits and restores everything otherwise.
    """
    token=_REWRITTEN.set(dict(references))
    try:yield
    finally:_REWRITTEN.reset(token)


def dependency_source(fid,item):
    """Text of a member another receipt proves, or of its rewritten source."""
    rewritten=_REWRITTEN.get().get(fid)
    text=read_source_text(verification_root(), rewritten or item['source'], names_root=None, encoding=None, errors='strict')
    require(rewritten or sha256(text.encode())==item['source_sha256'],'recovered dependency source changed')
    return text


def dependency_digest(fid,item):
    return sha256(dependency_source(fid,item).encode()) if fid in _REWRITTEN.get() else item['source_sha256']


def stable_receipt(value):
    """Remove cache observations from a persisted proof, at every depth."""
    if isinstance(value,dict):
        return {k:stable_receipt(v) for k,v in value.items() if k!='cache_hit'}
    if isinstance(value,list):return [stable_receipt(v) for v in value]
    return value


def proven_tail(f,ledger,*,context=None):
    """Return a canonical member's separately proven adjacent CODE tail."""
    item=ledger['functions'].get(f['id'])
    if not item or item['state']!='FUNCTION_WITH_DATA_MATCH':return b'',None
    from owned_code_data import expected_string_tail
    tail,ownership=expected_string_tail(f,context=context) if context is not None else expected_string_tail(f)
    proof=json.loads(((context['root'] if context is not None else verification_root())/item['proof']).read_text())
    claimed=proof.get('data_ownership',{})
    require(claimed.get('start')==ownership['start'] and claimed.get('end')==ownership['end'] and
            claimed.get('expected_tail_sha256')==sha256(tail),'canonical owned CODE-data proof changed')
    return tail,ownership


def mechanical_name(f):
    return 'F_h%02d_%04X'%(f['hunk'],f['start'])


def parse_interval(text):
    """``0xSTART..0xEND`` (hex, or decimal without ``0x``) -> (start, end)."""
    if isinstance(text,(tuple,list)):start,end=text
    else:
        lo,sep,hi=str(text).partition('..')
        require(sep=='..','natural interval must be START..END')
        try:start,end=int(lo.strip(),0),int(hi.strip(),0)
        except ValueError as exc:raise FormatError('natural interval bounds must be integers') from exc
    require(0<=start<end,'natural interval must satisfy 0 <= START < END')
    return start,end


# Displacement classes for the gap-dependence rule (68000 short BSR/Bcc.B
# carry a nonzero 8-bit displacement; d16(PC) and BSR/Bcc.W a 16-bit one).
BYTE_MIN,BYTE_MAX=-128,127
WORD_MIN,WORD_MAX=-32768,32767


def displacement_class(d):
    if BYTE_MIN<=d<=BYTE_MAX and d!=0:return 'BYTE'
    if WORD_MIN<=d<=WORD_MAX:return 'WORD'
    return 'OUT_OF_RANGE'


def natural_layout(members,interval,tails,new_ids,all_functions=()):
    """Pure description of a natural-interval link (no compilation).

    ``members`` are the linked functions in original address order and
    ``tails`` maps an id to the byte length of its proven literal tail.  The
    compact linked object places every member (plus that tail) back to back,
    so each run of original bytes absent between two consecutive members is a
    *compaction span*: an ``UNKNOWN_GAP`` when both neighbours lie inside the
    interval, else ``UNLINKED_OUTSIDE_INTERVAL`` (bytes of functions outside
    the claimed interval that are not needed by any member).  Nothing inside
    a span is claimed, filled or copied.
    """
    lo,hi=interval
    rows=[];spans=[];removed=0;previous=None;base=members[0]['start'] if members else lo
    for f in members:
        end=f['end']+tails.get(f['id'],0)
        if previous is not None:
            require(f['start']>=previous['contribution_end'],'natural layout members overlap: '+previous['id']+'/'+f['id'])
            if f['start']>previous['contribution_end']:
                a,b=previous['contribution_end'],f['start']
                inside=lo<=a and b<=hi
                spans.append(dict(start=a,end=b,size=b-a,after=previous['id'],before=f['id'],
                                  kind='UNKNOWN_GAP' if inside else 'UNLINKED_OUTSIDE_INTERVAL',
                                  ownership='UNKNOWN_NOT_ASSIGNED' if inside else 'NOT_LINKED_NOT_CLAIMED',
                                  object_offset=a-removed-base,
                                  discovered_functions_inside=[x['id'] for x in all_functions
                                                               if x.get('hunk')==f['hunk'] and a<=x['start']<b]))
                removed+=b-a
        role=('new' if f['id'] in new_ids else 'canonical')+('' if lo<=f['start'] and end<=hi else '_outside_interval')
        row=dict(id=f['id'],role=role,start=f['start'],end=f['end'],contribution_end=end,
                 tail_bytes=tails.get(f['id'],0),object_offset=f['start']-removed-base,shift=-removed)
        rows.append(row);previous=row
    # Interval bytes covered by no linked contribution, including its edges.
    unknown=[];cursor=lo
    for row in rows:
        if row['contribution_end']<=lo or row['start']>=hi:continue
        if row['start']>cursor:unknown.append(dict(start=cursor,end=row['start'],size=row['start']-cursor,ownership='UNKNOWN_NOT_ASSIGNED'))
        cursor=max(cursor,row['contribution_end'])
    if cursor<hi:unknown.append(dict(start=cursor,end=hi,size=hi-cursor,ownership='UNKNOWN_NOT_ASSIGNED'))
    return dict(interval=[lo,hi],interval_hex='0x%04X..0x%04X'%(lo,hi),members=rows,compaction_spans=spans,
                unknown_gaps=unknown,unknown_gap_bytes=sum(g['size'] for g in unknown),
                interval_members=[r['id'] for r in rows if not r['role'].endswith('_outside_interval')],
                outside_interval_members=[r['id'] for r in rows if r['role'].endswith('_outside_interval')])


def _pc_references(f):
    """Original PC-relative calls and data references of ``f`` (absolute hunk offsets)."""
    instructions={i.get('offset'):i for i in f.get('instructions') or []}
    for call in f.get('direct_callees') or []:
        if call.get('basis')!='PC_RELATIVE' or call.get('hunk')!=f['hunk']:continue
        ins=instructions.get(call['site'],{})
        yield dict(kind='CALL',site=call['site'],target=call['offset'],target_id=call.get('id'),
                   size=ins.get('size'),raw=str(ins.get('raw',''))[:4].lower() or None)
    for ref in f.get('referenced_data') or []:
        if ref.get('kind')!='PC_RELATIVE_DATA' or ref.get('hunk')!=f['hunk']:continue
        ins=instructions.get(ref['instruction_offset'],{})
        yield dict(kind='DATA',site=ref['instruction_offset'],target=ref['offset'],target_id=None,
                   size=ins.get('size'),raw=str(ins.get('raw',''))[:4].lower() or None)


def gap_crossings(members,layout):
    """Classify every original PC-relative reference that crosses a compaction span.

    Conservative rule: the natural link differs from the compact link only by
    the absent span bytes, so a reference is ``GAP_INDEPENDENT_ENCODING`` only
    when its original and compact displacements fall in the same displacement
    class (nonzero 8-bit, 16-bit).  Whatever rule (compiler, assembler or
    linker) selected the original form then sees the same class in both
    links, and the member comparison proves the reference by target identity.
    A crossing whose class changes (for example a 4-byte ``JSR d16(PC)`` whose
    compact distance would fit ``BSR.B``) is ``GAP_DEPENDENT_ENCODING``; a
    reference whose target lies inside an unlinked span is
    ``TARGET_IN_UNLINKED_SPAN``.  Both block the unit.
    """
    spans=layout['compaction_spans'];rows=[]
    shift={r['id']:r['shift'] for r in layout['members']}
    def removed_before(addr):
        return sum(s['size'] for s in spans if s['end']<=addr)
    for f in members:
        for ref in _pc_references(f):
            site,target=ref['site'],ref['target']
            lo,hi=sorted((site,target))
            crossed=[s for s in spans if lo<s['end'] and s['start']<hi]
            if not crossed:continue
            origin=site+2
            original=target-origin
            inside=next((s for s in crossed if s['start']<=target<s['end']),None)
            compact=(target-removed_before(target))-(origin+shift[f['id']])
            row=dict(member=f['id'],kind=ref['kind'],site=site,target=target,target_id=ref['target_id'],
                     instruction_size=ref['size'],opcode=ref['raw'],original_displacement=original,
                     compact_displacement=compact if inside is None else None,
                     distance_delta=(compact-original) if inside is None else None,
                     spans=[[s['start'],s['end'],s['kind']] for s in crossed])
            if inside is not None:
                row['classification']='TARGET_IN_UNLINKED_SPAN'
            else:
                row.update(original_class=displacement_class(original),compact_class=displacement_class(compact))
                same=row['original_class']==row['compact_class']!='OUT_OF_RANGE'
                row['classification']='GAP_INDEPENDENT_ENCODING' if same else 'GAP_DEPENDENT_ENCODING'
            rows.append(row)
    counts={}
    for r in rows:counts[r['classification']]=counts.get(r['classification'],0)+1
    return rows,counts


def natural_interval_plan(members,interval,new_ids,owned_code_data=False,target_id=None,all_functions=()):
    """Layout plus gap-crossing classification for a natural-interval unit."""
    import dead_code_extents
    ledger=recovery();tails={}
    for f in members:
        tail,_=proven_tail(f,ledger)
        if owned_code_data and ((f['id']==target_id and not dead_code_extents.mode_active()) or (dead_code_extents.mode_active() and any(r['kind']=='PC_RELATIVE_DATA' and r['hunk']==f['hunk'] for r in f['referenced_data']))) and not tail:
            from owned_code_data import expected_string_tail
            tail,_=expected_string_tail(f)
        if tail:tails[f['id']]=len(tail)
    layout=natural_layout(members,interval,tails,new_ids,all_functions)
    crossings,counts=gap_crossings(members,layout)
    blocking=[c for c in crossings if c['classification']!='GAP_INDEPENDENT_ENCODING']
    layout.update(gap_crossings=crossings,gap_crossing_counts=counts,
                  gap_policy=('A PC-relative reference crossing a compaction span is compared by target identity only when '
                              'its original and compact displacement classes agree; otherwise the unit is BLOCKED '
                              '(GAP_DEPENDENT_ENCODING). No span byte is claimed.'),
                  blocked_reason=None if not blocking else
                  ('GAP_DEPENDENT_ENCODING' if any(c['classification']=='GAP_DEPENDENT_ENCODING' for c in blocking)
                   else 'TARGET_IN_UNLINKED_SPAN'))
    return layout


def resident_slot_pairs(members):
    """PC-relative calls to a root slot export are same-object evidence (N10).

    Manx routes separate-object JSRs to exported symbols through A4. An original
    PC-relative JSR to that same symbol was therefore resolved inside its object.
    """
    from recovery_evidence import same_object_call
    root=[m for m in members if m['hunk']==0]
    exports={(c['hunk'],c['offset']) for m in root for c in m.get('direct_callees',[])
             if c.get('basis')=='A4_RELOCATED_JMP_STUB' and c.get('hunk')==0}
    return [(a,b) for a in root for b in root if a['id']!=b['id'] and
            (b['hunk'],b['start']) in exports and same_object_call(a,b,exports)]


@scoped
def prepare_unit(fid,source,with_parts=False,allow_gaps=False,remove_stale_externs=True,member_sources=None,natural_interval=None,
                 local_calls_only=False):
    """Build one complete unit around ``fid`` (compiled as ``recovered``).

    ``member_sources`` maps further *new* member ids to candidate source text.
    They join the unit exactly like canonical dependencies (renamed from
    ``recovered`` to their mechanical name), but need no prior proof: the unit
    is then accepted only as a whole, so a same-node call cycle whose members
    are all unproven can be verified in one normal compilation.  A reference
    to the entry's mechanical name inside a new member is bound to the entry's
    ``recovered`` definition, the only name it has in the compiled unit.

    ``local_calls_only`` (explicit resident object groups) follows only
    PC-relative calls.  A resident call through an A4 DATA jump slot reaches
    its callee through the linked jump table, exactly as in a single-function
    resident proof, so the callee stays an external stand-in instead of
    pulling every slot-reached function (and unrecovered runtime tails) into
    the unit.
    """
    f,l=validated_function(fid);r=recovery();members={fid:f};parts={fid:source};names={fid:'recovered'}
    # Resident A4-slot callees stay external stand-ins for every resident unit,
    # not only explicit object groups: following them pulled interface members
    # (e.g. 2816, 8044) into the unit and contradicted the resident DATA
    # interface derivation. Every accepted automatic resident unit (435E+4F62,
    # 4F62+504C) is PC-relative only, so its closure is unchanged.
    local_calls_only=local_calls_only or f.get('node')=='resident'
    member_sources=dict(member_sources or {})
    behavioral_entries=r.get('behavioral_functions',{})
    require(not set(member_sources)&set(behavioral_entries),'behavioral dependencies must use canonical ledger sources')
    if fid in behavioral_entries:
        import behavioral
        behavioral.validate(verification_root(),f,behavioral_entries[fid],l)
        require(sha256(source.encode())==behavioral_entries[fid]['source_sha256'],
                'behavioral entry must use its canonical source')
    require(fid not in member_sources,'the entry member source is the positional candidate, not a --member')
    entry_name=mechanical_name(f)
    def new_part(text):
        return re.sub(r'\b'+re.escape(entry_name)+r'\b','recovered',text)
    from recovery_state import runtime_dependencies
    # Runtime evidence is bound to the measured executable; a ledger without
    # that identity (synthetic fixtures) has no library entries to route.
    runtime=runtime_dependencies(l) if 'game_sha256' in l else {}
    def linked_call(call):
        if (call.get('basis') in {'PC_RELATIVE','A4_RELOCATED_JMP_STUB','A4_OVERLAY_TRAMPOLINE'} and
                runtime.get((call.get('hunk'),call.get('offset')),{}).get('kind')=='LIBRARY_MEMBER'):
            return False  # Exact entry only. A4 calls retain the existing independently bound slot path; interior offsets remain unresolved.
        return not local_calls_only or call.get('basis')=='PC_RELATIVE'
    if member_sources:
        parts[fid]=new_part(source)
    def add_recovered(dep_id):
        if dep_id in members:return
        if dep_id in member_sources:
            df,_=validated_function(dep_id)
            require(df['hunk']==f['hunk'],'new unit member is outside the entry CODE hunk: '+dep_id)
            name=mechanical_name(df);names[dep_id]=name;members[dep_id]=df
            # A missing definition is rejected by the linked-symbol partition
            # check in compare_unit, never guessed from source text.
            parts[dep_id]=new_part(re.sub(r'\brecovered\b',name,member_sources[dep_id]))
            for call in df['direct_callees']:
                if call['hunk']==df['hunk'] and call['id']!=dep_id and linked_call(call):
                    add_recovered(call['id'])
            return
        import reconstructed_asm_dependencies as assembled
        if assembled.owns(dep_id,verification_root(),r):
            for target in assembled.c_dependencies(dep_id,verification_root(),r):add_recovered(target)
            return
        if dep_id in r.get('mixed_source_objects',{}):
            import mixed_object_dependencies as mixed
            require(dep_id==mixed.ID,'unsupported mixed same-node dependency: '+dep_id)
            mixed.recipe(ROOT,r)  # Validate complete retained object, never feed ASM to ordinary C.
            df,_=validated_function(dep_id)
            for call in df['direct_callees']:
                if call['hunk']==df['hunk'] and call['id']!=dep_id and linked_call(call):add_recovered(call['id'])
            return
        dep=r['functions'].get(dep_id) or r.get('behavioral_functions',{}).get(dep_id)
        require(dep is not None,'unrecovered same-node dependency: '+dep_id)
        df,_=validated_function(dep_id)
        if dep_id in r.get('behavioral_functions',{}):
            import behavioral
            require(dep_id not in r['functions'],'behavioral entry is also exact C')
            behavioral.validate(verification_root(),df,dep,l)
        text=dependency_source(dep_id,dep)
        name=mechanical_name(df);names[dep_id]=name;members[dep_id]=df
        parts[dep_id]=re.sub(r'\brecovered\b',name,text)
        import dead_code_extents
        if dead_code_extents.active_entry(fid):parts[dep_id]=new_part(parts[dep_id])
        # The routine's own local calls must stay in this translation unit as
        # well.  Leaving them as externs can preserve a plausible instruction
        # shape while changing the original PC-relative call identity.
        for call in df['direct_callees']:
            if call['hunk']==df['hunk'] and call['id']!=dep_id and linked_call(call):
                add_recovered(call['id'])
    for call in f['direct_callees']:
        if call['hunk']!=f['hunk'] or call['id']==fid or not linked_call(call):continue
        add_recovered(call['id'])
    # Every named new member is part of the claimed unit, even one reached
    # only through a canonical bridge or by physical adjacency.
    for dep_id in member_sources:add_recovered(dep_id)
    if natural_interval is None:
        # A canonical member proved only inside one multi-member natural
        # object is used only inside that whole object: its source may rely on
        # an earlier member's declarations, and splitting it would change the
        # proved local call forms.  proven_unit_groups keeps the object whole.
        pending=True
        while pending:
            pending=False
            for member_id in list(members):
                for other in proven_object_members(member_id,r):
                    if other not in members and other!=fid:
                        add_recovered(other);pending=True
            # Root exports follow the same Manx local-call rule as overlay
            # exports. Keep every intervening function, never compact a gap
            # inside this independently evidenced historical object.
            for caller,callee in resident_slot_pairs(list(members.values())):
                lo,hi=sorted((caller['start'],callee['start']))
                for other in l['functions']:
                    if other['hunk']==0 and lo<=other['start']<=hi and other['id'] not in members:
                        add_recovered(other['id']);pending=True
    if natural_interval is not None:
        # Natural interval: every discovered function of the claimed interval
        # is linked in original order, canonical ones from their exact
        # canonical sources and new ones from their candidate sources.  An
        # unrecovered function without a candidate source cannot be skipped.
        lo,hi=parse_interval(natural_interval)
        for m in members.values():
            if m['id']==fid or m['id'] in member_sources:
                require(lo<=m['start'] and m['end']<=hi,'new unit member is outside the natural interval: '+m['id'])
        for candidate in sorted(l['functions'],key=lambda x:x['start']):
            if candidate['hunk']!=f['hunk'] or candidate['end']<=lo or candidate['start']>=hi:continue
            require(lo<=candidate['start'] and candidate['end']<=hi,'natural interval splits function '+candidate['id'])
            if candidate['id'] in members:continue
            require(candidate['id'] in r['functions'] or candidate['id'] in r.get('behavioral_functions',{}),
                    'natural interval contains an unrecovered function without a member source: '+candidate['id'])
            add_recovered(candidate['id'])
    elif not allow_gaps:
        # A natural source unit can contain recovered routines that sit between
        # a caller and its local dependency without being directly called by
        # either. Include them only when every intervening extent is canonical.
        lo=min(x['start'] for x in members.values());hi=max(x['end'] for x in members.values())
        for candidate in l['functions']:
            if candidate['hunk']==f['hunk'] and lo<=candidate['start'] and candidate['end']<=hi:
                if candidate['id'] not in members: add_recovered(candidate['id'])
    ordered=sorted(members.values(),key=lambda x:x['start'])
    import reconstructed_asm_dependencies as assembled
    require(len(ordered)>1 or assembled.has_dependencies(ordered,r),
            'unit requires a recovered same-node dependency')
    # A canonical predecessor can own only its separately proved literal tail.
    # This permits source units to span that real compiler output, without
    # treating arbitrary bytes between recovered functions as source-owned.
    def contribution_end(member):
        tail,_=proven_tail(member,r);return member['end']+len(tail)
    if not allow_gaps and natural_interval is None:
        require(all(contribution_end(a)==b['start'] for a,b in zip(ordered,ordered[1:])),
                'unit has unowned gaps; do not fill or copy original bytes')
    # A bridge source may retain an old ``extern`` declaration for another
    # recovered member that now precedes it in this same translation unit.
    # Manx treats that later declaration as external linkage and can omit the
    # earlier definition from the linked symbol map.  Remove these stale
    # declarations from every unit member, not only the target candidate.
    if remove_stale_externs:
        for dep_id,name in names.items():
            # A new member's declaration of the entry now names ``recovered``;
            # it is the same stale external declaration in one object.
            if dep_id==fid and not member_sources:continue
            pattern=r'\bextern\s+(?:int|long|short|char|void)\s+'+re.escape(name)+r'\s*\(\s*\)\s*;'
            for part_id in parts:
                parts[part_id]=re.sub(pattern,'',parts[part_id])
    combined='\n'.join(parts[m['id']] for m in ordered)+'\n'
    return (ordered,names,parts,combined,l) if with_parts else (ordered,names,combined,l)


def compare_unit(members,names,compiled,a4_bias,owned_code_data=False,allow_gaps=False,source_text=None,natural=None,*,context=None):
    """Compare a complete unit, separating exact and recorded behavioral members.

    ``natural`` is a ``natural_interval_plan`` layout.  Members are then
    compared in compact linked coordinates (like ``allow_gaps``), and the unit
    verdict additionally requires every gap-crossing reference to be
    gap-independent; otherwise it is BLOCKED with the layout's reason.
    """
    assembled_report=None
    if compiled.get('status')=='COMPILED':
        import reconstructed_asm_dependencies as assembled
        expected_assembled=assembled.derive(members,verification_root(),context['ledger'] if context else recovery())
        require(expected_assembled==compiled.get('identity',{}).get(assembled.FIELD),
                'canonical ASM dependencies require their complete object recipe; use check_unit')
        if expected_assembled is not None:
            compiled=assembled.validate_linked(compiled,verification_root(),context)
            assembled_report=compiled[assembled.FIELD]
    if compiled.get('identity',{}).get('mixed_object_dependencies'):
        import mixed_object_dependencies
        compiled=mixed_object_dependencies.validate_linked(compiled)
    if natural is None:
        result=_compare_unit(members,names,compiled,a4_bias,owned_code_data,allow_gaps,source_text,context=context)
        if assembled_report is not None:
            result['reconstructed_asm_member_comparisons']=assembled_report
            result['c_contribution_only']=True
            if compiled.get('typed_dependency_comparisons'):result['typed_dependency_comparisons']=compiled['typed_dependency_comparisons']
        return result
    result=_compare_unit(members,names,compiled,a4_bias,owned_code_data,True,source_text,context=context)
    new_ids={r['id'] for r in natural['members'] if r['role'].startswith('new')}
    result['canonical_regressions']=[dict(id=m['id'],verdict=m.get('verdict'),reason=m.get('reason'))
                                     for m in result.get('members',[]) if m['id'] not in new_ids]
    if natural.get('blocked_reason'):
        result['member_verdict']=result['verdict']
        result.update(verdict='BLOCKED',reason=natural['blocked_reason'],normalized_sha256=None)
    return result


def _compare_unit(members,names,compiled,a4_bias,owned_code_data=False,allow_gaps=False,source_text=None,*,context=None):
    if compiled['status']!='COMPILED':return dict(verdict='BLOCKED',reason=compiled['status'],members=[])
    c=compiled['contribution'];raw=bytes.fromhex(c['code_hex']);expected=b''.join(bytes.fromhex(f['raw_bytes']) for f in members)
    result=dict(verdict='BLOCKED',expected_length=len(expected),actual_length=len(raw),members=[],object_sha256=c['object_sha256'])
    if c['data_size'] or c['bss_size']:
        result['reason']='UNIT_DATA_OWNERSHIP_UNPROVEN';return result
    ledger=context['ledger'] if context is not None else recovery();tails={};tail_receipts=[]
    try:
        import dead_code_extents
        target_id=next(fid for fid,name in names.items() if name=='recovered')
        for f in members:
            tail,ownership=proven_tail(f,ledger,context=context) if context is not None else proven_tail(f,ledger)
            # A source object's literal bundle is emitted directly after its
            # own function, even when a separately linked local callee follows
            # it in this compact proof.  The requested tail always belongs to
            # the target, not to whichever member happens to be last by
            # original address.
            if owned_code_data and ((f['id']==target_id and not dead_code_extents.mode_active()) or (dead_code_extents.mode_active() and any(r['kind']=='PC_RELATIVE_DATA' and r['hunk']==f['hunk'] for r in f['referenced_data']))) and not tail:
                from owned_code_data import expected_string_tail
                tail,ownership=expected_string_tail(f,context=context) if context is not None else expected_string_tail(f)
            tails[f['id']]=tail
            if tail:tail_receipts.append(dict(id=f['id'],**ownership,expected_tail_sha256=sha256(tail)))
    except FormatError as exc:
        return dict(verdict='BLOCKED',reason='UNIT_OWNED_CODE_DATA_UNPROVEN: '+str(exc),members=[])
    # Only canonical, hash-bound behavioral claims may enlarge a member's
    # partition. All other members retain their exact historical extents.
    import behavioral
    behavioral_proofs={}
    for f in members:
        item=ledger.get(behavioral.MAP,{}).get(f['id'])
        if item is None:continue
        require(f['id'] not in ledger['functions'],'behavioral entry is also exact C')
        require(not tails[f['id']],'behavioral member cannot own an unproved CODE tail')
        analysis=context['analysis'] if context is not None else evidence()
        behavioral_proofs[f['id']]=behavioral.validate(
            context['root'] if context is not None else verification_root(),f,item,analysis)
    lengths={f['id']:behavioral_proofs[f['id']]['candidate_length'] if f['id'] in behavioral_proofs else f['size']
             for f in members}
    expected_compiled=b''.join(bytes.fromhex(f['raw_bytes'])+tails[f['id']] for f in members)
    expected_compiled_length=len(expected_compiled)
    result['expected_compiled_length']=expected_compiled_length
    if tail_receipts:result['owned_code_tails']=tail_receipts
    candidate_length=sum(lengths[f['id']]+len(tails[f['id']]) for f in members)
    if behavioral_proofs:result['expected_candidate_length']=candidate_length
    if len(raw)!=candidate_length:
        result.update(verdict='DIFFER',reason='COMPLETE_UNIT_SIZE_DIFFERS');return result
    cursor=0
    # The standalone oracle has only one emitted overlay CODE hunk.  Its
    # physical number is determined by the temporary link topology, while
    # every member in this closed, contiguous source unit belongs to one
    # original overlay hunk.  Map that one proven contribution hunk to the
    # original identity before proving PC-relative calls.  No other hunk or
    # symbol is remapped, and the symbol/partition checks below still require
    # exact ordered extents for the complete object.
    require(len({f['hunk'] for f in members})==1,'unit members cross original CODE hunks')
    source_hunk=c['hunk'];original_hunk=members[0]['hunk'];original_base=members[0]['start']
    resident='resident_bounds' in c
    linked_base=c.get('code_offset',0) if resident else 0
    if resident:
        require(source_hunk==original_hunk==0,'resident unit must stay in root CODE')
    # The entry member is linked as ``_recovered``.  Its identity is fixed by
    # the verifier's own naming (names[target_id]=='recovered') and its extent
    # by the ordered symbol partition below, so give that linked symbol its
    # mechanical identity too.  A call from another member back to the entry
    # (a same-node cycle) can then be proved like any other local call; a
    # call to any other offset still fails target_identity's exact-entry rule.
    target=next(f for f in members if f['id']==target_id)
    entry_alias='_'+mechanical_name(target)
    linked_entry=[s for s in c['symbols'] if s['hunk']==source_hunk and s['name']=='_recovered']
    symbols=list(c['symbols'])
    if len(linked_entry)==1 and not any(s['name']==entry_alias for s in symbols):
        symbols.append(dict(linked_entry[0],name=entry_alias))
    for f in members:
        symbol=next((s for s in c['symbols'] if s['hunk']==c['hunk'] and s['name']=='_'+names[f['id']]),None)
        require(symbol is not None and symbol['offset']==linked_base+cursor,'natural function ordering/extent differs; no slice accepted')
        stop=cursor+lengths[f['id']];piece=copy.deepcopy(compiled);pc=piece['contribution']
        owned_tail=tails[f['id']]
        code_offset=linked_base+cursor if resident else cursor if allow_gaps else original_base+cursor
        # Compare the linked literal bytes themselves. Appending the expected
        # tail here would conceal a same-size source literal corruption.
        pc.update(code_hex=raw[cursor:stop+len(owned_tail)].hex(),code_size=lengths[f['id']]+len(owned_tail),code_offset=code_offset,entry_offset=0)
        pc['hunk']=original_hunk
        pc['symbols']=[dict(s) for s in symbols] if resident else [dict(s,hunk=original_hunk,offset=s['offset'] if allow_gaps else s['offset']+original_base) if s['hunk']==source_hunk else dict(s)
                       for s in symbols]
        if 'overlay_trampolines' in c and not resident:
            pc['overlay_trampolines']=[dict(t,target_hunk=original_hunk,
                target_offset=t['target_offset'] if allow_gaps else t['target_offset']+original_base)
                if t['target_hunk']==source_hunk else dict(t) for t in c['overlay_trampolines']]
        pc['relocations']=[]
        for relocation in c['relocations']:
            at=relocation['relative_offset'];end=at+relocation['width']
            if end<=cursor or at>=stop:continue
            require(cursor<=at<end<=stop,'unit boundary splits a relocation')
            pc['relocations'].append(dict(relocation,relative_offset=at-cursor))
        slot_contribution=pc
        if f['id'] in behavioral_proofs:
            proof=behavioral_proofs[f['id']]
            try:
                spans=[(t['table_start']-f['start'],t['table_end']-f['start']) for t in f.get('jump_tables',[])]
                reduced,deletions=behavioral.reduced_contribution(bytes.fromhex(f['raw_bytes']),pc,spans)
                require(deletions==proof['deletions'],'behavioral unit deletions differ from recorded claim')
                slot_contribution=reduced
                reduced_report=compare_function(f,dict(piece,contribution=reduced),a4_bias,source_text=source_text,
                                                **({'context':context} if context is not None else {}))
                passed=reduced_report['verdict']=='EQUAL'
                report=dict(id=f['id'],verdict='BEHAVIORAL_EQUAL' if passed else 'DIFFER',
                            state=behavioral.STATE,proof_level=None,reason='RECORDED_BEHAVIORAL_CLAIM' if passed else 'BEHAVIORAL_MEMBER_DIFFERS',
                            deletions=deletions,candidate_length=lengths[f['id']],reduced_comparison=reduced_report)
            except FormatError as exc:
                report=dict(id=f['id'],verdict='DIFFER',state=behavioral.STATE,proof_level=None,
                            reason='BEHAVIORAL_MEMBER_DIFFERS: '+str(exc))
        elif owned_tail:
            from owned_code_data import compare_owned_code_data
            report=compare_owned_code_data(f,piece,a4_bias,source_text,**({'context':context} if context is not None else {}))
        else:
            report=compare_function(f,piece,a4_bias,source_text=source_text,**({'context':context} if context is not None else {}))
        # A real local CODE symbol also resolves ordinary DATA pointers. The
        # A4 caller must use the very JMP slot independently checked by extraction.
        import resident_interfaces
        recipe=compiled['identity'].get(resident_interfaces.FIELD)
        if any(m.get('binding')=='LINKED_MEMBER' for m in (recipe or {}).get('members',[])):
            blob=(Path(compiled['directory'])/(compiled['prefix']+'.exe')).read_bytes()
            slot_issues=resident_interfaces.local_call_issues(f,slot_contribution,recipe,blob)
            if slot_issues:
                report.update(verdict='DIFFER',proof_level=None,reason='LINKED_MEMBER_SLOT_DIFFERS')
                report.setdefault('relocation_issues',[]).extend(slot_issues)
        if f.get('dead_code_extent'):
            report['dead_code_extent']=f['dead_code_extent']
            report['source_acceptance']=False
            report['extent_basis']='STAGED_COMPLETE_C_SOURCE_OBJECT'
        report['id']=f['id'];result['members'].append(report)
        cursor=stop+len(owned_tail)
    require(cursor==len(raw),'unclaimed code bytes in unit')
    equal=all(m['verdict']==('BEHAVIORAL_EQUAL' if m['id'] in behavioral_proofs else 'EQUAL') for m in result['members'])
    verdict=('ACCEPTED_WITH_BEHAVIORAL' if behavioral_proofs else 'EQUAL') if equal else 'DIFFER'
    if behavioral_proofs:
        result.update(exact_members=[m['id'] for m in result['members'] if m['id'] not in behavioral_proofs],
                      behavioral_members=list(behavioral_proofs),exact_unit=False,
                      accepted_exact_members=[m['id'] for m in result['members'] if m['id'] not in behavioral_proofs] if equal else [])
    result.update(verdict=verdict,reason=('ENTIRE_OBJECT_EXACT_MEMBERS_AND_RECORDED_BEHAVIORAL_CLAIMS' if behavioral_proofs else
                                        'ENTIRE_OBJECT_AND_ALL_MEMBER_CONTRIBUTIONS') if equal else 'MEMBER_DIFFERS',
                  # Keep the historical function-extent hash stable for
                  # generated coverage.  The explicit compiled hash includes
                  # any independently proved literal bundles in physical
                  # source-object order.
                  expected_sha256=sha256(expected),expected_compiled_sha256=sha256(expected_compiled),actual_sha256=sha256(raw),
                  normalized_sha256=sha256(expected) if equal and not behavioral_proofs else None,unclaimed_bytes=0)
    return result


def member_comparison(report,fid,source_sha256,base=None):
    """One member's promotion comparison, bound to the whole unit verdict."""
    comparison=next((m for m in report['members'] if m['id']==fid),None)
    require(comparison is not None,'unit member has no comparison: '+fid)
    # An exact member of a unit with recorded behavioral dependencies carries
    # its own exact verdict; the unit receipt keeps ACCEPTED_WITH_BEHAVIORAL.
    verdict='EQUAL' if accepted_unit(report,[fid]) else report['verdict']
    comparison=dict(comparison,id=fid,verdict=verdict,reason=report['reason'],
                    source_sha256=source_sha256,
                    unit_feedback={k:report[k] for k in ('expected_length','actual_length','reason') if k in report})
    if base is not None:
        comparison['complete_unit_receipt']=(base/'receipt.json').relative_to(verification_root()).as_posix()
        comparison['complete_unit_receipt_sha256']=sha256((base/'receipt.json').read_bytes())
    return comparison


NATURAL_POLICY=('Every linked byte comes from a recovered or candidate source object; every function of the natural '
                'interval is linked in original address order (canonical members are regression checks); unknown gaps '
                'and unlinked outside spans remain unclaimed; gap-crossing PC-relative references are accepted only '
                'when their displacement class is gap-independent')


OBJECT_GROUP_KEYS=('object_groups','object_partition','proven_object_groups','object_group_merged_declarations')


def object_group_record(trial):
    """Receipt fields of an ``--object-group`` trial (empty otherwise)."""
    if not trial.get('object_groups'):return {}
    record={k:trial[k] for k in OBJECT_GROUP_KEYS if trial.get(k)}
    record['object_group_policy']=('Each object group is one translation-unit HYPOTHESIS tested like any variant; '
                                   'it is not source-file provenance')
    return record


def write_parts(base,parts):
    (base/'parts').mkdir(exist_ok=True)
    for member_id,text in parts.items():
        (base/'parts'/(member_id+'.c')).write_text(text,encoding='ascii',newline='\n')


def retain_unit(fid,source,members,names,combined,compiled,a4_bias,owned_code_data=False,allow_gaps=False,isolated=False,member_sources=None,natural=None,merged_externals=None,
                object_record=None,parts=None,profile_record=None,harness_struct_views=False):
    report=compare_unit(members,names,compiled,a4_bias,owned_code_data,allow_gaps,combined,natural=natural)
    # Differing per-object views of one external share one harness stand-in.
    if merged_externals:report['merged_external_declarations']=merged_externals
    if harness_struct_views:report['harness_struct_views']=True
    if 'reconstructed_asm_dependencies' in compiled['identity']:
        report['reconstructed_asm_dependencies']=compiled['identity']['reconstructed_asm_dependencies']
    if 'same_overlay_exports' in compiled['identity']:
        report['same_overlay_exports']=compiled['identity']['same_overlay_exports']
    if 'resident_data_interfaces' in compiled['identity']:
        report['resident_data_interfaces']=compiled['identity']['resident_data_interfaces']
    # Object-group hypotheses and the member parts that re-derive unit.c.
    if object_record:
        require(parts is not None,'object groups require the linked member parts')
        report.update(object_record)
    member_sources=dict(member_sources or {})
    new_ids={fid,*member_sources};state=recovery()
    report.update(id=fid,profile=compiled['identity']['profile'],cache_key=compiled['cache_key'],cache_hit=compiled['cache_hit'],
                      compiler=compiled['identity'],
                      combined_source_sha256=sha256(combined.encode()),source_sha256=sha256(source.encode()),
                      dependency_sources={f['id']:dependency_digest(f['id'],state['functions'].get(f['id']) or state.get('behavioral_functions',{})[f['id']])
                                          for f in members if f['id'] not in new_ids},
                      ordered_members=[{k:f[k] for k in ('id','hunk','start','end','size','sha256')} for f in members],
                      verification_policy=(NATURAL_POLICY if natural is not None else
                                           'Every byte and member of the complete naturally compiled object; no omitted padding or data'
                                           if not allow_gaps else
                                           'Every compact linked byte belongs to a recovered source object; original gaps remain unclaimed'))
    if natural is not None:report['natural_interval']=natural
    if member_sources:
        # Several members are proved together: all of them, or none, may
        # acquire canonical source from this receipt.
        report['member_sources']={f['id']:sha256((source if f['id']==fid else member_sources[f['id']]).encode())
                                  for f in members if f['id'] in new_ids}
        report['acceptance']='ALL_NEW_MEMBERS_EQUAL_IN_ONE_COMPLETE_UNIT'
    # check_function's automatic-unit path also prepares retained provenance.
    # Bind its producer identity so fixes cannot overwrite an old unit receipt.
    verifier_files=('check_unit.py','check_function.py','function_compare.py','compiler_oracle.py','runtime_arithmetic.py')
    if profile_record:
        # Per-member profiles: each object's profile, its basis (canonical
        # proof receipt or requested/hypothesis) and the link class.
        report.update(profile_record)
        verifier_files+=('profile_compat.py','mixed_profile_oracle.py')
    if report.get('runtime_library_routes'):verifier_files+=('runtime_member_routes.py','runtime_members.py')
    if report.get('behavioral_members'):verifier_files+=('behavioral.py',)
    if report.get('reconstructed_asm_dependencies'):verifier_files+=('reconstructed_asm_dependencies.py','canonical_code_data_dependencies.py','queued_oracle.py')
    verifier_identity={p:sha256((verification_root()/'tools'/p).read_bytes()) for p in verifier_files}
    import dead_code_extents
    if dead_code_extents.mode_active():verifier_identity['dead_code_extents.py']=sha256((verification_root()/'tools/dead_code_extents.py').read_bytes())
    report['verifier_identity']=verifier_identity
    version=sha256(json_bytes(verifier_identity))[:16]
    base=None
    if not isolated:
        base=verification_root()/'build/recovery/units'/fid/compiled['cache_key']/version;base.mkdir(parents=True,exist_ok=True)
        (base/'unit.c').write_text(combined,encoding='ascii',newline='\n')
        (base/'candidate.c').write_text(source,encoding='ascii',newline='\n')
        for member_id,text in member_sources.items():
            (base/'members').mkdir(exist_ok=True)
            (base/'members'/(member_id+'.c')).write_text(text,encoding='ascii',newline='\n')
        if object_record:write_parts(base,parts)
        persisted=stable_receipt(report)
        write_json(base/'receipt.json',persisted)
    target=next(f for f in members if f['id']==fid)
    comparison=next((m for m in report['members'] if m['id']==fid),None)
    if comparison is None:
        comparison=compare_function(target,compiled,a4_bias);comparison['actual_length']=None
    verdict='EQUAL' if accepted_unit(report,[fid]) else report['verdict']
    comparison=dict(comparison,id=fid,verdict=verdict,reason=report['reason'],
                    source_sha256=report['source_sha256'],
                    unit_feedback={k:report[k] for k in ('expected_length','actual_length','reason') if k in report})
    if base is not None:
        comparison['complete_unit_receipt']=(base/'receipt.json').relative_to(verification_root()).as_posix()
        comparison['complete_unit_receipt_sha256']=sha256((base/'receipt.json').read_bytes())
    return report,comparison


def joined_source(parts,members):
    """Join source fragments while retaining one coherent record declaration.

    A historical C source unit may use one complete record declaration while
    separately recovered routines currently retain narrower views of it.  The
    first fragment supplies the declaration; later duplicate tags and extern
    globals are removed before Manx sees the one physical source object.
    """
    return joined_texts([parts[m['id']] for m in members])


def partitioned_objects(members,names,parts,join_direct_callees=False,with_members=False):
    """Return ordinary source objects in original CODE order.

    With ``join_direct_callees``, only adjacent functions with a proven
    same-node direct edge share an object.  This is enough for Manx to retain
    its normal short local branches without claiming bytes across a gap.
    """
    if not join_direct_callees:
        return [dict(source=parts[m['id']],**({'members':[m['id']]} if with_members else {})) for m in members]
    callees={m['id']:{c['id'] for c in m['direct_callees'] if c['hunk']==m['hunk']}
              for m in members}
    groups=[];current=[]
    for member in members:
        if current:
            previous=current[-1]
            contiguous=previous['end']==member['start']
            linked=(member['id'] in callees[previous['id']] or
                    previous['id'] in callees[member['id']])
            if not (contiguous and linked):groups.append(current);current=[]
        current.append(member)
    if current:groups.append(current)
    require(any(len(group)>1 for group in groups),
            'joined local source proof requires an adjacent direct-call pair')
    result=[]
    for group in groups:
        extra={'members':[m['id'] for m in group]} if with_members else {}
        if len(group)==1:
            result.append(dict(source=parts[group[0]['id']],**extra))
            continue
        text=joined_source(parts,group)
        # Declarations for definitions in this source object force external
        # linkage in Manx.  Calls to functions in other groups remain externs.
        for member in group:
            name=names[member['id']]
            pattern=r'\bextern\s+(?:int|long|short|char|void)\s+'+re.escape(name)+r'\s*\(\s*\)\s*;'
            text=re.sub(pattern,'',text)
        result.append(dict(source=text,**extra))
    return result


def proven_object_partition(receipt):
    """Ordinary source objects of an accepted unit receipt, as ordered member-id lists.

    A receipt compiled without an object partition was one object.  A
    partitioned receipt is read from its own hash-checked compile-cache
    artifacts: each object's assembler output names the functions it defines.
    Returns ``None`` when that evidence is unavailable.
    """
    ids=[x['id'] for x in receipt.get('ordered_members') or []]
    labels=(receipt.get('compiler') or {}).get('object_labels')
    if labels is None:return [ids]
    from compiler_oracle import cached
    compiled=cached(receipt.get('cache_key',''))
    if compiled is None or compiled.get('status')!='COMPILED' or compiled['identity'].get('object_labels')!=labels:return None
    by_symbol={'_'+('recovered' if x['id']==receipt['id'] else 'F_h%02d_%04X'%(x['hunk'],x['start'])):x['id']
               for x in receipt['ordered_members']}
    directory=Path(compiled['directory']);objects=[];placed=[]
    for label in labels:
        name=compiled['prefix'] if label=='candidate' else compiled['prefix']+'_'+label
        path=directory/(name+'.asm')
        if not path.is_file():return None
        defined=[by_symbol[n] for n in re.findall(r'^(_\w+):',path.read_text(errors='replace'),re.M) if n in by_symbol]
        objects.append(sorted(defined,key=ids.index));placed+=defined
    if sorted(placed)!=sorted(ids):return None
    return objects


def proven_object_members(fid,ledger):
    """Other members of the multi-member natural object in which ``fid`` was proved.

    Uses the same hash-checked evidence as ``proven_unit_groups``: the
    member's own proof, its accepted ``complete_unit_receipt`` and that
    receipt's ordinary object partition, with every co-member still canonical
    at its proved source hash.  Returns ``[]`` when there is no such object.
    """
    item=(ledger.get('functions') or {}).get(fid)
    if not item or not item.get('proof'):return []
    proof_path=verification_root()/item['proof']
    if not proof_path.is_file():return []
    comparison=json.loads(proof_path.read_text()).get('comparison') or {}
    receipt_path=comparison.get('complete_unit_receipt')
    if not receipt_path:return []
    path=verification_root()/receipt_path
    if not path.is_file() or sha256(path.read_bytes())!=comparison.get('complete_unit_receipt_sha256'):return []
    receipt=json.loads(path.read_text())
    if not accepted_unit(receipt) or len(receipt.get('ordered_members') or [])<2:return []
    partition=proven_object_partition(receipt)
    if partition is None:return []
    proved={**receipt.get('dependency_sources',{}),**receipt.get('member_sources',{}),receipt['id']:receipt.get('source_sha256')}
    # Grouping is an object-boundary fact, not exact credit. Behavioral
    # co-members keep their canonical source hash and are re-proved separately.
    functions={**ledger.get('behavioral_functions',{}),**ledger['functions']}
    for ids in partition:
        if fid in ids and len(ids)>1:
            if not all(covers(functions.get(x) or {},proved.get(x)) for x in ids):return []
            return [x for x in ids if x!=fid]
    return []


def proven_unit_groups(members,new_ids,ledger=None):
    """Canonical member runs with independent same-object evidence.

    Existing runs come from a canonical member's own proof: its
    ``complete_unit_receipt`` (hash-checked, accepted verdict) and that receipt's
    ordinary object partition (``proven_object_partition``).  Every object of
    two or more members becomes a group here when all of its members are
    canonical in this unit, still have the proved source hashes, and are
    consecutive in this unit's address order (so no other linked function
    would have to enter that object).  Returns ``(groups, skipped)``;
    ``skipped`` lists receipts or objects not applied and why. A local call
    to an observed root A4-slot export also establishes same-object membership;
    that span must contain every canonical contribution with no unowned gap.
    """
    ledger=ledger or recovery()
    functions={**ledger.get('behavioral_functions',{}),**ledger['functions']}
    order=[m['id'] for m in members]
    groups=[];skipped=[];seen=set()
    for m in members:
        item=functions.get(m['id'])
        if m['id'] in new_ids or not item or not item.get('proof'):continue
        proof_path=verification_root()/item['proof']
        if not proof_path.is_file():continue
        comparison=json.loads(proof_path.read_text()).get('comparison') or {}
        receipt_path=comparison.get('complete_unit_receipt')
        if not receipt_path or receipt_path in seen:continue
        seen.add(receipt_path)
        def skip(reason,ids=None):
            skipped.append(dict(receipt=receipt_path,reason=reason,**({'object':ids} if ids else {})))
        path=verification_root()/receipt_path
        if not path.is_file() or sha256(path.read_bytes())!=comparison.get('complete_unit_receipt_sha256'):
            skip('RECEIPT_MISSING_OR_CHANGED');continue
        receipt=json.loads(path.read_text())
        if not accepted_unit(receipt) or len(receipt.get('ordered_members') or [])<2:continue
        partition=proven_object_partition(receipt)
        if partition is None:
            skip('PROVEN_OBJECT_PARTITION_UNAVAILABLE');continue
        proved={**receipt.get('dependency_sources',{}),**receipt.get('member_sources',{}),receipt['id']:receipt.get('source_sha256')}
        for ids in partition:
            if len(ids)<2:continue
            if any(x not in order or x in new_ids for x in ids):
                skip('PROVEN_MEMBERS_NOT_ALL_CANONICAL_IN_UNIT',ids);continue
            if not all(covers(functions.get(x) or {},proved.get(x)) for x in ids):
                skip('PROVEN_SOURCE_CHANGED',ids);continue
            at=order.index(ids[0])
            if order[at:at+len(ids)]!=ids:
                skip('PROVEN_MEMBERS_NOT_CONSECUTIVE_HERE',ids);continue
            if ids not in groups:groups.append(ids)
    # A PC-relative call to an independently observed root A4-slot export
    # proves a local object too. Every intervening contribution must already
    # be canonical, present, and contiguous including its separately proved tail.
    for caller,callee in resident_slot_pairs(members):
        lo,hi=sorted((order.index(caller['id']),order.index(callee['id'])))
        span=members[lo:hi+1];ids=[m['id'] for m in span]
        if any(x in new_ids or x not in functions for x in ids):continue
        require(all(a['end']+len(proven_tail(a,ledger)[0])==b['start'] for a,b in zip(span,span[1:])),
                'resident slot local object has unowned gaps')
        if ids not in groups:groups.append(ids)
    # Overlapping proven objects describe one source object here.
    merged=[]
    for ids in sorted(groups,key=lambda g:order.index(g[0])):
        if merged and order.index(ids[0])<=order.index(merged[-1][-1]):
            merged[-1]=merged[-1]+[x for x in ids if x not in merged[-1]]
        else:merged.append(list(ids))
    return merged,skipped


def short_call(caller,callee):
    """Same-object call evidence (BSR, or PC-relative JSR to an overlay export)."""
    from recovery_evidence import same_object_call
    return same_object_call(caller,callee)


def validate_object_groups(members,object_groups,new_ids,proven_groups=(),tails=None,ledger=None):
    """Normalize ``--object-group`` hypotheses against one prepared unit.

    Each group names two or more unit members that become ONE ordinary
    source object (one translation-unit hypothesis, never source-file
    provenance).  Members are taken in original address order and must be
    consecutive linked members with no original byte between them (a
    compaction span or unknown gap cannot sit inside one object).  A group is
    all new members, or includes a canonical member only when that member's
    whole proven object group (``proven_unit_groups``) lies inside it; a
    proven group may not be split.  Returns address-ordered id lists.
    """
    order=[m['id'] for m in members];by={m['id']:m for m in members};tails=dict(tails or {})
    seen=set();result=[]
    for group in object_groups:
        ids=list(group)
        require(len(ids)>1 and len(set(ids))==len(ids),'--object-group needs two or more distinct member ids')
        for x in ids:
            require(x in by,'--object-group member is not linked in this unit: '+x)
            require(x not in seen,'member appears in two object groups: '+x)
        seen.update(ids)
        ids.sort(key=order.index)
        at=order.index(ids[0])
        require(order[at:at+len(ids)]==ids,'object group is not consecutive in address order; intervening member '+
                next((x for x in order[at:at+len(ids)] if x not in ids),'?'))
        for a,b in zip(ids,ids[1:]):
            require(by[a]['end']+tails.get(a,0)==by[b]['start'],
                    'object group spans original bytes it does not own between %s and %s'%(a,b))
        for proven in proven_groups:
            inside=[x for x in proven if x in ids]
            require(not inside or len(inside)==len(proven),'object group splits a proven canonical object: '+','.join(proven))
        for x in ids:
            if x in new_ids or any(x in p for p in proven_groups):continue
            # A canonical member proved standalone may join only on positive
            # same-object evidence: an original short BSR between it and a
            # member of this group (Manx emits BSR only within one object).
            # A member of any recorded multi-member object never joins here.
            from recovery_evidence import evidenced_span_member
            require(not proven_object_members(x,ledger or recovery()) and evidenced_span_member(x,ids,by),
                    'canonical member joins an object group without agreeing proven grouping: '+x)
        result.append(ids)
    return sorted(result,key=lambda g:order.index(g[0]))


def grouped_objects(members,names,parts,join_direct_callees,proven_groups,object_groups=(),with_members=False):
    """Ordinary objects in original order, keeping proven natural units together.

    Without ``proven_groups`` or ``object_groups`` this is exactly the
    historical partition (one object per member, or ``partitioned_objects``
    with joined callees).  An ``object_groups`` entry (validated by
    ``validate_object_groups``) is one object built by
    ``recovery_evidence.group_object_source``; its objects carry ``members``.
    """
    if not proven_groups and not object_groups:
        return partitioned_objects(members,names,parts,join_direct_callees,with_members)
    owner={}
    for index,ids in enumerate(proven_groups):
        for x in ids:owner[x]=('proven',index)
    for index,ids in enumerate(object_groups):
        for x in ids:owner[x]=('object',index)
    callees={m['id']:{c['id'] for c in m['direct_callees'] if c['hunk']==m['hunk']} for m in members}
    groups=[];current=[]
    for member in members:
        if current:
            previous=current[-1]
            same=owner.get(member['id']) is not None and owner.get(member['id'])==owner.get(previous['id'])
            joined=(join_direct_callees and previous['end']==member['start'] and
                    (member['id'] in callees[previous['id']] or previous['id'] in callees[member['id']]))
            if not (same or joined):groups.append(current);current=[]
        current.append(member)
    if current:groups.append(current)
    result=[]
    for group in groups:
        ids=[m['id'] for m in group]
        texts=[parts[x] for x in ids];own=[names[x] for x in ids]
        if len(group)==1:obj=dict(source=texts[0])
        elif owner.get(ids[0],('',))[0]=='object':
            text,merged=group_object_source(texts,own);obj=dict(source=text)
            if merged:obj['merged_external_declarations']=merged
        else:obj=dict(source=proven_object_source(texts,own))
        if object_groups or with_members:obj['members']=ids
        result.append(obj)
    return result


def gap_partitioned_objects(members,names,parts,with_members=False):
    """Keep a gap proof in ordinary objects when no adjacent pair can join.

    Joining an adjacent direct caller and callee preserves Manx's short local
    call form where the original source object proves it.  A real source gap
    can instead leave every recovered member in its own ordinary object; that
    remains a complete linked proof and must not be rejected merely because
    there is no eligible pair to join.
    """
    try:
        return partitioned_objects(members,names,parts,True,with_members)
    except FormatError as exc:
        if str(exc)!='joined local source proof requires an adjacent direct-call pair':
            raise
        return partitioned_objects(members,names,parts,False,with_members)


def promote_unit_members(fid,source,member_sources,members,report,comparison,compiled,state,*,replace_canonical=False,regression=None,canonical_refs=None):
    """Promote every new member of one EQUAL unit, or none of them.

    All preconditions are checked before the first canonical write, and the
    host regression suite runs once for the whole unit, so a failure cannot
    leave a cycle half-promoted.  Each member keeps its own authored source;
    all proofs name the same complete-unit receipt.
    """
    import check_function
    behavioral_deps=set(report.get('behavioral_members',()))
    require(accepted_unit(report) and
            all(m['verdict']==('BEHAVIORAL_EQUAL' if m['id'] in behavioral_deps else 'EQUAL') for m in report['members']),
            'multi-member promotion requires every exact member EQUAL and every behavioral dependency re-proved')
    require(not behavioral_deps&({fid}|set(member_sources)),'behavioral members are never promoted as exact')
    require(comparison.get('complete_unit_receipt'),'multi-member promotion requires a retained unit receipt')
    sources={fid:source,**member_sources};by_id={f['id']:f for f in members}
    ledger=recovery()['functions'];plan=[]
    for member_id,text in sources.items():
        digest=sha256(text.encode('ascii'))
        require(report['member_sources'].get(member_id)==digest,'unit receipt does not name member source: '+member_id)
        canonical=ledger.get(member_id)
        require(not canonical or canonical['source_sha256']==digest or replace_canonical,
                'already promoted with another source; preserve canonical source: '+member_id)
        f=by_id[member_id]
        for other,item in list(ledger.items())+list(recovery().get('behavioral_functions',{}).items()):
            e=item['evidence_extent']
            require(other==member_id or e['hunk']!=f['hunk'] or e['end']<=f['start'] or e['start']>=f['end'],
                    'promotion would overlap canonical source ownership: '+other)
        member_report=comparison if member_id==fid else member_comparison(report,member_id,digest)
        member_report=dict(member_report,complete_unit_receipt=comparison['complete_unit_receipt'],
                           complete_unit_receipt_sha256=comparison['complete_unit_receipt_sha256'])
        member_state=state if member_id==fid else 'FUNCTION_CODE_MATCH'
        if member_report.get('proof_level')=='FUNCTION_WITH_DATA_MATCH':
            # A member that owned its literal tail before keeps it (``proven_tail``).
            check_function.owned_code_data_boundary(f,evidence(),member_report)
            member_state='FUNCTION_WITH_DATA_MATCH'
        plan.append((member_id,text,member_report,member_state))
    if regression is None:regression=check_function.regression_receipt()
    refs=canonical_refs or {}
    return [promote(member_id,text,member_report,compiled,by_id[member_id],state=member_state,replace_canonical=replace_canonical,
                    regression=regression,canonical_ref=refs.get(member_id))
            for member_id,text,member_report,member_state in plan]


def external_stand_in_source(combined,local_functions,target_node):
    """Harness input defining each external stand-in exactly once.

    With separate objects, every member object keeps its own ``extern``
    declarations (``void F_h00_3674()`` in one, ``int F_h00_3674()`` in
    another).  The oracle harness defines one naturally allocated stand-in per
    distinct declaration, so differing views of one external identity would
    become duplicate definitions.  Keep only the first declaration of each such
    name for the harness input (``recovery_evidence.stand_in_source``, which
    also re-derives it from a retained ``unit.c``); member objects still
    compile their own declarations and the linker binds them to the one
    stand-in symbol.  Stand-ins are harness code and never claimed bytes.
    Without a conflicting declaration the combined source is returned
    unchanged, so every previously compiling unit keeps its cache identity.
    """
    from compiler_oracle import overlay_proxies
    skip=set(local_functions)|{p['name'] for p in overlay_proxies(combined,target_node)}
    return stand_in_source(combined,skip)


def canonical_member_profile(member_id,ledger=None):
    """Profile of a canonical member, read from its own hash-checked proof."""
    from profile_compat import proof_profile
    ledger=ledger or recovery();item=ledger['functions'].get(member_id) or ledger.get('behavioral_functions',{}).get(member_id)
    require(item is not None and item.get('proof'),'canonical member has no proof receipt: '+member_id)
    path=verification_root()/item['proof']
    require(path.is_file() and sha256(path.read_bytes())==item.get('proof_sha256'),
            'canonical proof receipt missing or changed: '+member_id)
    proof=json.loads(path.read_text())
    require(proof.get('id')==member_id and proof.get('source_sha256')==item['source_sha256'],
            'canonical proof identity differs: '+member_id)
    profile=proof['profile'] if item.get('state')=='BEHAVIORAL_CHAR_RETURN' else proof_profile(proof,member_id)
    return dict(profile=profile,basis='CANONICAL_PROOF',proof=item['proof'],
                proof_sha256=item['proof_sha256'],proof_cache_key=proof.get('cache_key'))


def member_profile_plan(members,profile,new_ids,hypotheses=None,ledger=None):
    """``({id: {profile, basis, ...}}, link class)`` for a per-member profile unit.

    Canonical members take the profile of their own proof; new members take
    the requested ``profile`` or a recorded ``--member-profile`` hypothesis.
    Every profile must share one established ``profile_compat`` link class.
    """
    from profile_compat import link_class
    hypotheses=dict(hypotheses or {});ids={m['id'] for m in members}
    for member_id,p in hypotheses.items():
        require(member_id in ids and member_id in new_ids,'--member-profile names no new member of this unit: '+member_id)
        require(p in PROFILES,'unsupported --member-profile profile: '+str(p))
    plan={}
    for m in members:
        if m['id'] not in new_ids:plan[m['id']]=canonical_member_profile(m['id'],ledger)
        elif m['id'] in hypotheses:plan[m['id']]=dict(profile=hypotheses[m['id']],basis='MEMBER_PROFILE_HYPOTHESIS')
        else:plan[m['id']]=dict(profile=profile,basis='REQUESTED_PROFILE')
    return plan,link_class([profile,*(v['profile'] for v in plan.values())])


def apply_member_profiles(trial,plan,link_compatibility,single_object=None):
    """Give every source object the one profile of its members.

    ``trial['objects']`` must carry ``members`` (``with_members``); a single
    combined object is described by ``single_object`` (its member ids).  Only
    when some object differs from the trial profile does the trial gain
    ``object_profiles``/``member_profiles`` (and a distinct cache identity in
    ``mixed_profile_oracle``); otherwise it is the ordinary trial.  Returns
    the receipt record.
    """
    from profile_compat import POLICY
    objects=trial.get('objects')
    if objects is None:
        require(single_object is not None,'per-member profiles require separate ordinary source objects')
        partition=[list(single_object)]
    else:
        require(all(o.get('members') for o in objects),'per-member profiles need the member ids of every source object')
        partition=[list(o['members']) for o in objects]
    object_profiles=[]
    for ids in partition:
        found=sorted({plan[x]['profile'] for x in ids})
        require(len(found)==1,('OBJECT_MIXES_MEMBER_PROFILES: one source object joins %s with profiles %s'
                               +('' if objects is not None else '; per-member profiles need separate ordinary objects'))
                %(','.join(ids),','.join(found)))
        object_profiles.append(found[0])
    member_profiles={x:v['profile'] for x,v in plan.items()}
    mixed=any(p!=trial['profile'] for p in object_profiles)
    if mixed:
        trial['object_profiles']=object_profiles;trial['member_profiles']=member_profiles
    return dict(per_member_profiles=True,member_profiles=member_profiles,
                member_profile_basis={x:{k:v for k,v in item.items() if k!='profile'} for x,item in plan.items()},
                member_profile_hypotheses={x:v['profile'] for x,v in plan.items() if v['basis']=='MEMBER_PROFILE_HYPOTHESIS'},
                object_profile_partition=partition,object_profiles=object_profiles,link_profile=trial['profile'],
                link_compatibility=link_compatibility,mixed_object_profiles=mixed,member_profile_policy=POLICY)


def compile_trials(trials):
    """Units with special object structure keep their dedicated routes; the base
    compiler is the shared backend-aware queue (vamos or WinUAE)."""
    if any(t.get('reconstructed_asm_dependencies') for t in trials):
        return compile_many(trials)
    if any(t.get('mixed_object_dependencies') for t in trials):
        import queued_oracle
        return queued_oracle.compile_many(trials)
    if not any(t.get('object_profiles') for t in trials) or getattr(compile_many,'supports_object_profiles',False) is True:
        return compile_many(trials)
    import mixed_profile_oracle
    return mixed_profile_oracle.compile_many(trials,base=compile_many)


def unit_trials(fid,members,names,parts,combined,profiles,separate_objects,join_direct_callees,member_sources,proven_groups=(),
                object_groups=(),per_member_profiles=False,profile_hypotheses=None):
    """``proven_groups`` (natural-interval only) keeps canonical runs that
    were proved as one natural object in that one object; ``object_groups``
    (validated ``--object-group`` hypotheses) compiles each group as one.
    ``per_member_profiles`` (separate objects only) compiles each object with
    its members' profile (``member_profile_plan``); the receipt record is
    kept in ``trial['profile_record']``."""
    target,_=validated_function(fid)
    node=target['hunk']-2 if target['node']!='resident' else 0
    trials=[]
    for p in profiles:
        trial=dict(source=combined,profile=p,target_node=node)
        if separate_objects:
            # Preserve historical module boundaries when their ordinary link
            # codegen matters (for example JSR instead of an intra-object BSR).
            trial['objects']=grouped_objects(members,names,parts,join_direct_callees,proven_groups,object_groups,
                                             with_members=per_member_profiles)
            if proven_groups:trial['proven_object_groups']=[list(g) for g in proven_groups]
            if object_groups:
                trial['object_groups']=[list(g) for g in object_groups]
                trial['object_partition']=[o['members'] for o in trial['objects']]
                merged_in_objects={x:o['merged_external_declarations'] for o in trial['objects']
                                   if o.get('merged_external_declarations') for x in o['members'][:1]}
                if merged_in_objects:trial['object_group_merged_declarations']=merged_in_objects
            trial['local_functions']=[names[m['id']] for m in members if m['id']!=fid]
            roots=unit_export_roots(members,names,fid) if node else None
            if roots is not None:trial['same_overlay_exports']=roots
            # A new member's extern for the entry is a real cross-object call
            # into this unit; the harness must not define a stand-in for it.
            # Added only when present, so ordinary unit cache keys are stable.
            if member_sources and re.search(r'\bextern\s+(?:int|long|short|char|void)\s+recovered\s*\(\s*\)\s*;',combined):
                trial['local_functions'].append('recovered')
            # Each object keeps its own declarations; the shared harness
            # defines every external stand-in once.
            trial['source'],merged=external_stand_in_source(combined,trial['local_functions'],node)
            if merged:trial['merged_external_declarations']=merged
            # Harness storage keeps each global's own struct view when the
            # first body of a shared tag would undersize it (recorded, so
            # retained units without the field re-derive unchanged).
            viewed=struct_view_source(trial['source'])
            if viewed!=trial['source']:trial['source']=viewed;trial['harness_struct_views']=True
            if per_member_profiles:
                plan,klass=member_profile_plan(members,p,{fid,*(member_sources or ())},profile_hypotheses)
                trial['profile_record']=apply_member_profiles(trial,plan,klass)
        import mixed_object_dependencies as mixed
        dependencies=mixed.derive(members)
        if dependencies:
            mixed.configure(trial,dependencies)
        import reconstructed_asm_dependencies as assembled
        assembled.configure(trial,assembled.derive(members,verification_root(),recovery()))
        import runtime_member_routes
        # Behavioral dependencies retain their accepted standalone mechanical
        # external bindings. Routing them to library symbols would introduce
        # an alias proof absent from their recorded comparison (e.g. Read).
        routed_members=[m for m in members if m['id'] not in recovery().get('behavioral_functions',{})]
        # These new units retain the ordinary mechanical external harness
        # bindings. Eager OS-library aliases have no linked comparison here;
        # only the canonical ASM members are substituted by this recipe.
        routes=runtime_member_routes.derive(routed_members,trial['source']) if not trial.get(assembled.FIELD) else []
        if routes:
            runtime_member_routes.register(trial['source'],routes)
            trial['runtime_library_routes']=routes
        import helper_exports
        helper_exports.register(trial['source'],helper_exports.original_helpers(members))
        if node==0:
            from resident_interfaces import derive
            from game_image import game
            blob,model,_=game()
            _,ledger=validated_function(fid)
            interfaces=derive(members,trial['source'],blob,model,ledger['a4']['bias'])
            if interfaces is not None:trial['resident_data_interfaces']=interfaces
        trials.append(trial)
    return trials


def stand_in_summary(trial):
    """Harness stand-in definitions of one trial: merged views and any duplicate name."""
    from compiler_oracle import harness
    text=harness(trial['source'],trial.get('target_node',1),trial.get('local_functions',()),entry_function=trial.get('entry_function','recovered'),
                 same_overlay_exports=trial.get('same_overlay_exports'),resident_data_interfaces=trial.get('resident_data_interfaces'))
    defined=re.findall(r'^'+EXTERN_FUNCTION+r'\s*\{',text,re.M)
    counts={}
    for name in defined:counts[name]=counts.get(name,0)+1
    return dict(harness_function_stand_ins=len(defined),
                duplicate_stand_in_definitions=sorted(n for n,c in counts.items() if c>1),
                merged_external_declarations=trial.get('merged_external_declarations',{}))


def trial_cache_key(trial,inspect_cache=True):
    """The compile-cache identity of one trial, computed without compiling."""
    from compiler_oracle import identity,object_specs,cached
    if trial.get('object_profiles'):
        from mixed_profile_oracle import trial_key
        key=trial_key(trial);return key,inspect_cache and cached(key) is not None
    if trial.get('reconstructed_asm_dependencies'):
        from queued_oracle import trial_plan
        key=trial_plan(trial)[0];return key,inspect_cache and cached(key) is not None
    if trial.get('mixed_object_dependencies'):
        from queued_oracle import trial_plan
        key=trial_plan(trial)[0];return key,inspect_cache and cached(key) is not None
    objects=object_specs(trial) if trial.get('objects') is not None else None
    key=identity(trial['source'],trial['profile'],trial.get('target_node',1),objects,trial.get('local_functions',()),
                 extra_libraries=trial.get('extra_libraries',()),
                 same_overlay_exports=trial.get('same_overlay_exports'),resident_data_interfaces=trial.get('resident_data_interfaces'))[0]
    return key,inspect_cache and cached(key) is not None


@scoped
def check(fid,path,profiles,promote_equal=True,owned_code_data=False,separate_objects=True,allow_gaps=False,join_direct_callees=False,isolated=False,output_dir=None,member_sources=None,natural_interval=None,prepare_only=False,
          object_groups=None,per_member_profiles=False,member_profiles=None,replace_canonical=False,with_m_lib=False,
          regression=None,canonical_refs=None):
    """Complete-unit check (exact members plus recorded behavioral dependencies). ``member_sources`` ({id: path}) adds new
    members authored with the entry; acceptance is then the complete unit.

    ``natural_interval`` (``START..END``) links every function of that
    interval in original order; ``prepare_only`` returns the planned unit
    (members, spacing, gap crossings, trial cache keys) without compiling.
    ``object_groups`` (lists of member ids) compiles each group as one
    ordinary object: a translation-unit hypothesis, never provenance.
    ``per_member_profiles`` (separate objects) compiles canonical members with
    their own proof's profile and new members with the requested profile or
    ``member_profiles`` ({id: profile}, a recorded hypothesis)."""
    import dead_code_extents
    require(not dead_code_extents.mode_active() or isolated,'dead-code view requires isolated exact comparison')
    if isolated or prepare_only:promote_equal=False
    member_profiles=dict(member_profiles or {})
    per_member_profiles=bool(per_member_profiles or member_profiles)
    require(not per_member_profiles or separate_objects,'--per-member-profiles requires --separate-objects')
    require(fid not in member_profiles,'the entry member compiles with --profile, not --member-profile')
    require(not allow_gaps or separate_objects,'original-gap proof requires separate ordinary source objects')
    require(not join_direct_callees or separate_objects,'joined local source proof requires separate ordinary source objects')
    if natural_interval is not None:
        natural_interval=parse_interval(natural_interval)
        require(not allow_gaps,'--natural-interval replaces --allow-original-gaps; its gaps are listed and classified')
    output_root=None
    if isolated and output_dir is not None:
        from check_function import isolated_output_root
        output_root=isolated_output_root(output_dir)
    member_sources={k:read_source_text(verification_root(), v, scratch=True, names_root=None, encoding=None, errors='strict') for k,v in (member_sources or {}).items()}
    resident_groups=bool(object_groups) and validated_function(fid)[0]['node']=='resident'
    source=read_source_text(verification_root(), path, scratch=True, names_root=None, encoding=None, errors='strict');members,names,parts,combined,ledger=prepare_unit(
        fid,source,True,allow_gaps,remove_stale_externs=not separate_objects,member_sources=member_sources,
        natural_interval=natural_interval,local_calls_only=resident_groups)
    natural=None
    if natural_interval is not None:
        natural=natural_interval_plan(members,natural_interval,{fid,*member_sources},owned_code_data,fid,ledger['functions'])
        # Like --allow-original-gaps, a compacted link keeps ordinary object
        # boundaries; one combined object is accepted only without spans,
        # where the natural interval is the ordinary contiguous unit.
        require(separate_objects or not natural['compaction_spans'],
                'natural-interval proof across compaction spans requires separate ordinary source objects')
    reports=[];proven_groups=[]
    if (natural is not None or object_groups) and separate_objects:
        # Canonical members proved together as one natural object stay one
        # object; splitting them would change their proved local call forms.
        proven_groups,skipped=proven_unit_groups(members,{fid,*member_sources},ledger=recovery())
        if natural is not None:
            natural['proven_object_groups']=proven_groups
            if skipped:natural['proven_object_groups_not_applied']=skipped
    if object_groups:
        require(separate_objects,'--object-group requires --separate-objects')
        require(not join_direct_callees,'--object-group replaces --join-direct-callees; name the joined members explicitly')
        if natural is not None:
            tails={r['id']:r['tail_bytes'] for r in natural['members']}
        else:
            current=recovery();tails={f['id']:len(proven_tail(f,current)[0]) for f in members}
            if owned_code_data and not tails.get(fid):
                # The entry's independently evidenced literal tail is part of
                # its own object contribution (verified by compare_unit).
                from owned_code_data import expected_string_tail
                try:tails[fid]=len(expected_string_tail(next(m for m in members if m['id']==fid))[0])
                except FormatError:pass
        object_groups=validate_object_groups(members,object_groups,{fid,*member_sources},proven_groups,tails,recovery())
    trials=unit_trials(fid,members,names,parts,combined,profiles,separate_objects,join_direct_callees,member_sources,proven_groups,
                       object_groups or (),per_member_profiles,member_profiles)
    if with_m_lib:
        # Float members call m.lib's FFP operators; link the pinned m.lib after
        # c.lib exactly as check_function --with-m-lib does.
        # The link and all FFP-using members retain the pinned default profile.
        # Compatible +D integer objects may retain their canonical proof profile;
        # mixed_identity still verifies the common tools, ABI and c.lib hashes.
        require(all(t['profile']=='aztec36' for t in trials),
                '--with-m-lib requires the standard aztec36 link profile')
        for t in trials:t['extra_libraries']=['m.lib']
    if prepare_only:
        from dead_code_extents import replay_context
        replay=replay_context()
        if replay is not None:replay['prepared_unit']=(members,names,parts,combined,ledger)
        keys=[trial_cache_key(t,inspect_cache=replay is None) for t in trials]
        plan=dict(verdict='PREPARED_NOT_COMPILED',id=fid,
                  ordered_members=[dict(id=m['id'],start=m['start'],end=m['end'],size=m['size'],
                                        role='new' if m['id']==fid or m['id'] in member_sources else 'canonical',
                                        linked_name=names[m['id']]) for m in members],
                  objects=len(trials[0].get('objects') or [None]) if trials else 0,
                  trials=[dict(profile=t['profile'],cache_key=k,cached=c,**stand_in_summary(t),
                               **({'mixed_object_dependencies':t['mixed_object_dependencies']} if t.get('mixed_object_dependencies') else {}),
                               **({'reconstructed_asm_dependencies':t['reconstructed_asm_dependencies']} if t.get('reconstructed_asm_dependencies') else {}),
                               **({'member_profiles':t['profile_record']['member_profiles'],
                                   'object_profiles':t['profile_record']['object_profiles'],
                                   'mixed_object_profiles':t['profile_record']['mixed_object_profiles']}
                                  if t.get('profile_record') else {}))
                          for t,(k,c) in zip(trials,keys)],
                  combined_source_sha256=sha256(combined.encode()))
        if natural is not None:plan['natural_interval']=natural
        if object_groups:plan.update(object_group_record(trials[0]))
        return [plan]
    for trial,compiled in zip(trials,compile_trials(trials)):
        record=object_group_record(trial)
        if trial.get('reconstructed_asm_dependencies'):record['reconstructed_asm_dependencies']=trial['reconstructed_asm_dependencies']
        if trial.get('mixed_object_dependencies'):record['mixed_object_dependencies']=trial['mixed_object_dependencies']
        if trial.get('runtime_library_routes'):record['runtime_library_routes']=trial['runtime_library_routes']
        report,comparison=retain_unit(fid,source,members,names,combined,compiled,ledger['a4']['bias'],owned_code_data,allow_gaps,isolated,
                                      member_sources=member_sources,natural=natural,
                                      merged_externals=trial.get('merged_external_declarations'),
                                      object_record=record,parts=parts if record else None,
                                      profile_record=trial.get('profile_record'),
                                      harness_struct_views=trial.get('harness_struct_views',False))
        new_ids={fid,*member_sources}
        accepted=accepted_unit(report,new_ids)
        if accepted and promote_equal:
            require(report['verdict']=='EQUAL' or not replace_canonical,'canonical replacement requires an exact unit')
            target=next(f for f in members if f['id']==fid);canonical=recovery()['functions'].get(fid)
            if owned_code_data:
                from check_function import owned_code_data_boundary
                owned_code_data_boundary(target,ledger,comparison)
                state='FUNCTION_WITH_DATA_MATCH'
            else:
                state='FUNCTION_CODE_MATCH'
            if member_sources:
                report['promotions']=promote_unit_members(fid,source,member_sources,members,report,comparison,compiled,state,
                    replace_canonical=replace_canonical,regression=regression,canonical_refs=canonical_refs)
            elif not canonical or canonical['source_sha256']==report['source_sha256']:
                promote(fid,source,comparison,compiled,target,state=state)
            elif replace_canonical:
                # A structured rewrite of a proved source needs the same exact
                # unit verdict and the same compiled result, or nothing changes.
                import canonical_replacement
                report['promotion']=canonical_replacement.replace(fid,lambda gate:promote(fid,source,comparison,compiled,target,state=state,
                    replace_canonical=True,regression=gate,canonical_ref=(canonical_refs or {}).get(fid)),regression=regression)
        if isolated and output_root is not None:
            base=output_root/fid/(compiled['identity']['profile']+'-'+compiled['cache_key'][:12]);base.mkdir(parents=True,exist_ok=True)
            (base/'unit.c').write_text(combined,encoding='ascii',newline='\n')
            (base/'candidate.c').write_text(source,encoding='ascii',newline='\n')
            for member_id,text in member_sources.items():
                (base/'members').mkdir(exist_ok=True)
                (base/'members'/(member_id+'.c')).write_text(text,encoding='ascii',newline='\n')
            if record:write_parts(base,parts)
            write_json(base/'receipt.json',stable_receipt(report))
        reports.append(report)
    if not isolated:save_rank()
    return reports


def parse_object_groups(values):
    """``['A,B', 'C,D,E']`` -> ``[['A','B'], ['C','D','E']]`` (``None`` when empty)."""
    groups=[[x.strip() for x in str(v).split(',') if x.strip()] for v in values or ()]
    return groups or None


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('id');ap.add_argument('source',type=Path)
    ap.add_argument('--profile',action='append',choices=sorted(PROFILES));ap.add_argument('--no-promote',action='store_true')
    ap.add_argument('--owned-code-data',action='store_true',help='prove only the target function\'s adjacent PC-relative CODE string tail')
    ap.add_argument('--separate-objects',action='store_true',default=True,help='default: compile each proven unit member as an ordinary object before the normal overlay link')
    ap.add_argument('--allow-original-gaps',action='store_true',help='with separate objects, prove compact linked source ownership across known but unreconstructed original gaps')
    ap.add_argument('--join-direct-callees',action='store_true',help='compile the target and its following direct same-node callees as one ordinary source object')
    ap.add_argument('--replace-canonical',action='store_true',help='replace the existing canonical source with this EQUAL source (single target, no --member)')
    ap.add_argument('--dead-code-extent',nargs='?',const='ENTRY',help='isolated only: exact complete-C object comparison using a strict staged dead-code view; never promotion')
    ap.add_argument('--isolated',action='store_true',help='run exact unit comparison without writing recovery units, proofs, ledger, or ranking')
    ap.add_argument('--output-dir',type=Path,help='with --isolated, save source and JSON reports under experiments/ or build/')
    ap.add_argument('--member',action='append',default=[],metavar='ID=SOURCE',
                    help='another new (not yet canonical) unit member and its source; repeat. The unit is accepted only if every member is EQUAL')
    ap.add_argument('--natural-interval',metavar='START..END',
                    help='link every function of this original interval in address order '
                         '(canonical sources are regression checks); unknown gaps stay unclaimed and gap-crossing '
                         'references are classified (GAP_DEPENDENT_ENCODING blocks the unit)')
    ap.add_argument('--prepare-only',action='store_true',help='print the planned unit, spacing, gap crossings and trial cache keys; never compile')
    ap.add_argument('--with-m-lib',action='store_true',help='link pinned Aztec 3.6a m.lib after c.lib (aztec36 only)')
    ap.add_argument('--object-group',action='append',default=[],metavar='ID,ID,...',
                    help='with --separate-objects, compile these address-consecutive unit members (no original byte '
                         'between them) as ONE ordinary object; all new, or canonical only inside their whole proven '
                         'object group. A translation-unit hypothesis, not provenance; repeat for several groups')
    ap.add_argument('--per-member-profiles',action='store_true',
                    help='with --separate-objects, compile each canonical member with the profile of its own proof and '
                         'each new member with --profile (or --member-profile); only link-compatible profiles mix')
    ap.add_argument('--member-profile',action='append',default=[],metavar='ID=PROFILE',
                    help='recorded profile hypothesis for a new --member (implies --per-member-profiles); repeat')
    a=ap.parse_args()
    require(a.output_dir is None or a.isolated,'--output-dir requires --isolated')
    member_profiles={}
    for item in a.member_profile:
        member_id,sep,profile=item.partition('=')
        require(sep and member_id and profile in PROFILES and member_id not in member_profiles,
                '--member-profile expects a unique ID=PROFILE with a known profile')
        member_profiles[member_id]=profile
    require(not (a.replace_canonical and a.member),'--replace-canonical replaces only the single target source')
    member_sources={}
    for item in a.member:
        member_id,sep,member_path=item.partition('=')
        require(sep and member_id and member_path and member_id not in member_sources,'--member expects a unique ID=SOURCE')
        member_sources[member_id]=Path(member_path)
    require(not a.dead_code_extent or a.isolated,'--dead-code-extent requires --isolated; no promotion')
    import dead_code_extents
    from evidence_snapshot import isolated_verification
    with isolated_verification(verification_root(),a.isolated),          dead_code_extents.isolated_view((a.id if a.dead_code_extent=='ENTRY' else a.dead_code_extent) if a.dead_code_extent else None):
        reports=check(a.id,a.source,a.profile or ['aztec36','aztec50-short'],not a.no_promote,a.owned_code_data,a.separate_objects,a.allow_original_gaps,a.join_direct_callees,a.isolated,a.output_dir,member_sources,
                      a.natural_interval,a.prepare_only,parse_object_groups(a.object_group),a.per_member_profiles,member_profiles,
                      a.replace_canonical,a.with_m_lib)
    for r in reports:print(json.dumps(r))
    if a.prepare_only:return 0
    return 0 if any(accepted_unit(r) for r in reports) else 1

if __name__=='__main__':
    try:sys.exit(main())
    except (FormatError,OSError,ValueError) as e:print(json.dumps(dict(verdict='BLOCKED',reason=str(e))));sys.exit(2)
