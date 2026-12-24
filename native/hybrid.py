"""Compiler driver for the comparison only. Never write into either source tree."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
import csv,re,subprocess,sys

root=Path(__file__).resolve().parent
def table(name):
    with (root/'build/comparison'/name).open() as f:
        return list(csv.DictReader(f,delimiter='\t'))
units={row['old']:row for row in table('units.tsv')}
aliases={row['new']:row['old'] for row in table('eur.tsv') if row['new']!=row['old']}
args=sys.argv[1:]
target=args[args.index('-o')+1]
if target.endswith('.exe'):
    cc=args[:4]
else:
    cc=args[:1]
flags=args[len(cc):args.index('-o')]
options=[s for s in flags if s.startswith(('-D','-O','-I','-W','-f','-std','-g'))]
dest=Path(target+'-comparison')
dest.mkdir(exist_ok=True)
def compile_unit(path):
    row=units[path[3:]]
    status=row['classification']
    src=root.parent/row['new']
    if status not in ('renamed','identical') and src.name!='SysWork_GetWeekday.c':
        return path,'stable-'+status
    words=set(re.findall(r'\b[A-Za-z_]\w*\b',src.read_text()))
    definitions=['-D'+n+'='+aliases[n] for n in sorted(words & aliases.keys()) if aliases[n].isidentifier()]
    obj=dest/(row['new'].replace('/','_')+'.obj')
    with obj.with_suffix('.log').open('w') as f:
        result=subprocess.run(cc+options+definitions+['-c',str(src),'-o',str(obj)],stdout=f,stderr=f)
    if result.returncode: raise SystemExit(f'{src} failed, see {f.name}')
    return str(obj),'upstream-'+status
inputs=[p for p in flags if p.startswith('../src/') and p.endswith('.c')]
with ThreadPoolExecutor(max_workers=4) as pool:
    chosen=dict(zip(inputs,pool.map(compile_unit,inputs)))
with (dest/'provenance.tsv').open('w') as f:
    print('old','new','result',sep='\t',file=f)
    for path,(obj,status) in chosen.items():
        print(path,units[path[3:]]['new'],status,sep='\t',file=f)
print(target,Counter(status for obj,status in chosen.values()),flush=True)
raise SystemExit(subprocess.call([chosen[p][0] if p in chosen else p for p in args]))
