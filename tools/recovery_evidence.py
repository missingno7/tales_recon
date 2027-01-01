"""Validate curated source-proof inputs independently of generated topology metrics."""
from names import read_source
import json,re
from acceptance import accepted_unit,exact_comparison
from common import require,sha256,json_bytes
from repo_paths import canonical_path
from consumer_rebinding import covers,check_equal_sources


EXTERN_FUNCTION=r'(?:(?:unsigned|signed)\s+)?(?:int|long|short|char|void)\s+(\w+)\s*\(\s*\)'
PADDING_INPUT='evidence/contributions/padding.json'


def terminal_padding_recipe(root,blob,model,analysis,promotions,ledger,entry):
    """Re-derive the bounded ov04 full-node source recipe, without game reads."""
    import re
    from check_unit import proven_object_partition
    from compiler_oracle import object_specs,identity,cached,overlay_proxies
    from mixed_profile_oracle import mixed_identity
    from profile_compat import proof_profile,link_class
    from owned_code_data import expected_string_tail
    root=root.resolve();context=dict(root=root,blob=blob,model=model,analysis=analysis,ledger=ledger)
    require(analysis['game_sha256']==sha256(blob),'padding analysis belongs to another game')
    h=next((h for h in model['hunks'] if h['number']==4),None)
    require(h and h['node']=='ov04' and h['type']=='CODE','padding requires original ov04 CODE')
    members=sorted((f for f in analysis['functions'] if f['hunk']==4),key=lambda f:f['start'])
    ids=[f['id'] for f in members];accepted={p['id']:p for p in promotions}
    require(entry in ids and all(fid in ledger['functions'] and fid in accepted for fid in ids),
            'padding requires every discovered member to be canonical')
    names={fid:'recovered' if fid==entry else 'F_h04_%04X'%f['start'] for fid,f in zip(ids,members)}
    parts={};proofs={};dependencies=[];units={};profiles={};cursor=0
    for f in members:
        fid=f['id'];item=ledger['functions'][fid]
        require(f['extent_status']=='CLOSED_CFG' and accepted[fid]['hunk']==4 and
                all(accepted[fid][k]==f[k] for k in ('start','end','size','sha256')),'padding member extent differs')
        source=read_source(root, item['source'], names_root=None);rawproof=canonical_path(root,item['proof']).read_bytes()
        require(sha256(source)==item['source_sha256'] and sha256(rawproof)==item['proof_sha256'],
                'padding canonical source/proof changed: '+fid)
        proof=json.loads(rawproof);proofs[fid]=proof
        require(proof['source_sha256']==item['source_sha256'] and proof['comparison']['verdict']=='EQUAL',
                'padding member source proof differs')
        parts[fid]=source.decode('ascii') if fid==entry else re.sub(r'\brecovered\b',names[fid],source.decode('ascii'))
        profiles[fid]=proof_profile(proof,fid)
        dependencies.append(dict(id=fid,source=item['source'],source_sha256=item['source_sha256'],
                                 proof=item['proof'],proof_sha256=item['proof_sha256']))
        tail=b''
        if item['state']=='FUNCTION_WITH_DATA_MATCH':
            tail,owned=expected_string_tail(f,context=context)
            require(all(proof['data_ownership'].get(k)==v for k,v in owned.items()),'padding literal ownership differs')
        require(f['start']==cursor,'padding requires full coverage without compaction')
        cursor=f['end']+len(tail)
        unit_name=proof['comparison'].get('complete_unit_receipt')
        if unit_name and unit_name not in units:
            rawunit=canonical_path(root,unit_name).read_bytes()
            require(sha256(rawunit)==proof['comparison']['complete_unit_receipt_sha256'],'padding group receipt changed')
            unit=json.loads(rawunit)
            require(unit['verdict']=='EQUAL','padding group receipt is not exact')
            raw_unit_source=canonical_path(root,unit_name).with_name('unit.c').read_bytes()
            require(sha256(raw_unit_source)==unit['combined_source_sha256'],'padding group raw source changed')
            unit_export_evidence(unit,raw_unit_source.decode('ascii'),unit['compiler'],blob,model,analysis['functions'])
            specimen=cached(unit['cache_key'])
            require(specimen and specimen['identity']==unit['compiler'],'padding group compiler identity differs')
            units[unit_name]=(unit,sha256(rawunit))
    require(0<h['initialized_size']-cursor<=3 and h['initialized_size']==(cursor+3)//4*4,
            'padding is not terminal HUNK rounding')
    groups=[]
    for unit,digest in units.values():
        partition=proven_object_partition(unit)
        require(partition is not None,'padding proved object partition unavailable')
        proved={**unit.get('dependency_sources',{}),**unit.get('member_sources',{}),unit['id']:unit['source_sha256']}
        for group in partition:
            if len(group)<2 or entry in group or any(fid not in ids for fid in group):continue
            at=ids.index(group[0])
            require(ids[at:at+len(group)]==group and all(covers(ledger['functions'][fid],proved.get(fid)) for fid in group),
                    'padding proved group source/order differs')
            if group not in groups:groups.append(group)
    merged=[]
    for group in sorted(groups,key=lambda g:ids.index(g[0])):
        if merged and ids.index(group[0])<=ids.index(merged[-1][-1]):merged[-1]+=[x for x in group if x not in merged[-1]]
        else:merged.append(list(group))
    objects=[];partition=[];i=0
    while i<len(ids):
        group=next((g for g in merged if g[0]==ids[i]),[ids[i]])
        texts=[parts[fid] for fid in group];own=[names[fid] for fid in group]
        objects.append(dict(source=texts[0] if len(group)==1 else proven_object_source(texts,own)))
        partition.append(group);i+=len(group)
    combined='\n'.join(parts[fid] for fid in ids)+'\n';local=[names[fid] for fid in ids if fid!=entry]
    require(not overlay_proxies(combined,2),'padding recipe requires one actual overlay node')
    source,externs=stand_in_source(combined,local)
    trial=dict(source=source,profile=profiles[entry],target_node=2,objects=objects,local_functions=local)
    roots=same_overlay_exports(members,names,entry,blob,model)
    if roots is not None:trial['same_overlay_exports']=roots
    object_profiles=[]
    for group in partition:
        found={profiles[fid] for fid in group};require(len(found)==1,'padding object mixes canonical profiles')
        object_profiles.append(next(iter(found)))
    link_class([trial['profile'],*object_profiles])
    if any(p!=trial['profile'] for p in object_profiles):
        trial.update(object_profiles=object_profiles,member_profiles=profiles)
        key,compiler,_,_=mixed_identity(trial)
    else:key,compiler,_=identity(source,trial['profile'],2,object_specs(trial),local,same_overlay_exports=roots)
    context['trial']=trial
    recipe=dict(entry=entry,hunk=4,node='ov04',interval=[0,h['initialized_size']],start=cursor,end=h['initialized_size'],
        member_dependencies=dependencies,unit_dependencies=[dict(path=p,sha256=d) for p,(_,d) in units.items()],
        proven_groups=merged,object_partition=partition,combined_source_sha256=sha256(combined.encode('ascii')),
        merged_external_declarations=externs,cache_key=key,compiler=compiler)
    return recipe,members,names,combined,context


