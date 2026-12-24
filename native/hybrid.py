"""Compiler driver for the comparison only. Never write into either source tree."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
import csv,subprocess,sys,eur_alias
import hashlib,os,shutil
from types import SimpleNamespace
from audit_cache import Batch

root=Path(__file__).resolve().parent
def table(name):
    with (root/'build/comparison'/name).open() as f:
        return list(csv.DictReader(f,delimiter='\t'))
units={row['old']:row for row in table('units.tsv')}
aliases=eur_alias.aliases(table('eur.tsv'))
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
# For the two island builds every C argument is a separate translation
# unit. Retain command order for the linker and never cache the link.
cached=os.getenv('GX_CC_CACHE')=='1'
dest=dest/'cache'
dest.mkdir(exist_ok=True)
build=Batch(SimpleNamespace(out=dest,zig=shutil.which(cc[0]),j=3,parallel_targets=2))
sources=list(dict.fromkeys(p for p in flags if p.endswith('.c')))
unknown=set(flags)-set(options)-set(sources)-{'-pie'}
if any(not p.startswith('-l') and not p.endswith(('.obj','.a')) for p in unknown):
    raise SystemExit(f'unclassified compiler arguments: {unknown}')
def compile_unit(path):
    src=Path(path)
    definitions=[]
    status='native'
    if path.startswith('../src/'):
        row=units[path[3:]]
        current=root.parent/row['new']
        kind=row['classification']
        if kind in ('renamed','identical') or current.name=='SysWork_GetWeekday.c':
            src=current
            definitions=eur_alias.definitions(src.read_text(),aliases)
            status='upstream-'+kind
        else:
            status='stable-'+kind
    obj=dest/(hashlib.sha256(path.encode()).hexdigest()+'.obj')
    result=build.compile(cc+options+definitions,src,obj,reuse=cached)
    obj.with_suffix('.log').write_text(result.stdout)
    if result.returncode:
        raise SystemExit(f'{src} failed, see {obj.with_suffix(".log")}')
    return str(obj),status

with ThreadPoolExecutor(max_workers=build.jobs) as pool:
    chosen=dict(zip(sources,pool.map(compile_unit,sources)))
with (dest/'provenance.tsv').open('w') as f:
    print('old','new','result',sep='\t',file=f)
    for path,(obj,status) in chosen.items():
        print(path,units.get(path[3:],{}).get('new',path),status,sep='\t',file=f)
print(target,Counter(status for obj,status in chosen.values()),flush=True)
result=subprocess.call([chosen[p][0] if p in chosen else p for p in args])
if not result and target.endswith(".exe"):
    from pe_time import finish
    finish(target)
build.report()
raise SystemExit(result)
