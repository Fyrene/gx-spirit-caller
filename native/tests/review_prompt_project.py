"""Rebind EUR prompt argument types in isolated object comparisons only."""
from pathlib import Path
import re
import sys
from review_triage import obj,opened

NAMES={'Ov002_ResolveChosenOne','Ov002_ResolveTimeWizard','Ov002_ChooseFormationUnion',
       'func_ov002_021f52f0','func_ov002_02210810'}

def project(name,s):
    if name not in NAMES:
        raise ValueError(name)
    def edit(a,b,count=1):
        nonlocal s
        assert s.count(a)==count,(name,a,s.count(a))
        s=s.replace(a,b)
    if name=='Ov002_ChooseFormationUnion':
        edit('int val;', 'const char *val;')
        edit('(int)Ov002_EffectFitsSlot','Ov002_EffectFitsSlot')
    if name=='Ov002_ResolveTimeWizard':
        edit('Ov002_DestroySlots((int)self,','Ov002_DestroySlots(self,',2)
        edit('Ov002_AskYesNo((int)buf2);','pc_show_prompt_text(1,buf2,0);')
        edit('(int)func_ov002_02210bf0','func_ov002_02210bf0')
    if name=='func_ov002_021f52f0':
        edit('int (*callback)();','PcFit *callback;')
        edit('callback=func_ov002_021ea390;', 'callback=fit_func_ov002_021ea390;')
        edit('(int)callback','callback')
    if name=='Ov002_ResolveChosenOne':
        edit('func_ov002_0229cf10(buf,(const char *)0x4b,2);','pc_request_number(buf,DialogText_Get(0x4b),2);')
        edit('idx=Card_GetName(((Card *)((char *)card+0x120))[self->slots[data_ov002_022ce288.selected]].id);',
             'idx=self->slots[data_ov002_022ce288.selected];')
        edit('func_ov002_021ae430(self->side,(const char *)idx);',
             'pc_request_name(self->side,Card_GetName(((Card *)((char *)card+0x120))[idx].id));')
        edit('idx=Ov002_GetCardWordByCopy(self->slots[i]);','card=Ov002_GetCardWordByCopy(self->slots[i]);')
        edit('Ov002_SendHandCardToGrave(self->side,idx,0);','Ov002_SendHandCardToGrave(self->side,card,0);')
        edit('(Card *)Ov002_GetCardWordByCopy','Ov002_GetCardWordByCopy')
        edit('(int)func_ov002_0221beac','pc_request_reference(func_ov002_0221beac)',3)
    if name=='func_ov002_02210810':
        edit('(int)func_ov002_022107b4','pc_request_reference(func_ov002_022107b4)')
    buffers=set(re.findall(r'\b(buf[012]?)\[(?:0x100|0x200|256)\]',s))
    def format_call(m):
        dest,fmt,val=m.groups()
        assert dest in buffers and fmt!=dest
        if fmt not in buffers:
            assert fmt in {'0x13','0x24','0x39','0x45'}
            fmt='DialogText_Get('+fmt+')'
        return f'pc_expand_text({dest},{fmt},"%s",{val});'
    s,n=re.subn(r'Ov002_FormatText\((buf[012]?), *(?:\(int\)|\(const char \*\))?(\w+), *(val|Card_Get(?:TypeName|AttributeName|Name)\(\w+\))\);',format_call,s)
    assert n=={'Ov002_ResolveChosenOne':0,'Ov002_ResolveTimeWizard':3,'func_ov002_02210810':2}.get(name,1)
    def request(m):
        side,buf=m.groups()
        assert buf in buffers
        return f'pc_request_text({side},{buf});'
    s,n=re.subn(r'func_ov002_021ae400\((self->\w+), *(?:\(int\))?(buf[012]?)\);',request,s)
    assert n==1
    return s

if __name__=='__main__':
    out=Path(sys.argv[1])
    out.resolve().relative_to(Path('build').resolve())
    out.mkdir()
    flags=obj.production_flags()
    seen=set()
    for r,p in opened({'prompt-project'}):
        name=r['name']
        if name not in NAMES:
            continue
        ((eur,b),(src,a))=p
        raw=eur[slice(*b)]
        body=project(name,raw)
        # A smaller local cannot use the 256-byte formatting contract.
        small=raw.replace('buf[0x100]','buf[16]').replace('buf[0x200]','buf[16]').replace('buf0[256]','buf0[16]')
        assert small!=raw
        try:
            project(name,small)
        except AssertionError:
            pass
        else:
            raise ValueError('accepted undersized buffer: '+name)
        unit=Path(r['native']).relative_to('native')
        folder=out/name
        folder.mkdir()
        for target in obj.TARGETS:
            def build(label,s):
                o,err=obj.build(folder/unit.name,target,label,folder,s,unit.parent,flags[target,str(unit)])
                assert o and name in obj.sp.check_output(['nm','-g','--defined-only',o],text=True).split(),err
                return o
            status,digest=obj.compare(build('native',src),build('eur',src[:a[0]]+body+src[a[1]:]))
            print(name,target,status,digest[:12])
            assert status=='equal'
        seen.add(name)
    assert seen==NAMES