def load_terminal_padding(root,blob,model,analysis,promotions,ledger,*,document=None):
    """Only independently produced terminal serialization bytes become padding.

    Absence preserves legacy accounting. Supplied contexts prevent recursive
    game/census reads; no cached verdict or recorded hash replaces derivation.
    """
    from pathlib import Path
    from compiler_oracle import cached
    from check_unit import compare_unit
    from hunk import parse,manx_overlay
    root=Path(root).resolve()
    if document is None:
        path=canonical_path(root,PADDING_INPUT)
        if not path.exists():return []
        document=json.loads(path.read_bytes())
    require(document.get('schema_version')==1 and document.get('game_sha256')==sha256(blob),
            'padding input belongs to another game/schema')
    require(isinstance(document.get('claims'),list) and len(document['claims'])<=1,'padding requires at most one ov04 claim')
    out=[]
    for claim in document['claims']:
        recipe,members,names,combined,context=terminal_padding_recipe(root,blob,model,analysis,promotions,ledger,claim.get('entry'))
        require(claim.get('recipe')==recipe,'padding recipe does not re-derive')
        unit_source=claim.get('unit_source') or {}
        rawsource=canonical_path(root,unit_source.get('path','')).read_bytes()
        require(rawsource==combined.encode('ascii') and sha256(rawsource)==unit_source.get('sha256'),
                'padding retained raw unit source does not re-derive')
        compiled=cached(recipe['cache_key'])
        require(compiled and compiled['status']=='COMPILED' and compiled['identity']==recipe['compiler'],
                'padding compiler artifacts/identity unavailable or changed')
        c=compiled['contribution'];directory=Path(compiled['directory']);prefix=compiled['prefix'];hashes=[];code_sum=0
        for label in c.get('object_labels',recipe['compiler']['object_labels']):
            name=prefix if label=='candidate' else prefix+'_'+label
            obj=(directory/(name+'.o')).read_bytes()
            require(obj[:2] in (b'AJ',b'CJ') and int.from_bytes(obj[14:22],'big')==0,'padding object has DATA/BSS')
            code_sum+=int.from_bytes(obj[10:14],'big');hashes.append(sha256(obj))
        require(hashes==claim.get('object_sha256s'),'padding object hashes differ')
        executable=(directory/(prefix+'.exe')).read_bytes();produced=parse(executable)
        require(sha256(executable)==claim.get('executable_sha256'),'padding executable hash differs')
        h=next(h for h in produced['hunks'] if h['number']==c['hunk'])
        require(h['type']=='CODE' and h['node']!='resident' and len(produced['nodes'])==2 and
                len(produced['nodes'][1]['hunks'])==1 and code_sum==c['code_size']==recipe['start'] and
                h['allocated_size']==h['initialized_size']==recipe['end']==(code_sum+3)//4*4 and
                h['zero_fill_size']==0,'padding produced hunk/bounds differ')
        verdict=compare_unit(members,names,compiled,analysis['a4']['bias'],owned_code_data=True,
                             source_text=combined,context=context)
        require(verdict['verdict']=='EQUAL' and verdict['unclaimed_bytes']==0,'padding complete member verification failed')
        original_h=next(h for h in model['hunks'] if h['number']==4)
        start,end=recipe['start'],recipe['end'];payload=executable[h['content_offset']+start:h['content_offset']+end]
        require(payload==bytes(end-start) and sha256(payload)==claim.get('padding_sha256') and
                payload==blob[original_h['content_offset']+start:original_h['content_offset']+end],
                'padding emitted/original bytes differ')
        for m,number in ((produced,c['hunk']),(model,4)):
            require(not any(r['source_hunk']==number and r['source_offset']<end and r['source_offset']+r['width']>start
                            for r in m['relocations']),'padding intersects relocation')
            require(not any(r['target_hunk']==number and start<=r['addend_raw']<end for r in m['relocations']),
                    'padding has an incoming relocation reference')
        require(not any(start<=r['offset']<end and r['hunk']==4 for f in analysis['functions']
                        for r in f.get('referenced_data',[])+f.get('direct_callees',[])),'padding has an incoming analyzed reference')
        tree=manx_overlay(produced,executable);original_tree=manx_overlay(model,blob)
        actual=[s['target_offset'] for slot in tree['slots'] for s in slot['symbols'] if s['target_hunk']==c['hunk']]
        expected=[s['target_offset'] for slot in original_tree['slots'] for s in slot['symbols'] if s['target_hunk']==4]
        require(actual==expected,'padding complete-node export identities/order differ')
        require(all(s['encoded_node_id']==2 for slot in tree['slots'] for s in slot['symbols']
                    if s['target_hunk']==c['hunk']),'padding produced overlay node differs')
        out.append(dict(id='ov04_terminal_hunk_padding',hunk=4,start=start,end=end,category='CLASSIFIED_PADDING',
                        bytes=payload,relocations=[]))
    return out


def same_overlay_exports(members,names,target_id,blob,model):
    """Derive resident roots from immutable exports and real unit definitions.

    Only symbol identities cross this boundary; no original CODE enters a
    compiler input. The entry already has the ordinary candidate reference.
    """
    from hunk import manx_overlay
    tree=manx_overlay(model,blob)
    inventory=sorted((dict(hunk=s['target_hunk'],start=s['target_offset'],node=s['encoded_node_id'])
                      for slot in tree['slots'] for s in slot['symbols']),key=lambda s:(s['hunk'],s['start']))
    target=next(m for m in members if m['id']==target_id)
    exported={(s['hunk'],s['start']) for s in inventory}
    roots=[dict(id=m['id'],hunk=m['hunk'],start=m['start'],name=names[m['id']])
           for m in sorted(members,key=lambda m:(m['hunk'],m['start']))
           if m['id']!=target_id and m['hunk']==target['hunk'] and (m['hunk'],m['start']) in exported]
    if not roots:return None
    return dict(executable_sha256=sha256(blob),inventory_sha256=sha256(json_bytes(inventory)),members=roots)


