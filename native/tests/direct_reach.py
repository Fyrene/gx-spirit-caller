"""Audit direct C archives only. Archives supply names, never proof of compatible ABI."""
from collections import defaultdict, deque, Counter
from pathlib import Path
import sys
import subprocess

def audit(archive,root):
    providers = defaultdict(set)
    imports = defaultdict(set)
    for line in subprocess.check_output(['nm','-A','-g','-P',archive],text=True).splitlines():
        prefix,name,kind,*_ = line.split()
        if name.startswith(('.refptr.', '__real@', '__xmm@')): continue
        unit = prefix.rsplit('[',1)[-1].removesuffix(']:')
        if kind == 'U': imports[unit].add(name)
        if kind in ('T','D','B','R','S'): providers[name].add(unit)
    if len(providers[root])!=1: raise ValueError((archive,root,providers[root]))
    pending = deque([(root,())])
    paths = {}
    seen = set()
    while pending:
        name, chain = pending.popleft()
        if len(providers[name]) != 1:
            paths.setdefault(name,chain)
            continue
        unit, = providers[name]
        if unit not in seen:
            seen.add(unit)
            pending.extend((sym,chain+(unit,)) for sym in sorted(imports[unit]))
    def family(name):
        if providers[name]: return 'ambiguous'
        if name.startswith(('data_', 'gShared', 'gKeys','gSave','gManual','gSinCos')): return 'storage'
        if name.startswith(('func_ov002_', 'Ov002_')): return 'duel'
        if name.startswith(('G3','GX','G2','NNS_', 'TP_', 'MI_')): return 'SDK'
        if name.startswith(('__','mem','snprintf','abort','fprintf','fwrite','stderr','strlen')): return 'runtime'
        return 'other'
    print(archive,root,len(seen),'members',len(paths),'unresolved',dict(Counter(map(family,paths))))
    if '--list' in sys.argv:
        for name in sorted(paths): print(family(name),name,' <- '.join(reversed(paths[name])),sep='\t')
    return paths

if __name__=='__main__':
    for path in sys.argv[1:]:
        if path!='--list': audit(Path(path),'func_ov002_0229a98c')
