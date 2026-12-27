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


def selection(name,old,new,body,leaves):
    """Fixed EUR storage contracts. Only literal lvalues and calls are mapped."""
    def exact(text, a,b, count=1):
        if text.count(a)!=count:
            raise ValueError((name,a))
        return text.replace(a,b)
    if name=='func_ov002_021f980c':
        text=dead_context(body,old,new,leaves)
        return exact(text,'Ov002_CountListableCards((void *)side,','Ov002_CountListableCards(side,'),'side-index'
    if old!=new:
        return body,'original'
    if name=='func_ov002_02280b74':
        # Preserve the 16-byte alignment of the former int[11] local.
        text=exact(stats(body),'Ov002CardStats buf;', '_Alignas(16) Ov002CardStats buf;')
        for src,dst in (
            ('char *cursor;', 'const Ov002Slot *cursor;'),
            ('data_ov002_022cf16c + (player & 1) * 0x868 + 0x30','data_ov002_022cf16c.players[player & 1].slots'),
            ('cursor += 0x14','++cursor'),
            ('((unsigned int)(*(int *)cursor << 19) >> 19)','cursor->card.id')):
            text=exact(text,src,dst)
        return text,'slot-walk'
    if name not in ('func_ov002_0228cdc0','func_ov002_0228df3c'):
        return body,'original'
    text=exact(body,'int info[11];','Ov002CardStats info;')
    text,n=re.subn(r'(\bfunc_ov002_0227b090\([^;]+, )\(int\)info\);',r'\1&info);',text)
    if n!=1:
        raise ValueError(name)
    text=text.replace('info[5]','info.attack').replace('info[6]','info.defense')
    if name=='func_ov002_0228df3c':
        text=exact(text,'func_ov002_022576d8((int)self)','func_ov002_022576d8(self)')
        text=exact(text,'func_ov002_0228c81c((int)self,','func_ov002_0228c81c(self,',9)
        return text,'selection-record'
    for dead in ('j','listPtr'):
        if len(re.findall(r'\b'+dead+r'\b',text))!=1:
            raise ValueError(dead)
    for src,dst in (
        ('shift, j, temp','shift, temp'),('int *listPtr;',''),
        ('unsigned char *entry;', 'const Ov002Slot *entry;'),
        ('data_ov002_022cf16c + (player & 1) * 0x868 + slot * 20',
         '&data_ov002_022cf16c.players[player & 1].slots[slot]'),
        ('*(unsigned int *)(entry + 0x40)','entry->flags'),
        ('((CardBits *)(entry + 0x30))->id','entry->card.id'),
        ('*(int *)(data_ov002_022d016c + 0xcf8)','data_ov002_022cf16c.phase'),
        ('*(int *)(data_ov002_022d016c + 0xcec)','data_ov002_022cf16c.turnPlayer'),
        ('*(int *)(data_ov002_022cf16c + ((1 - player) & 1) * 0x868)',
         'data_ov002_022cf16c.players[(1 - player) & 1].lifePoints')):
        text=exact(text,src,dst)
    return text,'selection-words'


def row_addresses(name,old,new,body,leaves):
    """Lift only byte base addresses. Keep EUR indexing and calls unchanged."""
    if old!=new:
        return body,'original'
    root='data_ov002_022cf16c'
    rules={
        'Ov002_ComputeSlotLevel': [('(u32)'+root+' + off + 0x30',root+' + off + 0x30')],
        'Ov002_GetSlotAttributeWithPriority': [('(unsigned int)'+root+'+off',root+'+off')],
        'func_ov002_021ebacc': [
            ('int row = (int)'+root+' + poff;', 'char *row = '+root+' + poff;'),
            ('int row2 = (int)data_ov002_022cf1a4 + poff;', 'char *row2 = data_ov002_022cf1a4 + poff;')],
        'func_ov002_0223c918': [('u32 base;', 'char *base;'),
                                ('(u32)'+root+' + offset;',root+' + offset;')],
        'func_ov002_0223cf18': [('u32 base = (u32)'+root, 'char *base = '+root),
                                ('i < count','(u32)i < count')],
        'func_ov002_022979bc': [('p = '+root+' + off;', 'p = (char *)&'+root+' + off;'),
                                ('(unsigned int)'+root+' + off','(char *)&'+root+' + off')]
    }
    if name not in rules:
        return body,'original'
    if '0x868' not in body or '0x864' in body:
        raise ValueError(name)
    if name=='func_ov002_021ebacc':
        if re.search(r'\bself\b',body):
            raise ValueError(name)
        body=body.replace('{','{ (void)self;',1)
    for before,after in rules[name]:
        if body.count(before)!=(2 if before=='i < count' else 1):
            raise ValueError((name,before))
        body=body.replace(before,after)
    return body,'row-address'