def unit_export_evidence(unit,unit_text,compiler,blob,model,functions=()):
    """New root recipes must re-derive; absent recipes retain legacy semantics."""
    field='same_overlay_exports'
    expected=None
    if field in compiler or field in unit:
        members=unit['ordered_members'];fid=unit['id']
        names={m['id']:'recovered' if m['id']==fid else 'F_h%02d_%04X'%(m['hunk'],m['start']) for m in members}
        expected=same_overlay_exports(members,names,fid,blob,model)
        require(expected is not None and compiler.get(field)==unit.get(field)==expected,
                'same-overlay export roots do not re-derive from immutable inventory and unit members')
    from compiler_oracle import harness
    source_hash=compiled_unit_source_sha256(unit,unit_text,compiler)
    require(source_hash==compiler['source_sha256'],'export harness source does not re-derive')
    merged=unit.get('merged_external_declarations')
    skip=set(compiler.get('local_functions') or ())|{p['name'] for p in compiler.get('overlay_proxies') or ()}
    if unit.get('reconstructed_asm_dependencies'):skip.update(unit['reconstructed_asm_dependencies']['aliases'])
    source=stand_in_source(unit_text,skip)[0] if merged is not None else unit_text
    if unit.get('harness_struct_views'):source=struct_view_source(source)
    if unit.get('mixed_object_dependencies'):
        import mixed_object_dependencies as mixed
        require(unit['mixed_object_dependencies']==compiler.get('mixed_object_dependencies')==mixed.derive([f for f in functions if f['id'] in {m['id'] for m in unit['ordered_members']}]),'mixed dependency receipt does not rederive')
        source=re.sub(r'\brecovered\b',mixed.ENTRY,source)+'\n'+mixed.header()
    if unit.get('reconstructed_asm_dependencies'):
        import reconstructed_asm_dependencies as assembled
        from compiler_oracle import cached
        from recovery_state import recovery,evidence
        from analysis_support import ROOT
        by={f['id']:f for f in functions};members=[by[m['id']] for m in unit['ordered_members']]
        recipe=assembled.derive(members,ROOT,recovery())
        require(recipe==unit[assembled.FIELD]==compiler.get(assembled.FIELD),'ASM dependency receipt no longer rederives')
        source=assembled.harness_source(source,recipe)
        artifact=cached(unit['cache_key'])
        require(artifact is not None and artifact['status']=='COMPILED' and artifact['identity']==compiler,'ASM dependency linked producer unavailable')
        assembled.validate_linked(artifact,ROOT,dict(blob=blob,model=model,ledger=recovery(),analysis=evidence()))
    import runtime_member_routes
    runtime_member_routes.replay(unit,source,functions,game_sha256=sha256(blob))
    import resident_interfaces
    interfaces=None
    by_id={f['id']:f for f in functions}
    if resident_interfaces.FIELD in compiler or resident_interfaces.FIELD in unit:
        # Decode each member from its full evidence record (jump-table spans
        # included), as the verifier did; the receipt keeps only identities.
        members=[by_id.get(m['id'],m) for m in unit['ordered_members']]
        require(all(by_id.get(m['id'],m)['sha256']==m['sha256'] for m in unit['ordered_members']),
                'resident DATA interface member evidence changed')
        interfaces=resident_interfaces.evidence(members,source,compiler,blob,model,
                                               resident_interfaces.original_a4_bias(blob,model),unit)
    # Runtime helper export control re-derives from the members' original A4
    # helper calls (helper_exports); no helper call, no control.
    import helper_exports
    helper_exports.register(source,helper_exports.original_helpers(
        [by_id[m['id']] for m in unit['ordered_members'] if m['id'] in by_id]))
    # Resolve the harness builder after registration: the first registration
    # installs the helper-export wrapper on compiler_oracle.
    import compiler_oracle
    text=compiler_oracle.harness(source,compiler.get('candidate_overlay_node',1),compiler.get('local_functions',()),
                 compiler.get('entry_function','recovered'),expected,interfaces)
    require(sha256(text.encode('ascii'))==compiler.get('harness_sha256'),'export harness hash does not re-derive')


def stand_in_source(combined,skip=()):
    """Harness input that declares every external stand-in once.

    Separate objects may declare one external differently (``void`` in one,
    ``int`` in another).  Later differing ``extern`` function declarations of
    a name are removed (names in ``skip``, i.e. unit members and overlay
    proxies, are never touched); identical repeats stay.  Returns the text
    and ``{name: {defined, merged}}``; without a conflict the text is
    ``combined`` itself.  Shared by the verifier and this evidence check, so
    a retained ``unit.c`` re-derives exactly what was compiled.
    """
    import re
    skip=set(skip);first={};drop=[];merged={}
    for m in re.finditer(r'\bextern\s+([^;{}]+);',combined):
        decl=m[1].strip();match=re.fullmatch(EXTERN_FUNCTION,decl)
        if match is None or match[1] in skip:continue
        name=match[1]
        if name not in first:first[name]=decl
        elif decl!=first[name]:
            drop.append(m.span());merged.setdefault(name,[first[name]]).append(decl)
    if not drop:return combined,{}
    pieces=[];cursor=0
    for a,b in drop:pieces.append(combined[cursor:a]);cursor=b
    pieces.append(combined[cursor:])
    return ''.join(pieces),{name:dict(defined=decls[0],merged=decls[1:]) for name,decls in sorted(merged.items())}


STRUCT_DEFINITION=r'\bstruct\s+(\w+)\s*\{([^{}]*)\}\s*;'


