"""Object-level reachability from verified EUR entries. Includes untaken branches."""
import csv,json,subprocess,sys
from pathlib import Path
from collections import defaultdict,Counter,deque

base=Path('build/shared34')
closure=base/'closure'
def load(path):
    return json.loads(path.read_text())
def rows(path):
    with path.open() as f:return list(csv.DictReader(f,delimiter='\t'))
objects={base/(Path(k.replace('/','_')).stem+'.obj'):k for k,r in load(base/'units.json').items() if r['compiled']}
objects.update({base/f'support_{i}.obj':k for i,k in enumerate(load(base/'summary.json')['support'])})
objects.update({Path(r['obj']):k for k,r in load(closure/'units.json').items() if r.get('included')})
defs=defaultdict(set)
imports=defaultdict(set)
paths=list(objects)
for i in range(0,len(paths),180):
    for line in subprocess.check_output(['nm','-A','-g','-P',*paths[i:i+180]],text=True).splitlines():
        path,sym,kind,*_=line.split()
        if sym.startswith(('.refptr.','__real@','__xmm@')): continue
        unit=objects[Path(path[:-1])]
        if kind=='U':imports[unit].add(sym)
        elif kind in 'TDRBCS':defs[sym].add(unit)
remaining={r['symbol']:r['category'] for r in rows(closure/'remaining.tsv')}
def family(c):
    if c in ('unassigned EUR data','assembly data'):return 'data'
    if c.startswith('compile '):return 'compile'
    return c
print('All imports',len(remaining),Counter(map(family,remaining.values())))
def reach(root):
    pending=deque([(root,())])
    seen=set()
    missing={}
    while pending:
        symbol,path=pending.popleft()
        if not defs[symbol]:
            missing.setdefault(symbol,path)
            continue
        if len(defs[symbol])!=1:raise ValueError((symbol,defs[symbol]))
        unit,=defs[symbol]
        if unit in seen: continue
        seen.add(unit)
        pending.extend((s,path+(symbol,)) for s in sorted(imports[unit]))
    return seen,missing
for root in sys.argv[1:] or ['func_ov002_0229a7e8','func_ov002_021ae89c','func_ov002_0229a98c']:
    if not root.isidentifier() or root not in defs:raise ValueError(root)
    units,missing=reach(root)
    kind=lambda s:remaining.get(s,'outside inventory')
    with (closure/(root+'.tsv')).open('w') as f:
        print('symbol','category','shortest object path',sep='\t',file=f)
        for symbol,p in sorted(missing.items()):
            print(symbol,kind(symbol),' -> '.join(p),sep='\t',file=f)
    print(root,len(units),'units',len(missing),'missing',Counter(family(kind(s)) for s in missing))
