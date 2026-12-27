"""EUR dispatch guard audit, limited to entry records bearing the registered ID."""
from pathlib import Path
import re
import struct
import sys

def registry(rom,addresses):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from overlay_data import overlay
    base,data=overlay(rom.read_bytes(),2)
    cards={}
    for addr,n in [(0x022c357c,812),(0x022c08c4,477),(0x022be1ac,193),(0x022bf3c4,224)]:
        for i in range(n):
            card,resolve,_,activate,_,choose=struct.unpack_from('<6I',data,addr-base+24*i)
            for column,fn in [('resolve',resolve),('activate',activate),('choose',choose)]:
                if fn:
                    cards.setdefault((column,fn),set()).add(card)
    result={}
    for (module,fn),values in addresses.items():
        if module!='overlay002' or len(values)!=1:
            continue
        for column in ('resolve','activate','choose'):
            key=column,int(next(iter(values)),16)
            if key in cards:
                result[column,fn]=cards[key]
    # Explicit second route, only this case forwards the unchanged event.
    fn='func_ov002_0221a798'
    via='func_ov002_02222cac'
    assert 0x14fd in result['resolve',via]
    for folder,suffix in [('../src/overlay002',', arg'),('pc/resolve','')]:
        text=Path(folder,via+'.c').read_text()
        assert 'struct Event {\n    u16 id;' in text
        assert ('switch (self->id) {\n    case 0x14fd: return '+fn+'((struct Arg *)self'+suffix+');') in text
    assert result['resolve',fn]=={0x137e}
    result['resolve',fn]={0x137e,0x14fd}
    return result

def guard_switch(body,expr,ids,handler):
    m=re.search(r'\bswitch\s*\('+re.escape(expr)+r'\)\s*\{',body)
    if not m or not ids:
        return body
    depth=1
    end=m.end()
    while depth and end<len(body):
        depth+=(body[end]=='{')-(body[end]=='}')
        end+=1
    block=body[m.end():end-1]
    cases=re.findall(r'\bcase\s+(0x[0-9a-f]+):',block)
    if (depth or re.search(r'\b(switch|default|goto)\b',block) or not block.rstrip().endswith('break;')
            or len(cases)!=len(re.findall(r'\bcase\b',block)) or {int(x,16) for x in cases}!=ids):
        return body
    return body[:end-1]+'default: '+handler+'\n'+body[end-1:]

def adapt_guard(body,src,contracts):
    import review_providers
    body,rule=review_providers.rewrite(body,*contracts)
    # Known consecutive phase labels. This comment documents actual
    # fallthrough, without changing code, compiler flags or diagnostics.
    step='data_ov002_022ce288.flag = 0;\n    case 0x7f:'
    if 'case 0x80:\n        data_ov002_022ce288.count = 0;\n        '+step in body:
        body=body.replace(step,step.replace(';\n',';\n        /* fall through */\n'))
        rule='phase-fallthrough'
    if (body.count('int card=Ov002_GetCardWordByCopy(slot);')==1 and
            body.count('func_ov002_0227adb8(self->owner,(void *)card,1,self->kind<<16);')==1 and
            len(re.findall(r'\bcard\b',body))==2 and
            'extern void *Ov002_GetCardWordByCopy(int);' in src and
            'extern void func_ov002_0227adb8(int side, void *p, int c, int d);' in src):
        body=body.replace('int card=','void *card=').replace('(void *)card','card')
        rule='copy-address'
    if 'extern int Ov002_CountFittingSlotsOf(void *a, int b);' in src:
        body=body.replace('Ov002_CountFittingSlotsOf((int)self,','Ov002_CountFittingSlotsOf(self,')
    fits=contracts[1]
    handlers=re.findall(r'callback = \(int\)(func_ov002_\w+);',body)
    if (len(handlers)==2 and all(fn in fits for fn in handlers) and
            body.count('int callback;')==1 and body.count('callback')==6 and
            body.count('Ov002_CountSlotsWhere(self, callback)')==2 and
            body.count('Ov002_StartSlotSelection(self->side, self->id, callback)')==1):
        body=body.replace('int callback;','PcFit *callback;')
        for fn in handlers:
            body=body.replace('callback = (int)'+fn+';', 'callback = '+fits[fn]+';')
        for fn in ('func_ov002_0225764c','Ov002_TributeSlot','Ov002_DestroySlot'):
            if 'extern int '+fn+'(void *, int, int);' in src:
                body=body.replace(fn+'((int)self,',fn+'(self,')
        rule='typed-slot'
    return body,'+'+rule if rule!='original' else ''

def rewrite(name,body,legacy,src,registry,contracts):
    key=('resolve',name)
    if key not in registry and ('choose',name) in registry:
        key=('choose',name)
    if key in registry:
        cond=key[0]
        values=registry[key]
        specs=[('p->id','Obj','id'),('self->code','Input','code'),('self->kind','Node0223def4','kind'),
               ('self->id','Self','id'),('h','Arg','id')]
        for expr,typ,field in specs:
            pat=r'struct '+typ+r'\s*\{\s*(?:u16|unsigned short) '+field+r';'
            owner='p' if expr in ('h','p->id') else 'self'
            if not all(re.search(pat,t) and name+'(struct '+typ+' *'+owner in t for t in (legacy,src)):
                continue
            if expr=='h' and 'u32 h = p->id;' not in body:
                continue
            result=guard_switch(body,expr,values,'pc_bad_effect_id(__func__, '+expr+');')
            if result!=body:
                result,extra=adapt_guard(result,src,contracts)
                return result,'dispatch-'+cond+extra
    values=registry.get(('activate',name))
    if not values:
        return body,'original'
    result=body
    if 'unsigned short field0 = *(unsigned short *)self;' in body:
        result=guard_switch(body,'field0',values,'abort();')
    elif (values=={0x12d2,0x1710} and all('typedef struct {\n    unsigned short field_00;' in t for t in (legacy,src))):
        branch="""if (p->field_00 != 0x12d2) {
        if (p->field_00 == 0x1710) {
            id = 0x1730;
            need = 2;
        }"""
        result=body.replace(branch,branch+' else abort();')
    elif values=={0x15b6,0x167e,0x169e} and all('struct S02206d10 { u16 f0;' in t for t in (legacy,src)):
        branch="""unsigned short f0 = self->f0;
        if (f0 == 0x15b6)
            goto case1;
        if (f0 == 0x167e)
            goto case2;
        if (f0 == 0x169e)
            c = 0x1532;"""
        result=body.replace(branch,branch+' else abort();')
    return result,'dispatch-activation' if result!=body else 'original'

if __name__=='__main__':
    ok='switch (id) {case 0x11: case 0x12: run(); break;}'
    check=lambda s:guard_switch(s,'id',{17,18},'abort();')
    assert check(ok)==ok[:-1]+'default: abort();\n}'
    for bad in [ok[:-1],ok.replace('id','slot'),ok.replace('0x12','0x13'),ok.replace('break;',''),
                ok.replace('run();','default: run();'),ok.replace('run();','switch (k) {}'),
                ok.replace('run();','case 32: run();')]:
        assert check(bad)==bad
    print('one complete switch, seven rejected controls')
