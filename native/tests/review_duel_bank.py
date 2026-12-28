"""Audit duel accesses and EUR bodies independently. No production edits."""
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
import json
import os
from pathlib import Path
import shlex
import subprocess as sp
import sys
import time
from review_triage import opened, tokens, rank, obj

BANK='data_ov002_022cf16c'
# EUR base 022cf16c, subview 022d016c, records 022d0250.
FIELDS={'players':(0,0x10d0),'flags':(0x10d0,4),'over':(0x10e0,4),
        'records':(0x10e4,0x400),'nodes':(0x14e4,0x800),
        'turnPlayer':(0x1cec,4),'phase':(0x1cf8,4),'linked':(0x1d0c,4),
        'unk1d24':(0x1d24,4),'dialogResult':(0x1d44,4),
        'selectedPlayer':(0x1d70,4),'selectedArea':(0x1d74,4),'selectedIndex':(0x1d78,4),
        'selectionPlayer':(0x1d6c,4),'actionRunning':(0x1d54,4),'scanIndex':(0x1d28,4),
        'requestRemote':(0x1d8c,4),'requestState':(0x1d9c,4),'linkEnded':(0x1d10,4),
        'requestActive':(0x1d90,4),'requestKind':(0x1d98,4),'idle':(0x1d14,4),
        'turnStep':(0x1d1c,4),'selectionKind':(0x1d48,4),
        'requestPlayer':(0x1d94,4),'requestValues':(0x1da0,16),'replyValues':(0x1db0,16)}

def walk(node):
    yield node
    for sub in node.get('inner',[]):
        yield from walk(sub)

def accesses(unit,name,flags):
    cmd=shlex.split(os.environ['WINCC'])+flags+['-fsyntax-only','-Xclang','-ast-dump=json',
          '-Xclang','-ast-dump-filter='+name,str(unit)]
    # The Zig driver expects an output object even for an AST dump. Use the
    # driver's printed frontend arguments, preserving its target and includes.
    driver=sp.run(cmd+['-###'],capture_output=True,text=True)
    (frontend,)=[shlex.split(line) for line in driver.stderr.splitlines() if '"-cc1"' in line]
    assert frontend[1]=='-cc1' and frontend[-1]==str(unit) and '-o' not in frontend
    data=sp.check_output(frontend,text=True).strip()
    roots=[]
    while data:
        tree,n=json.JSONDecoder().raw_decode(data)
        data=data[n:].lstrip()
        if tree.get('kind')=='FunctionDecl' and tree['name']==name and any(
                n['kind']=='CompoundStmt' for n in tree.get('inner',[])):
            roots.append(tree)
    assert len(roots)==1
    return Counter(n['name'] for n in walk(roots[0]) if n.get('kind')=='MemberExpr' and
        n['inner'][0]['type']['qualType'] in ('Ov002Duel','Ov002Duel *','const Ov002Duel *'))