def struct_view_source(text):
    """Harness input whose global storage keeps its own object's struct view.

    Separate objects may each define a different body under one struct tag
    (tags are mechanical, never provenance).  The oracle harness keeps the
    first body of a tag and the first ``extern`` of each global, so a global
    first declared through a later, different body would get storage sized
    by another object's view; an access past that size then binds to the
    next linked symbol.  Only in that case, each later distinct body is
    renamed ``TAG__vN`` in this harness input, together with the references
    that follow it (each object defines its tags before using them).
    Member objects still compile their own unchanged text.  Without such a
    global the text is returned unchanged, so retained units re-derive
    exactly.
    """
    import re
    first={};variants={};current={};pieces=[];cursor=0;changed=False
    token=re.compile(STRUCT_DEFINITION+r'|\bstruct\s+(\w+)\b')
    for m in token.finditer(text):
        if m[1] is not None:
            tag,body=m[1],re.sub(r'\s+',' ',m[2]).strip()
            if tag not in first:first[tag]=body
            if body==first[tag]:current[tag]=tag
            else:
                names=variants.setdefault(tag,{})
                current[tag]=names.setdefault(body,'%s__v%d'%(tag,len(names)+2))
            new=m[0].replace(tag,current[tag],1)
        else:
            tag=m[3];new='struct '+current.get(tag,tag)
        pieces.append(text[cursor:m.start()]+new);cursor=m.end()
    pieces.append(text[cursor:])
    renamed=''.join(pieces)
    if not variants:return text
    # Only a global whose harness storage (its first extern) names a renamed
    # view that is larger than the first body changes the harness; otherwise
    # the original input (and every retained identity) is kept.
    bodies={m[1]:m[2] for m in re.finditer(STRUCT_DEFINITION,renamed)}
    seen=set()
    for m in re.finditer(r'\bextern\s+([^;{}]+);',renamed):
        decl=m[1].strip()
        if '(' in decl:continue
        name=re.search(r'(\w+)(?:\s*\[\s*[1-9]\d*\s*\])*\s*$',decl)
        if name is None or name[1] in seen:continue
        seen.add(name[1])
        view=re.match(r'struct\s+(\w+)\s*(\**)',decl)
        if not view or view[2] or '__v' not in view[1]:continue
        base=view[1].split('__v')[0]
        own,old=aztec_struct_size(view[1],bodies),aztec_struct_size(base,bodies)
        if own is not None and old is not None and own>old:changed=True;break
    return renamed if changed else text


def aztec_struct_size(tag,bodies,depth=0):
    """Aztec 3.6a size of a simple struct body (16-bit int, word-aligned
    members wider than a byte, even total size), or None when unparsed."""
    import re
    body=bodies.get(tag)
    if body is None or depth>8:return None
    scalar=dict(char=1,short=2,int=2,long=4,float=4,double=8)
    offset=0
    for field in [f.strip() for f in body.split(';') if f.strip()]:
        m=re.fullmatch(r'(?:(?:unsigned|signed)\s+)?(char|short|int|long|float|double|struct\s+\w+)\s+(.+)',field)
        if m is None:return None
        for declarator in m[2].split(','):
            d=re.fullmatch(r'\s*(\**)\s*\w+((?:\s*\[\s*[1-9]\d*\s*\])*)\s*',declarator)
            if d is None:return None
            if d[1]:size=4
            elif m[1].startswith('struct'):
                size=aztec_struct_size(m[1].split()[1],bodies,depth+1)
                if size is None:return None
            else:size=scalar[m[1]]
            count=1
            for n in re.findall(r'\d+',d[2]):count*=int(n)
            if size>1 or m[1].startswith('struct'):offset+=offset&1
            offset+=size*count
    return offset+(offset&1)


def joined_source(texts):
    """Join address-ordered source fragments into one physical source object.

    A historical C source unit may use one complete record declaration while
    separately recovered routines currently retain narrower views of it.  The
    first fragment supplies the declaration; later duplicate tags and extern
    globals are removed before Manx sees the one physical source object.
    """
    import re
    tags=set();globals=set();result=[]
    for text in texts:
        for tag in list(tags):
            text=re.sub(r'\bstruct\s+'+re.escape(tag)+r'\s*\{[^{}]*\}\s*;\s*','',text)
        for name in list(globals):
            text=re.sub(r'\bextern\s+struct\s+\w+\s+'+re.escape(name)+r'\s*\[\s*[1-9]\d*\s*\]\s*;\s*','',text)
        tags.update(re.findall(r'\bstruct\s+(\w+)\s*\{[^{}]*\}\s*;',text))
        globals.update(re.findall(r'\bextern\s+struct\s+\w+\s+(\w+)\s*\[\s*[1-9]\d*\s*\]\s*;',text))
        result.append(text)
    return '\n'.join(result)


def proven_object_source(texts,own_names):
    """One object of joined canonical members (``--join-direct-callees`` and
    proven natural groups): declarations of its own definitions are removed,
    since they would force external linkage in Manx."""
    import re
    text=joined_source(texts)
    for name in own_names:
        text=re.sub(r'\bextern\s+(?:int|long|short|char|void)\s+'+re.escape(name)+r'\s*\(\s*\)\s*;','',text)
    return text


def group_object_source(texts,own_names):
    """One ``--object-group`` translation-unit hypothesis.

    The address-ordered member sources are concatenated (``joined_source``);
    every ``extern`` function declaration of a member defined in this object
    is removed, and differing views of one external are kept once, as for the
    harness stand-ins (``stand_in_source``).  Returns ``(text, merged)``.
    """
    import re
    text=joined_source(texts)
    for name in own_names:
        text=re.sub(r'\bextern\s+'+EXTERN_FUNCTION.replace(r'(\w+)',re.escape(name))+r'\s*;','',text)
    return stand_in_source(text,own_names)


_FUNCTION_EVIDENCE={}
_OVERLAY_EXPORTS=set()


def overlay_exports():
    """(hunk, offset) of every overlay-table entry in the original executable."""
    if not _OVERLAY_EXPORTS:
        import json
        from analysis_support import ROOT
        tree=json.loads((ROOT/'evidence/executable/overlay-tree.json').read_text())
        _OVERLAY_EXPORTS.update((s['target_hunk'],s['target_offset']) for slot in tree['slots'] for s in slot.get('symbols',[]))
    return _OVERLAY_EXPORTS


def same_object_call(caller,callee,exports=None):
    """Original call evidence that caller and callee were one Manx object.

    A PC-relative BSR is emitted only within one object, and a separately
    compiled caller reaches an overlay-exported function through its A4
    trampoline (ov04 export-routing rule), so a PC-relative JSR to an
    exported callee is same-object evidence too.
    """
    exports=overlay_exports() if exports is None else exports
    sites={c['site'] for c in caller.get('direct_callees',[]) if c['id']==callee['id'] and c.get('basis')=='PC_RELATIVE'}
    exported=(callee.get('hunk'),callee.get('start')) in exports
    return any(i['offset'] in sites and (i['mnemonic'].startswith('bsr') or (exported and i['mnemonic'].startswith('jsr')))
               for i in caller.get('instructions',[]))


