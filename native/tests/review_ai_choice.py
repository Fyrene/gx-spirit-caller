"""Offline byte-to-field projections for CPU battle evaluation, no gameplay edits."""
import re
import sys
from pathlib import Path
from review_triage import obj,opened

KEYS='021aa558 02283c70 02284324 022848e0 02284b3c'.split()
A='data_ov002_022cd538.cards'
RESULT='data_ov002_022cd71c'
FIELDS='direct result source target lose_source lose_target own_damage opponent_damage'.split()

def rewrite(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(key,x,s.count(x))
        s=s.replace(x,y)
    if key=='021aa558':
        edit('struct Stats','Ov002CardStats',3)
        edit('*(Ov002CardStats *)(data_ov002_022cd524+p*0xdc+s*0x2c+0x14)','*pc_battle_stats(p,s)')
        for k,v in zip('type attr atk def baseatk basedef'.split(),
                       'kind unk10 attack defense baseAttack baseDefense'.split()):
            s=re.sub(r'(st->|stats\[[^]]+\]\.)'+k+r'\b',r'\g<1>'+v,s)
        for k in ('other','mine'):
            edit(k+'->type==data_ov002_', '(u32)'+k+'->type==data_ov002_')
    if key=='02283c70':
        edit('struct State save;', 'Ov002Battle save;')
        names=dict(zip('mode result source target a b damageA damageB'.split(),FIELDS))
        s=re.sub(r'out->(\w+)',lambda m:'out->'+names[m[1]],s)
        for old,new in [('source','slot'),('opponent','other'),('target','otherSlot'),('mode','direct')]:
            edit('gOv002_Battle.'+old,'gOv002_Battle.'+new)
        edit('damage[j].player','damage[j].target')
        edit('*(int *)((char *)&gOv002_Battle + player*0x38+0x48)','gOv002_Battle.sides[player].atk')
        for label,field in [('44c','destroy'),('450','unk30')]:
            for side in ('player','(1-player)'):
                edit('*(int *)(data_ov002_022cd'+label+'+'+side+'*0x38)','gOv002_Battle.sides['+side+'].'+field)
        for label,field in [('548','unk10'),('54c','attack'),('550','defense')]:
            s=re.sub(r'data_ov002_022cd'+label+r'(\[[^]]+\]\[\w+\])\.value',A+r'\1.'+field,s)
    if key=='02284324':
        def load(m):
            return A+'['+m[2]+']['+m[3]+'].'+{'54c':'attack','550':'defense'}[m[1]]
        s=re.sub(r'\*\(int \*\)\(data_ov002_022cd(54c|550)\+(\w+)\*0xdc\+(\w+)\*0x2c\)',load,s)
        edit('struct Entry *entry=(struct Entry *)(data_ov002_022cd524+player*0xdc);',
             'const Ov002CardStats *entry='+A+'[player];')
        edit('entry->value','entry->attack')
        edit('char *row=data_ov002_022cd54c+player*0xdc;', 'const Ov002CardStats *row='+A+'[player];')
        edit('int off=idx*0x2c;','')
        edit('*(int *)(row+off)','row[idx].attack',3)
    if key=='022848e0':
        edit('char *row, *table;','const Ov002Slot *row; const Ov002CardStats *table;')
        edit('data_ov002_022cf16c + (opponent & 1)*0x868','data_ov002_022cf16c.players[opponent & 1].slots')
        edit('data_ov002_022cd524 + opponent*0xdc',A+'[opponent]')
        edit('*(unsigned short *)(row + tmp.slot*0x14 + 0x38)','row[tmp.slot].active')
        for member in ('tmp.slot','out->slot'):
            edit('*(int *)(table + '+member+'*0x2c + 0x2c)','table['+member+'].defense')
        edit('func_ov002_0229cd70((int)out, (int)&tmp, 0x20);','*out=tmp;')
    if key=='02284b3c':
        edit('score-=2; break;', 'score-=2;\n     break;')
        for i,k in enumerate(FIELDS):
            s=s.replace('*(int *)(data_ov002_022cd524+'+hex(0x1f8+4*i)+')',RESULT+'.'+k)
        edit('*(int *)(data_ov002_022cd524+player*0xdc+idx*0x2c+0x28)',A+'[player][idx].attack')
        for name in ('tmp','fallback'):
            edit('func_ov002_0229cd70(data_ov002_022cd71c,&'+name+',0x20);',RESULT+'='+name+';')
    if key in ('022848e0','02284b3c'):
        names=dict(zip('kind count a slot b score c value'.split(),FIELDS))
        s=s.replace('struct Result','AttackChoice')
        s=re.sub(r'(out->|tmp\.)(\w+)',lambda m:m[1]+names[m[2]],s)
    return s

def compare_batch(out,evidence,keys,project,negative=None):
    out.resolve().relative_to(Path('build').resolve())
    out.mkdir()
    flags=obj.production_flags()
    seen=set()
    for r,p in opened({evidence}):
        name=r['name']
        key=name.removeprefix('func_ov002_')
        if key not in keys:
            continue
        ((eur,b),(src,a))=p
        body=project(key,eur[slice(*b)])
        unit=Path(r['native']).relative_to('native')
        folder=out/name
        folder.mkdir()
        for target in obj.TARGETS:
            def build(label,s):
                o,err=obj.build(folder/unit.name,target,label,folder,s,unit.parent,flags[target,str(unit)])
                assert o and name in obj.sp.check_output(['nm','-g','--defined-only',o],text=True).split(),err
                return o
            native=build('native',src)
            def substitute(value):
                return src[:a[0]]+value+src[a[1]:]
            status,digest=obj.compare(native,build('eur',substitute(body)))
            if negative:
                old,new=negative[key]
                assert old in body
                control=build('negative',substitute(body.replace(old,new,1)))
                assert obj.compare(native,control)[0]!='equal',(key,target)
            print(name,target,status,digest[:12])
            if status=='equal':
                seen.add((key,target))
    print(len(seen),'of',2*len(keys),'identical')
    assert len(seen)==2*len(keys), "incomplete comparison"

if __name__=='__main__':
    compare_batch(Path(sys.argv[1]),'choice-views',KEYS,rewrite)
