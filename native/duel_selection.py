"""EUR request kinds 8 and 10 store a filter address in the same 32-bit field.
Keep that key for deferred requests. Resolve it to a host function for direct calls.
"""
import re
from pathlib import Path
from struct import unpack_from

cfg=Path('../config/eur/arm9/overlays/ov002')
symbols={n:(int(a,16),int(sz,16)) for n,sz,a in re.findall(
    r'^(\w+) kind:function\(arm,size=(0x\w+)\) addr:(0x\w+)',(cfg/'symbols.txt').read_text(),re.M)}
loads={int(a,16):int(b,16) for a,b in re.findall(
    r'^from:(0x\w+) kind:load to:(0x\w+) module:overlay\(2\)',(cfg/'relocs.txt').read_text(),re.M)}
requests=r'(?:Ov002_StartSlotSelection|func_ov002_022593a8)'
calls=re.compile(r'(\b'+requests+r'\([^;\n]+,\s*)(?:\(int\))?((?:func_ov002_|Ov002_)\w+)\);')
dynamic={'func_ov002_0222e404','func_ov002_02240f88','func_ov002_021f52f0'}
assignment=re.compile(r'\bcallback\s*=\s*(?:\(int\))?((?:func_ov002_|Ov002_)\w+);')

def discover(root,base,data):
    targets=set()
    count=0
    for p in sorted(root.glob('*.c')):
        src=p.read_text()
        refs=[m[2] for m in calls.finditer(src)]
        if p.stem in dynamic:refs+=assignment.findall(src)
        if not refs:continue
        start,size=symbols[p.stem.split('.')[0]]
        for fn in refs:
            addr=symbols[fn][0]
            if not any(start<=pos<start+size and dst==addr and unpack_from('<I',data,pos-base)[0]==addr
                       for pos,dst in loads.items()):
                raise ValueError((p,fn,'no EUR relocation in caller'))
            targets.add(fn)
            count+=1
    print('verified selection loads',count,'distinct predicates',len(targets))
    return sorted(targets)

def dispatcher(targets):
    head='#include <stdlib.h>\ntypedef int (*DuelFilter)(void *,int,int);\n'
    for fn in targets:head+=f'extern int filter_{fn}(void *,int,int);\n'
    head+='DuelFilter duel_filter(int key) {\n    switch(key) {\n'
    for fn in targets:head+=f'    case {symbols[fn][0]:#x}: return filter_{fn};\n'
    return head+'    default: abort();\n    }\n}\n'

def adapt(p,s,targets):
    name=p.stem
    if name in targets:
        if name=='func_ov002_02240ee4':
            s=s.replace('(int a, int b, int c)','(void *a, int b, int c)')
        # Generate in the defining translation unit, so that the compiler
        # checks the exact conversion from void* to its local context type.
        sig=re.search(r'^(?:int|s32) '+name+r'\(([^)]+)\)\s*\{',s,re.M)
        if not sig or '*' not in sig[1].split(',')[0] or sig[1].count(',')!=2:raise ValueError(name)
        s+=f'\nint filter_{name}(void *ctx,int side,int slot) {{ return {name}(ctx,side,slot); }}\n'
    if name in ('Ov002_StartSlotSelection','func_ov002_022593a8'):
        s=re.sub(r'extern void func_ov002_0228fa1c\([^;]+;',
                 'typedef int (*DuelFilter)(void *,int,int);\nextern DuelFilter duel_filter(int);\nextern void func_ov002_0228fa1c(int,int,DuelFilter);',s)
        s=s.replace('0228fa1c(arg0, arg1, arg2);','0228fa1c(arg0, arg1, duel_filter(arg2));')
        s=s.replace('0228fa1c(a, b, c);','0228fa1c(a, b, duel_filter(c));')
        return s
    if not re.search(requests+r'\(',s):return s
    s=re.sub(r'extern void func_ov002_022593a8\([^;]+;', 'extern void func_ov002_022593a8(int,int,int);',s)
    s=calls.sub(lambda m:m[1]+hex(symbols[m[2]][0])+');',s)
    if name in dynamic:
        s=s.replace('int (*callback)();','int callback;')
        s=assignment.sub(lambda m:'callback = '+hex(symbols[m[1]][0])+';',s)
        s=s.replace('(int)callback','callback')
        if 'Ov002_CountSlotsWhere(' in s:
            s=re.sub(r'extern int Ov002_CountSlotsWhere\([^;]+;',
                     'typedef int (*DuelFilter)(void *,int,int);\nextern DuelFilter duel_filter(int);\nextern int Ov002_CountSlotsWhere(void *,DuelFilter);',s)
            s=re.sub(r'Ov002_CountSlotsWhere\(self,\s*callback\)', 'Ov002_CountSlotsWhere(self,duel_filter(callback))',s)
    return s