def evidenced_span_member(x,group,by,exports=None):
    """True when x lies inside the address span of an evidenced same-object pair of group.

    Manx objects are contiguous, so every function between two members of
    one object belongs to it as well.
    """
    order=list(group);at=order.index(x)
    for i,a in enumerate(order):
        for j,b in enumerate(order):
            if i<j and i<=at<=j and a in by and b in by and                     (same_object_call(by[a],by[b],exports) or same_object_call(by[b],by[a],exports)):
                return True
    return False


def evidenced_short_call(caller_id,callee_id):
    """Function-evidence form of same_object_call, re-derived from the census itself."""
    load_function_evidence()
    caller=_FUNCTION_EVIDENCE.get(caller_id);callee=_FUNCTION_EVIDENCE.get(callee_id)
    return caller is not None and callee is not None and same_object_call(caller,callee)


def load_function_evidence():
    if not _FUNCTION_EVIDENCE:
        import json
        from analysis_support import ROOT
        ledger=json.loads((ROOT/'evidence/functions/ledger.json').read_text())
        _FUNCTION_EVIDENCE.update({f['id']:f for f in ledger['functions']})
    return _FUNCTION_EVIDENCE


def object_partition_sources(unit,unit_text,parts_dir):
    """Re-derive every object source hash of an ``object_groups`` unit receipt.

    ``parts_dir`` holds each member's part as linked in that unit; together
    they must re-derive ``unit.c`` exactly, so every object source below is
    bound to the retained, hash-checked unit source.  Object groups must be
    whole partition objects of address-consecutive members with no original
    byte between them; a canonical member may join only a group that contains
    its whole proven object group.
    """
    ordered=unit['ordered_members'];ids=[m['id'] for m in ordered];by={m['id']:m for m in ordered}
    partition=unit.get('object_partition');groups=unit.get('object_groups')
    require(isinstance(partition,list) and all(isinstance(o,list) and o for o in partition) and
            [x for o in partition for x in o]==ids,'object partition is not the ordered unit')
    require(isinstance(groups,list) and groups and all(len(g)>1 and g in partition for g in groups),
            'object groups are not objects of the partition')
    parts={x:(parts_dir/(x+'.c')).read_bytes().decode('ascii') for x in ids}
    require('\n'.join(parts[x] for x in ids)+'\n'==unit_text,'unit member parts do not re-derive unit.c')
    tails={t['id']:t['end']-t['start'] for t in unit.get('owned_code_tails') or []}
    new=set(unit.get('member_sources') or ())|{unit['id']}
    proven=[list(g) for g in unit.get('proven_object_groups') or []]
    for g in groups:
        for a,b in zip(g,g[1:]):
            require(by[a]['end']+tails.get(a,0)==by[b]['start'],'object group spans original bytes it does not own: '+a+'/'+b)
        for x in g:
            require(x in new or any(x in p and set(p)<=set(g) for p in proven) or
                    (not any(x in p for p in proven) and evidenced_span_member(x,g,load_function_evidence())),
                    'canonical member joins an object group without agreeing proven grouping: '+x)
    names={m['id']:'recovered' if m['id']==unit['id'] else 'F_h%02d_%04X'%(m['hunk'],m['start']) for m in ordered}
    hashes=[]
    for o in partition:
        texts=[parts[x] for x in o];own=[names[x] for x in o]
        text=texts[0] if len(o)==1 else group_object_source(texts,own)[0] if o in groups else proven_object_source(texts,own)
        if unit.get('runtime_library_routes'):
            from runtime_member_routes import object_source
            text=object_source(text,unit['runtime_library_routes'])
        if unit.get('reconstructed_asm_dependencies'):
            from reconstructed_asm_dependencies import source
            text=source(text,unit['reconstructed_asm_dependencies'])
        hashes.append(sha256(text.encode('ascii')))
    return hashes


def compiled_unit_source_sha256(unit,unit_text,compiler):
    """Hash of the source the oracle compiled for a retained complete unit.

    Ordinarily that is ``unit.c`` itself.  A separate-object unit whose
    receipt lists ``merged_external_declarations`` compiled the stand-in
    harness input re-derived here from ``unit.c``, the identity's local
    functions and overlay proxies; the receipt's merge list must match.
    """
    merged=unit.get('merged_external_declarations');views=unit.get('harness_struct_views')
    require(views in (None,True),'harness struct views flag is malformed')
    if merged is None:
        derived=unit_text
    else:
        skip=set(compiler.get('local_functions') or ())|{p['name'] for p in compiler.get('overlay_proxies') or ()}
        if unit.get('reconstructed_asm_dependencies'):skip.update(unit['reconstructed_asm_dependencies']['aliases'])
        derived,actual=stand_in_source(unit_text,skip)
        require(merged and actual==merged,'merged external declarations do not re-derive from unit.c')
    if views:
        viewed=struct_view_source(derived)
        require(viewed!=derived,'harness struct views do not re-derive from unit.c')
        derived=viewed
    if unit.get('mixed_object_dependencies'):
        import mixed_object_dependencies as mixed
        require(unit['mixed_object_dependencies']==compiler.get('mixed_object_dependencies')==[mixed.recipe()],'mixed dependency source recipe changed')
        derived=re.sub(r'\brecovered\b',mixed.ENTRY,derived)+'\n'+mixed.header()
    if unit.get('reconstructed_asm_dependencies'):
        import reconstructed_asm_dependencies as assembled
        require(unit[assembled.FIELD]==compiler.get(assembled.FIELD),'ASM dependency source identity differs')
        derived=assembled.harness_source(derived,unit[assembled.FIELD])
    return sha256(derived.encode('ascii'))


