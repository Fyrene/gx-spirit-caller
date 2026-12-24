"""Validate EUR fit callbacks and adapt two callers without touching DS sources."""
from pathlib import Path
import hashlib,re,struct,sys
from overlay_data import overlay

root=Path('../src/overlay002')
cfg=Path('../config/eur/arm9/overlays/ov002')
rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
base,data=overlay(rom,2)
symbols=(cfg/'symbols.txt').read_text()
addresses={name:int(addr,16) for name,addr in re.findall(r'^(\w+) kind:function\(arm,.*? addr:(0x\w+)',symbols,re.M)}
refs={int(a,16):int(b,16) for a,b in re.findall(r'^from:(0x\w+) kind:load to:(0x\w+) module:overlay\(2\)',(cfg/'relocs.txt').read_text(),re.M)}
supported=('Ov002_FitsSlotDesertSunlight','Ov002_FitsSlotMindHaxorz','Ov002_FitsSlotBlastHeldByATribute')
out=Path('build/slot-abi')
out.mkdir(exist_ok=True)
for fn,tag in zip(supported,('Self','Obj','Self')):
    text=(root/(fn+'.c')).read_text()
    if text.count('int '+fn+'(struct '+tag+' *')!=1: raise ValueError(fn)
    text+='''
int native_'''+fn+'''(void *p,int player,int slot) {
    struct '''+tag+''' q;
    _Static_assert(sizeof(q)==4,"EUR slot projection");
    __builtin_memcpy(&q,p,sizeof q);
    return '''+fn+'''(&q,player,slot);
}
'''
    (out/(fn+'.c')).write_text(text)
total=0
with Path('build/fit-tables.bin').open('wb') as f:
    for addr,n in [(0x22c357c,812),(0x22c08c4,477),(0x22be1ac,193),(0x22bf3c4,224)]:
        src=(root/f'data_ov002_{addr:08x}.c').read_text()
        rows=re.findall(r'^\s*\{\s*(0x[\da-fA-F]+|\d+),\s*\w+,\s*(\w+),',src,re.M)
        if len(rows)!=n: raise ValueError((hex(addr),len(rows)))
        table=data[addr-base:addr-base+24*n]
        prev=-1
        for i,(card,fn) in enumerate(rows):
            key,_,fit=struct.unpack_from('<3I',table,i*24)
            if int(card,0)!=key or key<=prev or fit!=refs.get(addr+i*24+8,0) or fit!=(addresses[fn] if fn!='0' else 0):
                raise ValueError((card,fn,hex(fit)))
            prev=key
            total+=bool(fit)
        f.write(table)
print('1706 effect rows,',total,'slot callback relocations checked')
with Path('build/fit-bindings.h').open('w') as f:
    for fn in (*supported,'func_ov002_021ec094'):
        print(f'#define ADDR_{fn} {addresses[fn]:#x}u',file=f)
for name in ('func_ov002_0225764c','Ov002_CountFittingSlotsOf'):
    source=(root/(name+'.c')).read_text()
    # Keep the entire gate and counting loops. Only the function-pointer
    # projection and the query argument change across the ABI.
    if name.startswith('func_'):
        begin=source.index('struct obj {')
        end=source.index('struct ce288 {')
        source=source[:begin]+source[end:]
        old_type,field='struct obj','f8'
    else:
        begin=source.index('typedef struct Handler {')
        end=source.index('} Handler;')+len('} Handler;')
        source=source[:begin]+source[end:]
        old_type,field='Handler','fn'
    for old,new in (
        ('extern '+old_type+' *func_ov002_02257464(int);','#include "fit_handler.h"'),
        (old_type+' *','const NativeFit *'),
        ('func_ov002_02257464(', 'native_fit_handler('),
        (name+'(int ',name+'(void *'),
    ):
        if source.count(old)!=1: raise ValueError((name,old))
        source=source.replace(old,new)
    if source.count('->'+field)!=2: raise ValueError(name)
    source=source.replace('->'+field,'->fitsSlot')
    (out/(name+'.c')).write_text(source)
