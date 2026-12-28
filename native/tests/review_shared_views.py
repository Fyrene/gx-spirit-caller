"""Measure sole-owner ranges and AST views, without inferring gameplay equivalence."""
from pathlib import Path
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import subprocess as sp
import sys,time
from review_triage import opened,obj,ROOT,fam
from review_duel_bank import function_tree,walk

keys=set("""021b1cf0 021ca6f8 021e3dac 021e4ba8 021fdc08 02229b54 02240f88 022465d4
02246a50 022555a4 02267fd4 02269758 02269874 022699a4 02269ba0 0226a928 022768b4
02276bb8 02277e4c 02278780 0228fa1c 02297158 02297d68 0229a414 0229a7e8 0229a98c
022a1e60 022a215c 022a74e0 022aa7b8 022b005c 022b595c 022b95cc 022b9da4 022bb294
022bbcb4 022bc4fc 022bca80""".split())
prefix='data_ov002_022'
ranges={'cd300':'cd31c','cd73c':'cd968','cd968':'cdc68','cdc68':'cdc6c',
        'ce288':'ce950','cf16c':'d0f2c','d016c':'d0f2c','d0f2c':'d11bc','ccfd8':'ccfec'}
out=Path(sys.argv[1])
out.resolve().relative_to(Path('build').resolve())
out.mkdir()
start=time.monotonic()
sizes={}
for t in obj.TARGETS:
    direct=Path('build/direct')/t
    table={}
    for owner in ('duel_storage','records','board_storage'):
        lines=sp.check_output(['nm','-g','--defined-only',direct/(owner+'.o')],text=True)
        for line in lines.splitlines():
            if prefix not in line: continue
            offset,kind,name=line.split()
            if name.startswith(".refptr."): continue
            assert name not in table and kind=='B'
            table[name]=(owner,int(offset,16))
    for k,end in ranges.items():
        owner,base=table[prefix+k]
        size=int(end,16)-int(k,16)
        # d11bc ends at the end of the last fixed field before alignment.
        if k=='d0f2c':
            assert table[prefix+'d1014']==(owner,base+size-424)
            assert table[prefix+'d1410'][1]>=base+size
        else:
            assert table[prefix+end]==(owner,base+size),(k,t)
        if k=='cf16c': assert table[prefix+'d016c']==(owner,base+4096)
        sizes[prefix+k]=size
    sizes[prefix+'d28fc']=264
flags=obj.production_flags()
evidence={r['evidence'] for r in fam.read(ROOT/'eur-review.tsv')
          if r['name'].removeprefix('func_ov002_') in keys and r['status']!='unproven'}
jobs=[(r['name'],Path(r['native']).relative_to('native')) for r,p in opened(evidence)
      if len(p)==2 and r['name'].removeprefix('func_ov002_') in keys]
assert len(jobs)==len(keys),len(jobs)
def check(pair):
    name,unit=pair
    tree=function_tree(unit,name,flags['win64',str(unit)])
    refs=Counter((d['name'],d['type']['qualType']) for n in walk(tree) if n.get('kind')=='DeclRefExpr'
                 and (d:=n['referencedDecl']).get('name') in sizes)
    folder=out/name
    folder.mkdir()
    checks=[]
    for symbol,qual in refs:
        if qual.endswith('[]'):continue
        checks.append(f'_Static_assert(sizeof({symbol})<={sizes[symbol]},"{symbol} extent");')
    source=unit.read_text()
    results=[]
    for t in obj.TARGETS:
        def compile(label,extra):
            return obj.build(folder/unit.name,t,label,folder,source+'\n'+extra,unit.parent,flags[t,str(unit)])
        orig,e=compile('base','')
        assert orig,e
        bounded,e=compile('extent','\n'.join(checks))
        results.append(obj.compare(orig,bounded)[0] if bounded else e)
        if checks and name.endswith('022768b4'):
            bad,e=compile('negative',checks[0].replace('<=','>'))
            assert not bad and 'extent' in e,e
    return name,unit,refs,len(checks),results

errors=[]
with ThreadPoolExecutor(3) as pool,(out/'counts.tsv').open('w') as log:
    for name,unit,refs,n,results in pool.map(check,jobs):
        print(name,unit,n,sum(refs.values()),*results,dict(refs),sep='\t',file=log,flush=True)
        if results!=['equal','equal']:errors.append((name,results))
print(len(jobs),'functions',round(time.monotonic()-start,2),'seconds')
assert not errors,errors