def member_profile_evidence(root,ledger,unit,compiler):
    """Re-derive and validate the per-member profiles of a complete unit receipt.

    Every unit member has one recorded profile.  A canonical dependency's
    profile must re-derive from its own hash-checked proof; a new member's is
    the link (requested) profile or a recorded ``member_profile_hypotheses``
    entry.  All profiles share one established ``profile_compat`` link class,
    every source object has one profile, and a per-object compile identity
    (``mixed_profile_oracle``) names exactly these object profiles and flags.
    Returns ``{member id: profile}``.
    """
    from profile_compat import link_class,proof_profile,PROFILE_FLAGS
    ids=[m['id'] for m in unit['ordered_members']];recorded=unit.get('member_profiles')
    require(unit.get('per_member_profiles') is True and isinstance(recorded,dict) and sorted(recorded)==sorted(ids),
            'per-member profiles do not name every unit member')
    link=compiler.get('profile')
    require(unit.get('link_profile')==link==unit.get('profile'),'per-member link profile differs from the compile identity')
    klass=link_class([link,*recorded.values()])
    require(unit.get('link_compatibility')==klass,'per-member link-compatibility class does not re-derive')
    partition=unit.get('object_profile_partition');object_profiles=unit.get('object_profiles')
    require(isinstance(partition,list) and all(isinstance(o,list) and o for o in partition) and
            [x for o in partition for x in o]==ids and isinstance(object_profiles,list) and len(object_profiles)==len(partition),
            'per-member object partition is not the ordered unit')
    for ids_in_object,profile in zip(partition,object_profiles):
        require(all(recorded[x]==profile for x in ids_in_object),'a source object mixes member profiles: '+','.join(ids_in_object))
    compiled=compiler.get('object_profiles')
    if compiled is None:
        require(unit.get('mixed_object_profiles') is False and all(p==link for p in object_profiles) and
                'member_profiles' not in compiler,'per-member profiles differ from a single-profile compile identity')
    else:
        labels=compiler.get('object_labels') or []
        require(unit.get('mixed_object_profiles') is True and compiler.get('member_profiles')==recorded and
                compiler.get('link_compatibility')==klass,'compiled member profiles differ from the unit receipt')
        require(isinstance(compiled,list) and [c.get('label') for c in compiled]==labels and
                [c.get('profile') for c in compiled]==object_profiles,'compiled object profiles do not re-derive from the partition')
        require(all(c.get('flags')==PROFILE_FLAGS.get(c.get('profile')) for c in compiled),
                'compiled object flags disagree with their profiles')
    new=set(unit.get('member_sources') or ())|{unit['id']}
    hypotheses=unit.get('member_profile_hypotheses') or {}
    require(isinstance(hypotheses,dict) and set(hypotheses)<=new-{unit['id']},'member profile hypotheses name no new member')
    for x in ids:
        if x in new:
            require(recorded[x]==hypotheses.get(x,link),'new member profile is neither requested nor a recorded hypothesis: '+x)
            continue
        item=ledger['functions'].get(x) or {}
        path=canonical_path(root,item['proof']) if item.get('proof') else None
        require(path is not None and path.is_relative_to(root.resolve()) and path.is_file() and
                sha256(path.read_bytes())==item.get('proof_sha256'),'canonical member proof missing or changed: '+x)
        require(proof_profile(json.loads(path.read_text()),x)==recorded[x],'canonical member profile differs from its own proof: '+x)
    return dict(recorded)


def owned_tail_boundary(h,fid,end,owned_end,analysis,blob):
    """Prove a literal tail ends at the next entry or final HUNK alignment."""
    starts=sorted(x['start'] for x in analysis['functions']
                  if x['hunk']==h['number'] and x['start']>=end and x['id']!=fid)
    if starts:
        return owned_end==starts[0]
    padding=h['initialized_size']-owned_end
    if not (0<=padding<=3 and (owned_end+padding)%4==0):
        return False
    return blob[h['content_offset']+owned_end:h['content_offset']+h['initialized_size']]==b'\0'*padding


def load_promotions(root,blob,model,analysis):
    from evidence_snapshot import memoized
    identity=sha256(json_bytes(dict(game_sha256=sha256(blob),analysis=analysis)))
    return memoized(root,'canonical-promotions',identity,
                    lambda:_load_promotions(root,blob,model,analysis),strict=True)


def _load_promotions(root,blob,model,analysis):
    path=root/'recovery/ledger.json'
    if not path.exists():return []
    ledger=json.loads(path.read_text());out=[];occupied=set()
    from validation_memo import validated,scope,digest
    identity=digest(dict(blob=sha256(blob),model=model,analysis=analysis))
    with scope(root):
        for fid,item in sorted(ledger['functions'].items()):
            proof=json.loads(canonical_path(root,item['proof']).read_bytes())
            unit_name=proof.get('comparison',{}).get('complete_unit_receipt')
            unit=json.loads(canonical_path(root,unit_name).read_bytes()) if unit_name else {}
            members={m['id'] for m in unit.get('ordered_members',())}
            ownership={name:{mid:ledger.get(name,{}).get(mid) for mid in sorted(members)}
                       for name in ('functions','behavioral_functions')}
            key=dict(context=identity,item=item,unit_ownership=ownership)
            if not unit_name and proof.get('compiler',{}).get('candidate_overlay_node')==0:
                import helper_exports
                f=next(f for f in analysis['functions'] if f['id']==fid)
                helper_exports.register(read_source(root, item['source'], names_root=None).decode('ascii'),helper_exports.original_helpers([f]))
            row,owned_end=validated(root,'functions',fid,key,'recovery_evidence',
                          lambda:_validate_promotion(root,blob,model,analysis,ledger,fid,item))
            locations={(row['hunk'],offset) for offset in range(row['start'],owned_end)}
            require(not locations & occupied,'overlapping promoted source contributions');occupied.update(locations)
            out.append(row)
    return out


