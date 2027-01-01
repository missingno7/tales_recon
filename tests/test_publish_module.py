"""A module is published by the recipes of its accepted receipts, or not at all."""
import json
from pathlib import Path
import sys

import pytest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from common import FormatError,json_bytes,sha256
import names
import publish_module as publisher


@pytest.fixture
def tree(tmp_path):
    (tmp_path/'src').mkdir();(tmp_path/'recovery/proofs').mkdir(parents=True)
    functions={'ov07_F_%04X'%start:dict(name=name) for start,name in ((0x100,'draw_scene'),(0x200,'load_scene'),(0x300,'leave_scene'))}
    (tmp_path/'recovery/names.json').write_text(json.dumps(dict(schema_version=1,functions=functions,globals={})))
    (tmp_path/'src/scenes.c').write_text('int draw_scene() { return 1; }\n\nint load_scene() { return 2; }\n\nint leave_scene() { return 3; }\n')
    yield tmp_path
    names.load_registry.cache_clear();names._maps.cache_clear()


def accept(tree,fid,unit=None,state='FUNCTION_CODE_MATCH',**compiler):
    comparison={}
    if unit:
        path='recovery/%s.unit.json'%fid;(tree/path).write_bytes(json_bytes(unit));comparison['complete_unit_receipt']=path
    path='recovery/proofs/%s.json'%fid
    (tree/path).write_bytes(json_bytes(dict(comparison=comparison,compiler=dict(profile='aztec36',**compiler))))
    return dict(source='src/recovered/%s.c'%fid,source_sha256='0'*64,proof=path,state=state)


BESIDE_A_CLAIM=dict(behavioral_functions={'ov07_F_0900':{}})


def test_each_function_keeps_the_recipe_of_its_receipt(tree):
    group=dict(id='ov07_F_0200',verification_policy='Every linked byte',natural_interval=dict(interval=[0x200,0x400]),
               object_groups=[['ov07_F_0200','ov07_F_0300']],member_sources={'ov07_F_0200':'x','ov07_F_0300':'y'},per_member_profiles=True)
    ledger=dict(BESIDE_A_CLAIM,functions={'ov07_F_0100':accept(tree,'ov07_F_0100',state='FUNCTION_WITH_DATA_MATCH',additional_libraries=[dict(library='m.lib')]),
                           'ov07_F_0200':accept(tree,'ov07_F_0200',group),'ov07_F_0300':accept(tree,'ov07_F_0300',group)})
    requests,units,references=publisher.plan([tree/'src/scenes.c'],ledger,root=tree)
    assert [r['id'] for r in requests]==['ov07_F_0100']
    assert requests[0]['owned_code_data'] and requests[0]['extra_libraries']==['m.lib'] and requests[0]['profiles']==['aztec36']
    assert len(units)==1 and units[0]['fid']=='ov07_F_0200' and units[0]['natural_interval']=='0x200..0x400'
    assert units[0]['member_sources']=={'ov07_F_0300':'src/scenes.c#leave_scene'} and units[0]['per_member_profiles']
    assert set(units[0]['canonical_refs'])=={'ov07_F_0200','ov07_F_0300'} and len(references)==3


def test_published_functions_are_left_alone(tree):
    ledger=dict(BESIDE_A_CLAIM,functions={fid:accept(tree,fid) for fid in ('ov07_F_0100','ov07_F_0200','ov07_F_0300')})
    reference='src/scenes.c#draw_scene'
    ledger['functions']['ov07_F_0100'].update(source=reference,source_sha256=sha256(names.read_source(tree,reference)))
    requests,_,_=publisher.plan([tree/'src/scenes.c'],ledger,root=tree)
    assert [r['id'] for r in requests]==['ov07_F_0200','ov07_F_0300']


