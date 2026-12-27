"""Independent EUR caller adaptations used only by the offline audit."""
from pathlib import Path
import re
from review_inventory import definitions, exports


def providers(flags, targets, span, parameters):
    files={}
    for folder,ids in [('activate','021ff46c 021ff354 021ff3bc 021ff400'),
                       ('resolve','021f6378 021f4a00 021f4a4c 0223fa20')]:
        for addr in ids.split():
            f='func_ov002_'+addr
            files[f]=('../src/overlay002/'+f+'.c','pc/'+folder+'/'+f+'.c')
    loc=definitions({p for pair in files.values() for p in pair},set(files))
    for target in targets:
        lib=exports(Path('build/direct',target,'libgxpc.a'))
        for fn,(_,unit) in files.items():
            if lib[fn]!=1 or (target,unit) not in flags:
                raise ValueError((fn,target))
    for fn,pair in files.items():
        for path in pair:
            text=Path(path).read_text()
            bounds=span(text,loc[path,fn])
            args=parameters(fn,text,bounds)
            if len(args)!=2 or '*' not in args[0][0] or args[1]!=('int','unused1'):
                raise ValueError(path)
            body=text[slice(*bounds)]
            if fn=='func_ov002_021ff46c':
                body=body.replace('func_ov002_021ff3bc(p, unused1)', '', 1)
            if re.search(r'\bunused1\b',body.replace('(void)unused1;', '', 1)):
                raise ValueError(path)
    return set(files)


def dead_context(body, old, new, leaves):
    if (not old or not new or len(old)!=2 or len(new)!=2 or old[0]!=new[0]
            or old[1][1]!=new[1][1] or '*' not in new[1][0]
            or old[1][0] not in ('int',new[1][0])):
        return body
    for fn in sorted(leaves):
        # The first argument may have a named struct cast but no call.
        pattern=(r'(\b'+fn+r'\(\s*(?:\((?:struct )?\w+ \*\))?'+old[0][1]+
                 r'\s*,\s*)(?:\(int\))?('+old[1][1]+r')(\s*\))')
        body=re.sub(pattern,r'\1\2 != 0\3',body)
    return body


def stats(body):
    decl=re.findall(r'\bint (buf|stats)\[11\];',body)
    if len(decl)!=1:
        return body
    v=decl[0]
    new=body.replace('int '+v+'[11];','Ov002CardStats '+v+';')
    for index,member in enumerate(('unk10','attack','defense','baseAttack'),4):
        new=new.replace(v+'['+str(index)+']',v+'.'+member)
    call=r'(\b(?:func_ov002_0227aee0|func_ov002_0227af30|Ov002_ComputeCardStats)\([^;]*?,\s*)'+v+r'\)'
    new,n=re.subn(call,r'\1&'+v+')',new)
    if not n or re.search(r'\b'+v+r'\s*\[',new):
        return body
    return new


def derive(name,old,new,body,leaves):
    if name=='Ov002_DestroySlot':
        if old!=[('int','arg0'),('int','arg1'),('int','arg2')] or new!=[
                ('PcTrigger *','self'),('int','player'),('int','slot')]:
            return body,'original'
        body=re.sub(r'\barg([012])\b',lambda m:new[int(m[1])][1],body)
        return body.replace('int mask = 1 <<','u32 mask = 1u <<'),'unsigned-zone'
    if old==new:
        if name in ('func_ov002_0228d9ec','func_ov002_0228da54'):
            result,n=re.subn(r'\bint (row2?) = \(int\)(data_ov002_022cf(?:16c|1a4)) \+ poff;',
                             r'char *\1 = \2 + poff;',body)
            if n==2:
                return result,'row-address'
        if name=='func_ov002_0228635c':
            raw='*(unsigned int *)(data_ov002_022cf178 + (player & 1) * 0x868)'
            if body.count(raw)==1:
                return body.replace(raw,'data_ov002_022cf16c.players[player & 1].handCount'),'hand-word'
        result=stats(body)
        if result!=body:
            return result,'signed-stats'
    result=dead_context(body,old,new,leaves)
    return result,'unused-context' if result!=body else 'original'