def project(name,body):
    def edit(a,b,count=1):
        nonlocal body
        if body.count(a)!=count:
            raise ValueError((name,a,body.count(a)))
        body=body.replace(a,b)
    if name=='func_ov002_021bdde0':
        edit('u32 row = b * 0x14;', 'const Ov002Slot *slot=&data_ov002_022cf16c.players[a & 1].slots[b];')
        edit('u32 off = (a & 1) * 0x868;', '')
        for cast in ('','(u32)'):
            edit('*(u32 *)('+cast+'data_ov002_022cf1ac + off + row)','slot->flags')
        edit('*(u16 *)(data_ov002_022cf1a4 + off + row)','slot->active',2)
        edit('*(u32 *)(data_ov002_022cf1a8 + off + row)','slot->counter',2)
        edit('struct Card *p = (struct Card *)(data_ov002_022cf16c + off + 0x30 + row);',
             'const Ov002CardWord *p = &slot->card;')
        edit('p->code * 2 + p->owner','p->index * 2 + p->player')
        edit('case 0x1411:', '/* fall through */'+chr(10)+'case 0x1411:')
    if name in ('Ov002_StartManticoreOfDarkness','func_ov002_021f8fc0'):
        pending='data_ov002_022d016c.'
        if name.startswith('Ov002'):
            edit('(int)func_ov002_021f8a14','pc_request_reference(func_ov002_021f8a14)')
            edit(pending+'choice',BANK+'.dialogResult',3)
            edit(pending+'kind',BANK+'.selectedArea',2)
            # Snapshot only after the selector returns. No intervening
            # call, assignment or volatile read before either consumer.
            edit('(int)'+pending+'side','side')
            edit(pending+'side','side',2)
            edit(pending+'index','index',2)
            edit(BANK+'[(u32)side & 1].cards',BANK+'.players[side & 1].hand')
            edit('if(Ov002_IsTargetPicked() != 0) {',
                 'if(Ov002_IsTargetPicked() != 0) { int side='+BANK+'.selectedPlayer; int index='+BANK+'.selectedIndex;')
        else:
            edit('void *side = '+pending+'side','int side = '+BANK+'.selectedPlayer')
            edit(pending+'index',BANK+'.selectedIndex')
            edit('struct Card *card','Ov002CardWord *card')
            edit(BANK+'[(u32)side & 1].cards',BANK+'.players[side & 1].hand',2)
            edit('card->value * 2 + card->bit','card->index * 2 + card->player')
    if name=='func_ov002_02263b54':
        for a,b in [
            ('Bank *base = (Bank *)((player & 1) * 0x868 + (int)data_ov002_022cf16c);',
             'Ov002Player *base = &data_ov002_022cf16c.players[player & 1];'),
            ('base->slots[i].value','base->slots[i].active'),
            ('char *p = (char *)base + 0x30;\n                    p = p + i * 20;\n                    unsigned w = *(unsigned *)p;',
             'Ov002CardWord card = base->slots[i].card;'),
            ('((w << 2) >> 24)','card.index'), ('((w << 18) >> 31)','card.player')]:
            assert body.count(a)==1
            body=body.replace(a,b)
    if name=='func_ov002_02267f90':
        # The XOR already has type u32 under the usual arithmetic conversions.
        key='arg0 == (data_ov002_022cf16c.turnPlayer ^ data_ov002_022cf16c.unk1d24)'
        assert body.count(key)==1
        body=body.replace(key,'(u32)'+key)
    return body

def main():
    start=time.monotonic()
    out=Path(sys.argv[1])
    out.resolve().relative_to(Path('build').resolve())
    out.mkdir()
    flags=obj.production_flags()
    jobs=[(r,p) for r,p in opened({'duel-bank','slot-consumers'}) if len(p)==2 and BANK in rank(*(tokens(*v) for v in p))[3]]
    def test(job):
        r,((eur,b),(src,a))=job
        name=r['name']
        unit=Path(r['native']).relative_to('native')
        folder=out/name
        folder.mkdir()
        path=folder/unit.name
        fields=accesses(unit,name,flags['win64',str(unit)])
        assert not fields.keys()-FIELDS.keys()
        checks=''
        for key in sorted(fields.keys() & FIELDS.keys()):
            off,width=FIELDS[key]
            checks+=f'\n_Static_assert(__builtin_offsetof(Ov002Duel,{key})=={off} && sizeof({BANK}.{key})=={width},"{key}");'
        body=project(name,eur[slice(*b)])
        body,_=obj.duel_fields(name,body,eur)
        body,_=obj.adapt(name,src,a,eur,b,body)
        result=[name,','.join(f'{k}:{v}' for k,v in sorted(fields.items()))]
        for target in obj.TARGETS:
            def build(label,s):
                return obj.build(path,target,label,folder,s,unit.parent,flags[target,str(unit)])
            old,err=build('native',src+checks+'\n')
            assert old,(name,err)
            new,err=build('eur',src[:a[0]]+body+src[a[1]:])
            if not new:
                result.append('error:'+err[:60])
                continue
            assert name in sp.check_output(['nm','-g','--defined-only',new],text=True).split()
            result.append(obj.compare(old,new)[0])
        return fields,result
    with ThreadPoolExecutor(3) as executor:
        rows=list(executor.map(test,jobs))
    fields=sum((f for f,_ in rows),Counter())
    print(len(jobs),round(time.monotonic()-start,2),'seconds',fields)
    with (out/'results.tsv').open('w') as stream:
        for _,r in rows:
            print(*r,sep='\t',file=stream)
            if all(not item.startswith('error:') for item in r[2:]):
                print(*r)

if __name__=='__main__':
    main()