def test_an_overlay_module_is_one_unit(tree,monkeypatch):
    import check_unit,recovery_state
    functions={fid:accept(tree,fid,**more) for fid,more in (('ov07_F_0100',dict(state='FUNCTION_WITH_DATA_MATCH')),
                                                            ('ov07_F_0200',{}),('ov07_F_0300',{}))}
    proof=json.loads((tree/functions['ov07_F_0100']['proof']).read_text());proof['compiler']['profile']='aztec36-x3'
    (tree/functions['ov07_F_0100']['proof']).write_text(json.dumps(proof))
    for start,item in zip((0x100,0x200,0x300),functions.values()):item['evidence_extent']=dict(hunk=7,start=start,end=start+0x100)
    rows=[dict(id=fid,hunk=7,start=x['evidence_extent']['start'],end=x['evidence_extent']['end']) for fid,x in functions.items()]
    monkeypatch.setattr(recovery_state,'evidence',lambda:dict(functions=rows))
    groups=[['ov07_F_0200','ov07_F_0300']]
    monkeypatch.setattr(check_unit,'proven_unit_groups',lambda members,new,ledger:(groups,None))
    requests,units,_=publisher.plan([tree/'src/scenes.c'],dict(functions=functions),root=tree)
    assert requests==[] and len(units)==1;unit=units[0]
    assert unit['fid']=='ov07_F_0200' and unit['profiles']==['aztec36'] and unit['member_profiles']=={'ov07_F_0100':'aztec36-x3'}
    assert unit['natural_interval']=='0x100..0x400' and unit['object_groups']==groups and not unit['with_m_lib']
    assert set(unit['member_sources'])=={'ov07_F_0100','ov07_F_0300'} and set(unit['canonical_refs'])==set(functions)


def test_a_module_out_of_order_or_without_identity_is_refused(tree):
    (tree/'src/scenes.c').write_text('int load_scene() { return 2; }\n\nint draw_scene() { return 1; }\n')
    with pytest.raises(FormatError,match='order of their addresses'):publisher.module_functions(tree/'src/scenes.c',tree)
    (tree/'src/scenes.c').write_text('int helper() { return 2; }\n')
    with pytest.raises(FormatError,match='without an identity'):publisher.module_functions(tree/'src/scenes.c',tree)


def test_one_unequal_function_stops_the_whole_batch(monkeypatch):
    import check_function
    ids=['ov07_F_0100','ov07_F_0200']
    monkeypatch.setattr(check_function,'recovery',lambda:dict(functions={}))
    monkeypatch.setattr(publisher,'plan',lambda *a,**k:([dict(id=i,canonical_ref=i) for i in ids],[],{i:i for i in ids}))
    monkeypatch.setattr(publisher,'complete_objects',lambda *a,**k:[])
    monkeypatch.setattr(publisher,'verify',lambda *a,**k:{i:dict(id=i,verdict=v,reason='CODE_DIFFERS') for i,v in zip(ids,('EQUAL','DIFFER'))})
    monkeypatch.setattr(check_function,'regression_receipt',lambda *a:pytest.fail('the gate must not run'))
    assert publisher.publish(['src/scenes.c'])==1


def test_a_rolled_back_batch_brings_its_files_back(tree,monkeypatch):
    import recovery_state
    old='src/recovered/ov07_F_0100.c';(tree/old).parent.mkdir(parents=True);(tree/old).write_text('recovered() {}\n')
    (tree/'to_delete').mkdir();(tree/'to_delete/MANIFEST.md').write_text('# Retired files\n')
    reference='src/scenes.c#draw_scene'
    monkeypatch.setattr(recovery_state,'recovery',lambda:dict(functions={'ov07_F_0100':dict(source=reference)}))
    moved=publisher.retire([('ov07_F_0100',old)],{'ov07_F_0100':reference},root=tree)
    assert moved==[(old,reference)] and not (tree/old).exists() and old in (tree/'to_delete/MANIFEST.md').read_text()
    publisher.bring_back(moved,root=tree)
    assert (tree/old).read_text()=='recovered() {}\n' and old not in (tree/'to_delete/MANIFEST.md').read_text()