# This third caller views the function at byte eight as a 32-bit integer.
# Keep the gate and return values intact, giving it the same typed accessor.
name='Ov002_EffectFitsSlot'
source=(root/(name+'.c')).read_text()
for old,new in [
    ('extern int *func_ov002_02257464(int a);','#include "fit_handler.h"'),
    ('Ov002_EffectFitsSlot(int a0','Ov002_EffectFitsSlot(void *a0'),
    ('int *p = func_ov002_02257464(a0);','const NativeFit *p = native_fit_handler(a0);'),
    ('p[2] != 0','p->fitsSlot != 0'),
    ('((int (*)(int, int, int))p[2])','p->fitsSlot')]:
    if source.count(old)!=1: raise ValueError(old)
    source=source.replace(old,new)
(out/(name+'.c')).write_text(source)

# Complete units in the transitive immunity family. Only these two have
# address-narrowing expressions. Stop if either upstream spelling changes.
for name,edits in [
    ('Ov002_GetSpellImmunityMask', [('slot + (unsigned int)p','p + slot')]),
    ('Ov002_AiRepliesWithCollectedPower',[
        ('Ov002_CountFittingSlotsOf(int a,','Ov002_CountFittingSlotsOf(void *a,'),
        ('Ov002_CountFittingSlotsOf((int)self,','Ov002_CountFittingSlotsOf(self,')])]:
    text=(root/(name+'.c')).read_text()
    for before,after in edits:
        if text.count(before)!=1: raise ValueError((name,before))
        text=text.replace(before,after)
    (out/(name+'.c')).write_text(text)

# Reject ambiguous conversions. Only remove the narrowing cast when its
# operand is the pointer parameter of the exported resolver itself.
converted=[]
for p in sorted(root.glob('*.c')):
    text=p.read_text()
    target='func_ov002_0225764c'
    if target not in text: continue
    proto=r'extern int\s+'+target+r'\(int(?:\s+\w+)?\s*,\s*int(?:\s+\w+)?\s*,\s*int(?:\s+\w+)?\s*\);'
    decl=re.findall(proto,text)
    if len(decl)!=1:continue
    arg=re.search(r'\bint\s+'+p.stem+r'\(\s*(?:struct\s+\w+|\w+)\s*\*\s*(\w+)\s*\)',text)
    if not arg:continue
    var=arg[1]
    expr=target+r'\(\s*\(int\)\s*'+var+r'\s*,'
    if not re.search(expr,text):continue
    s=text.replace(decl[0],'extern int '+target+'(void *,int,int);')
    s=re.sub(expr,target+'('+var+',',s)
    if p.stem=='func_ov002_02215344':
        s=s.replace('021d5a08(int arg0','021d5a08(void *arg0').replace('021d5a08((int)arg0','021d5a08(arg0')
    if (out/p.name).exists() and p.stem in supported: raise ValueError(p)
    (out/p.name).write_text(s.replace('"ov002_core.h"','"../../../src/overlay002/ov002_core.h"'))
    converted.append(p.stem)
print('typed gate callers',len(converted))
for name in ('func_ov002_02215344','func_ov002_02221a38'):
    if name not in converted:raise ValueError(name)
# The EUR 4-byte return-only hook accepts an entry address from both queues.
hook=Path('../libs/nitro/func_ov002_0229cd40.legacy.c').read_text()
if hook.count('int unused0')!=1:raise ValueError('command hook')
Path('build/command_hook.c').write_text(hook.replace('int unused0','void *unused0'))

# An isolated test-only view. Preserve all keys and verify the original
# relocation of each selected callback before constructing a host entry.
table=(root/'data/data_ov002_022cad34.c').read_text()
rows=re.findall(r'\{ (0x[0-9a-f]+), (\w+) \}',table)
if len(rows)!=391: raise ValueError(len(rows))
with Path('build/test-card-list.inc').open('w') as f:
    for i,(key,fn) in enumerate(rows):
        addr=0x022cad34+8*i
        if struct.unpack_from('<I',data,addr-base)[0]!=int(key,16):
            raise ValueError((key,fn))
        if fn in ('Ov002_ListCardsForBigEye','func_ov002_022483ac'):
            if refs[addr+4]!=addresses[fn]:raise ValueError((key,fn))
        else:
            fn='NULL'
        print('{'+key+','+fn+'},',file=f)

import duel_selection
targets=duel_selection.discover(root,base,data)
Path('build/selection-targets.txt').write_text('\n'.join(targets))
Path('build/selection-dispatch.c').write_text(duel_selection.dispatcher(targets))
tested=['Ov002_EffectFitsSlot','func_ov002_0225764c']
if not set(tested)<=set(targets): raise ValueError('missing test predicates')
Path('build/selection-pair.c').write_text(duel_selection.dispatcher(tested))