def _validate_promotion(root,blob,model,analysis,ledger,fid,item):
    require(item['state'] in ('FUNCTION_CODE_MATCH','FUNCTION_WITH_DATA_MATCH'),'unsupported promotion level: '+fid)
    source=canonical_path(root,item['source']);proof_path=canonical_path(root,item['proof'])
    require(source.is_relative_to(root.resolve()) and proof_path.is_relative_to(root.resolve()),'proof paths escape workspace')
    proof=json.loads(proof_path.read_text());extent=proof['evidence_extent'];comparison=proof['comparison']
    require(sha256(proof_path.read_bytes())==item['proof_sha256'],'promotion receipt changed: '+fid)
    require(proof['id']==fid and proof['state']==item['state'] and extent==item['evidence_extent'],'promotion identity differs')
    require(sha256(read_source(root, source, names_root=None))==item['source_sha256']==proof['source_sha256'],'promoted source changed: '+fid)
    check_equal_sources(item,proof)
    h=next(h for h in model['hunks'] if h['number']==extent['hunk'])
    start,end=extent['start'],extent['end'];size=end-start
    require(h['type']=='CODE' and 0<=start<end<=h['initialized_size'] and size==extent['size'],'invalid promotion extent')
    raw=blob[h['content_offset']+start:h['content_offset']+end]
    require(exact_comparison(comparison) and comparison['relocation_equal'] and not comparison['relocation_issues'],'promotion comparison failed')
    f=next((f for f in analysis.get('functions',[]) if f['id']==fid),None)
    require(f and all(f[k]==extent[k] for k in ('hunk','start','end','size','sha256','extent_status')) and f['extent_status']=='CLOSED_CFG','promotion extent no longer supported')
    if item['state']=='FUNCTION_CODE_MATCH':
        require(sha256(raw)==extent['sha256']==comparison['expected_sha256']==comparison['normalized_sha256'],'promotion bytes disagree')
        require(comparison['expected_length']==comparison['actual_length']==size and proof['regression']['passed'],'incomplete promotion')
        require(comparison['data_contributions']['candidate_data']==comparison['data_contributions']['candidate_bss']==0,'unproven owned data')
        owned_end=end
    else:
        owned=proof['data_ownership'];code=comparison.get('code_comparison',{})
        require(isinstance(owned,dict) and owned==comparison.get('owned_code_data'),'owned CODE-data receipt differs')
        require(comparison.get('proof_level')=='FUNCTION_WITH_DATA_MATCH','wrong data promotion proof level')
        require(code.get('verdict')=='EQUAL' and code.get('expected_length')==code.get('actual_length')==size,
                'function portion of CODE-data promotion is incomplete')
        require(sha256(raw)==extent['sha256']==code.get('expected_sha256')==code.get('normalized_sha256'),
                'CODE-data function bytes disagree')
        owned_end=owned.get('end');strings=owned.get('strings');padding=owned.get('alignment_padding')
        require(isinstance(owned_end,int) and owned.get('start')==end and isinstance(strings,list) and padding in (0,1),
                'invalid owned CODE-data bounds')
        literals=b''.join(s['text'].encode('ascii')+b'\0' for s in strings)
        tail=literals+(b'\0' if padding else b'')
        require(owned_end==end+len(tail) and sha256(tail)==owned.get('expected_tail_sha256')==owned.get('actual_tail_sha256'),
                'owned CODE-data payload disagrees')
        actual_tail=blob[h['content_offset']+end:h['content_offset']+owned_end]
        require(actual_tail==tail and comparison['actual_length']==size+len(tail) and proof['regression']['passed'],
                'owned CODE-data contribution is incomplete')
        refs=sorted(r['offset'] for r in f['referenced_data'] if r['kind']=='PC_RELATIVE_DATA' and r['hunk']==f['hunk'])
        require(refs==[s['offset'] for s in strings] and owned_tail_boundary(h,fid,end,owned['end'],analysis,blob),
                'owned CODE-data lacks contiguous reference or next-entry proof')
    if proof['compiler']['source_sha256']!=proof['source_sha256']:
        unit_path=canonical_path(root,comparison.get('complete_unit_receipt',''))
        require(unit_path.is_relative_to(root.resolve()) and unit_path.is_file(),'combined source requires complete unit receipt')
        require(sha256(unit_path.read_bytes())==comparison['complete_unit_receipt_sha256'],'complete unit receipt changed')
        unit=json.loads(unit_path.read_text());unit_source=unit_path.parent/'unit.c'
        require(sha256(unit_source.read_bytes())==unit['combined_source_sha256'] and
                compiled_unit_source_sha256(unit,unit_source.read_bytes().decode('ascii'),proof['compiler'])==proof['compiler']['source_sha256'],
                'combined source hash differs')
        unit_export_evidence(unit,unit_source.read_bytes().decode('ascii'),proof['compiler'],blob,model,analysis['functions'])
        if unit.get('object_groups') is not None:
            # An --object-group unit compiled re-derivable object sources.
            derived=object_partition_sources(unit,unit_source.read_bytes().decode('ascii'),unit_path.parent/'parts')
            compiled_objects=proof['compiler'].get('partitioned_object_sources') or []
            require(derived==[o.get('source_sha256') for o in compiled_objects],
                    'object group sources do not re-derive from unit.c')
        if (unit.get('per_member_profiles') or proof['compiler'].get('object_profiles') is not None or
                proof['compiler'].get('member_profiles') is not None):
            # Separately compiled objects with per-member profiles.
            member_profile_evidence(root,ledger,unit,proof['compiler'])
        # A multi-member unit names every new member's authored source.
        # Its receipt proves them together, so each must be canonical
        # with exactly that source (all members or none).
        member_sources=unit.get('member_sources')
        if member_sources is None:
            source_ok=unit['source_sha256']==proof['source_sha256']
        else:
            require(isinstance(member_sources,dict) and member_sources.get(unit['id'])==unit['source_sha256'],
                    'unit member sources are malformed')
            require(all(covers(ledger['functions'].get(mid,{}),digest) for mid,digest in member_sources.items()),
                    'multi-member unit is not canonical for every new member')
            require(not set(member_sources)&set(unit['dependency_sources']) and
                    {m['id'] for m in unit['ordered_members']}==set(member_sources)|set(unit['dependency_sources']),
                    'unit members are not partitioned into new sources and canonical dependencies')
            source_ok=member_sources.get(fid)==proof['source_sha256']
        require(unit['object_sha256']==proof['object_hash'] and source_ok,'unit object/source identity differs')
        # A unit may carry canonical behavioral dependencies (tools/behavioral.py):
        # they are re-proved against their own recorded claim and never
        # confer exact credit; the promoted member must itself be exact.
        behavioral_map=ledger.get('behavioral_functions',{})
        behavioral_members=set(unit.get('behavioral_members',()))
        if behavioral_members:
            import behavioral
            require(not exact_comparison(unit) and accepted_unit(unit,[fid],require_inexact=True) and
                    behavioral_members<=set(behavioral_map) and
                    behavioral_members<=set(unit['dependency_sources']),'mixed unit receipt is not a recorded behavioral dependency')
            behavioral_claims={m:behavioral.validate(root,next(v for v in analysis['functions'] if v['id']==m),
                                                      behavioral_map[m],analysis) for m in behavioral_members}
        else:
            require(exact_comparison(unit),'unit is not completely proven')
            behavioral_claims={}
        require(unit['unclaimed_bytes']==0,'unit is not completely proven')
        # A complete unit normally contains only closed function CODE.
        # It can also carry literal tails already proved for internal
        # canonical members.  Every such byte is revalidated below; no
        # other excess byte is permitted in the natural object.
        tails=unit.get('owned_code_tails')
        if tails is None:
            # Receipts predating internal-tail support could only own the
            # target's final tail.
            tail_size=owned_end-end if item['state']=='FUNCTION_WITH_DATA_MATCH' else 0
            tail_payloads={fid:tail} if tail_size else {}
        else:
            require(isinstance(tails,list),'unit owned CODE tails are malformed')
            tail_size=0;seen_tail_ids=set();tail_payloads={}
            for owned_tail in tails:
                tail_id=owned_tail.get('id')
                require(isinstance(tail_id,str) and tail_id not in seen_tail_ids,'duplicate unit owned CODE tail')
                seen_tail_ids.add(tail_id)
                tf=next((v for v in analysis.get('functions',[]) if v['id']==tail_id),None)
                require(tf is not None and tf['hunk']==extent['hunk'],'unit owned CODE tail has unknown function')
                tail_start,tail_end=owned_tail.get('start'),owned_tail.get('end')
                strings=owned_tail.get('strings');padding=owned_tail.get('alignment_padding')
                require(tail_start==tf['end'] and isinstance(tail_end,int) and isinstance(strings,list) and padding in (0,1),
                        'invalid unit owned CODE-data bounds')
                literal=b''.join(s['text'].encode('ascii')+b'\0' for s in strings)
                payload=literal+(b'\0' if padding else b'')
                require(tail_end==tail_start+len(payload) and sha256(payload)==owned_tail.get('expected_tail_sha256'),
                        'unit owned CODE-data payload disagrees')
                require(blob[h['content_offset']+tail_start:h['content_offset']+tail_end]==payload,
                        'unit owned CODE-data is not immutable game bytes')
                mr=next((v for v in unit['members'] if v['id']==tail_id),None)
                require(mr and all(mr.get('owned_code_data',{}).get(k)==v for k,v in owned_tail.items() if k!='id'),
                        'unit member tail proof differs')
                tail_payloads[tail_id]=payload
                tail_size+=len(payload)
            if item['state']=='FUNCTION_WITH_DATA_MATCH':
                require(fid in seen_tail_ids,'unit omitted promoted target CODE-data tail')
        widening=sum(2*len(c['deletions']) for c in behavioral_claims.values())
        require(unit['actual_length']==unit['expected_length']+tail_size+widening,
                'unit has unproven bytes beyond its complete contribution')
        if item['state']=='FUNCTION_WITH_DATA_MATCH' and tails is None and tail_size:
            require(unit['ordered_members'][-1]['id']==fid,
                    'owned CODE-data target is not the final unit member')
        require(unit['expected_sha256']==unit['normalized_sha256'] or behavioral_claims and unit['normalized_sha256'] is None,
                'unit normalized bytes differ')
        require(any(m['id']==fid for m in unit['ordered_members']),'promoted function missing from unit')
        unit_raw=[];unit_compiled_raw=[]
        for m in unit['ordered_members']:
            mf=next((v for v in analysis.get('functions',[]) if v['id']==m['id']),None)
            require(mf and all(mf[k]==m[k] for k in ('hunk','start','end','size','sha256')),'unit member evidence changed')
            mr=next((v for v in unit['members'] if v['id']==m['id']),None)
            # The final owned-literal member carries its code comparison
            # beneath the distinct tail proof; ordinary members expose it
            # directly.  In either case only the closed function bytes
            # may equal the immutable function extent hash.
            normalized=mr.get('normalized_sha256') if mr else None
            if normalized is None and mr:
                normalized=mr.get('code_comparison',{}).get('normalized_sha256')
            if m['id'] in behavioral_claims:
                claim=behavioral_claims[m['id']]
                reduced=(mr or {}).get('reduced_comparison') or {}
                require(mr and mr['verdict']=='BEHAVIORAL_EQUAL' and mr.get('deletions')==claim['deletions'] and
                        reduced.get('verdict')=='EQUAL' and reduced.get('normalized_sha256')==m['sha256'],
                        'behavioral unit member does not reproduce its recorded claim')
            else:
                require(mr and mr['verdict']=='EQUAL' and normalized==m['sha256'],'unmatched member in unit')
            # The linker's CODE contribution places a member's compiler-
            # owned literal bundle immediately after that member, before
            # the following separately linked source object.  It is
            # immutable and already checked above, but must participate in
            # the complete-object hash in that physical order.
            member_raw=bytes.fromhex(mf['raw_bytes'])
            unit_raw.append(member_raw)
            unit_compiled_raw.append(member_raw+tail_payloads.get(m['id'],b''))
        body_hash=sha256(b''.join(unit_raw));compiled_hash=sha256(b''.join(unit_compiled_raw))
        # Older receipts name the closed function extents as their expected
        # bytes.  New receipts retain that stable coverage hash and add an
        # explicit complete-contribution hash for literal bundles.  Accept
        # the brief transitional format created before the latter field
        # existed, but still require it to be one of the two immutable
        # constructions rather than an arbitrary digest.
        require(unit['expected_sha256'] in (body_hash,compiled_hash),'complete unit original bytes disagree')
        if 'expected_compiled_sha256' in unit:
            # Address fields in the actual linked object are normalized
            # only by the member comparisons above.  The immutable
            # complete-contribution digest therefore proves the expected
            # code-plus-tail sequence, not raw link-time displacements.
            require(unit['expected_sha256']==body_hash and unit['expected_compiled_sha256']==compiled_hash,
                    'complete unit compiled bytes disagree')
        for dep,digest in unit['dependency_sources'].items():
            canonical_dep=ledger['functions'].get(dep) or behavioral_map.get(dep,{})
            require(covers(canonical_dep,digest),'unit dependency source changed')
    else:
        from resident_interfaces import evidence as resident_interface_evidence
        if proof['compiler'].get('candidate_overlay_node')==0:
            import helper_exports
            helper_exports.register(read_source(root, source, names_root=None).decode('ascii'),helper_exports.original_helpers([f]))
        resident_interface_evidence([f],read_source(root, source, names_root=None).decode('ascii'),proof['compiler'],blob,model,analysis['a4']['bias'])
    if 'resident_data_interfaces' in proof['compiler']:
        from compiler_oracle import cached
        artifact=cached(proof['cache_key'])
        require(artifact is not None and artifact['status']=='COMPILED' and artifact['identity']==proof['compiler'] and
                artifact['contribution'].get('resident_data_interfaces'),
                'resident DATA interface artifact is absent or differs from its proof')
    return dict(id=fid,node=h['node'],**extent,source=item['source'],proof=item['proof'],state=item['state']),owned_end
