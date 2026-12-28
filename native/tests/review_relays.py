"""Audit only. Require a live EUR edge and a typed, lossless provider relay."""
from pathlib import Path
import re
from review_inventory import token, exports

ROOT=Path('../config/eur/arm9/overlays/ov002')
SRC=Path('../src/overlay002')
FIT='intfit_{0}(void*card,intside,intslot){{return{0}(card,side,slot);}}'

def flat(s):
    return ''.join(t for t in token.findall(s) if not t.startswith(('/*','//')))

def wrapper(fn,source,legacy):
    expected='#include"../../../src/overlay002/'+fn+'.c"#include"fits.h"'+FIT.format(fn)
    if flat(source)!=expected:
        return False
    return bool(re.search(r'\bint\s+'+fn+r'\s*\(\s*(?:struct\s+)?\w+\s*\*\w+,\s*int\s+\w+,\s*int\s+\w+\)\s*\{',legacy))

def check(fn,source,legacy):
    if len(re.findall(r'\bunused1\b',legacy))!=1 or 'int unused1)' not in legacy:
        return False
    expected=flat(legacy)+'#include"checks.h"intcheck_'+fn+'(void*card,void*context){return'+fn+'(card,context!=0);}'
    return flat(source).replace('(void)unused1;','',1)==expected

class Relays:
    def __init__(self,addr,excluded):
        libs=[exports(Path("build/direct",target,"libgxpc.a")) for target in ("host","win64")]
        self.address={}
        bounds=[]
        for fn,size,start in re.findall(r'^(\w+) kind:function\(arm,size=(0x\w+)\) addr:(0x\w+)',(ROOT/'symbols.txt').read_text(),re.M):
            if fn+'.c' in excluded or addr['overlay002',fn]!=[start]:
                continue
            self.address[fn]=int(start,16)
            bounds.append((int(start,16),int(size,16),fn))
        self.edges={}
        for at,kind,target in re.findall(r'^from:(0x\w+) kind:(load|arm_call) to:(0x\w+) module:overlay\(2\)$',(ROOT/'relocs.txt').read_text(),re.M):
            self.edges.setdefault(int(at,16),set()).add((kind,int(target,16)))
        self.targets={}
        for start,size,name in bounds:
            self.targets[name]={e for at in range(start,start+size,4) for e in self.edges.get(at,())}
        if '#include "fits/fits.h"' not in Path('pc/links/slot_selection.h').read_text():
            raise ValueError('missing fit prototypes')
        self.relays={}
        self.registered=set()
        table=Path('pc/links/slot_selection.c').read_text()
        header=Path('pc/fits/fits.h').read_text()
        for folder,prefix,rule in [('fits','fit_',wrapper),('activate','check_',check)]:
            for path in Path('pc',folder).glob('*.c'):
                fn=path.stem
                if fn not in self.address or not (SRC/path.name).exists():
                    continue
                if not all(lib[fn]==lib[prefix+fn]==1 for lib in libs):
                    continue
                if prefix=='fit_' and 'PcFit fit_'+fn+';' not in header:
                    continue
                if not rule(fn,path.read_text(),(SRC/path.name).read_text()):
                    continue
                self.relays[fn]=prefix+fn
                if table.count('{0x%08x, fit_%s}'%(self.address[fn],fn))==1:
                    self.registered.add(fn)

    def rewrite(self,name,body,params,declarations):
        if not params or name not in self.targets or '#' in body:
            return body,'original'
        pointers={n for t,n in params if '*' in t}
        changes=[]
        for m in token.finditer(body):
            fn=m[0]
            if fn not in self.relays:
                continue
            prefix=body[:m.start()]
            suffix=body[m.end():]
            alias=self.relays[fn]
            if alias.startswith('fit_'):
                if not re.search(r'^#include "(fits/fits|links/slot_selection)\.h"',declarations,re.M):
                    return body,'original'

                if re.match(r'^\s*\(',suffix):
                    edge='arm_call'
                    if not re.match(r'^\(\w+,\s*\w+,\s*\w+\)',suffix):
                        return body,'original'
                    start=m.start()
                else:
                    edge='load'
                    call=re.search(r'\b(Ov002_CountSlotsWhere|Ov002_StartSlotSelection|func_ov002_02257750|func_ov002_0225792c)\(([^();{}]+,\s*)((?:\(int\)|\(void\s*\*\)|\(int\s*\(\*\)\(void\s*\*,\s*int,\s*int\)\))?)$',prefix)
                    if not call or not re.match(r'^\s*\)',suffix):
                        return body,'original'
                    if call[1]=='Ov002_StartSlotSelection' and fn not in self.registered:
                        return body,'original'
                    if call[2].count(',')!=(2 if call[1] in ('Ov002_StartSlotSelection','func_ov002_0225792c') else 1):
                        return body,'original'
                    start=call.start(3)
            else:
                edge='arm_call'
                if ('#include "activate/checks.h"' not in declarations and
                    not re.search(r'extern int '+alias+r'\(void \*\w*, void \*\w*\);',declarations)):
                    return body,'original'
                cast=re.search(r'\(\(int \(\*\)\(struct Ov002Self \*, int\)\)$',prefix)
                if cast and not suffix.startswith(')('):
                    return body,'original'
                args=re.match(r'\((\w+),\s*(\w+)\)',suffix[bool(cast):])
                if not args or not {args[1],args[2]}<=pointers:
                    return body,'original'
                start=cast.start() if cast else m.start()
            if (edge,self.address[fn]) not in self.targets[name]:
                return body,'original'
            changes.append((start,m.end()+int(edge=='arm_call' and alias.startswith('check_') and start<m.start()),alias))
        if not changes:
            return body,'original'
        for a,b,target in reversed(changes):
            body=body[:a]+target+body[b:]
        return body,'relay-abi'
