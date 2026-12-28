"""Report actual direct callers, including declarations from included sources."""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import shlex
import subprocess as sp
from review_triage import fam, held, ROOT
import review_objects as obj

symbol='Ov002_GetTargetSlot'
skip={Path(n).stem for n in obj.EXCLUDED}
skip.update(Path(r['native']).stem for r in fam.read(ROOT/'eur-review.tsv') if r['status']=='unproven' and held(r))
skip.update(r['name'] for r in fam.read(ROOT/'eur-review.tsv') if r['status']=='unproven' and held(r))

def imports(target):
    folder=Path('build/direct')/target
    rows=sp.check_output(['nm','-A','-u',folder/'libgxpc.a'],text=True).splitlines()
    names=[Path(line.split(':')[-2]).stem for line in rows if line.endswith(' U '+symbol)]
    assert len(set(names))==len(names)
    return set(names)

def check(unit):
    args=shlex.split(os.environ['WINCC'])+flags['win64',unit]+['-fsyntax-only','-Xclang',
          '-ast-dump=json','-Xclang','-ast-dump-filter='+symbol,unit]
    driver=sp.run(args+['-###'],capture_output=True,text=True)
    (frontend,)=[shlex.split(line) for line in driver.stderr.splitlines() if '"-cc1"' in line]
    assert frontend[1]=='-cc1' and frontend[-1]==unit and '-o' not in frontend
    ast=sp.check_output(frontend,text=True).strip()
    types=set()
    while ast:
        tree,n=json.JSONDecoder().raw_decode(ast)
        ast=ast[n:].lstrip()
        if tree.get('kind')=='FunctionDecl' and tree['name']==symbol:
            types.add(tree['type']['qualType'].split(' (')[0])
    assert len(types)==1,(unit,types)
    return types.pop()

if __name__=='__main__':
    names=imports('host')
    assert names==imports('win64')
    print(len(names),'importers on each platform;',len(names & skip),'held out')
    flags=obj.production_flags()
    units=[u for target,u in flags if target=='win64' and Path(u).stem in names-skip]
    assert len(units)==len(names-skip)==len({Path(u).stem for u in units})
    with ThreadPoolExecutor(3) as pool:
        for i in range(0,len(units),44):
            batch=sorted(units)[i:i+44]
            results=list(pool.map(check,batch))
            print(len(batch),Counter(results))
            for u,r in zip(batch,results):
                if r not in ('u16','unsigned short'):
                    print(u,r)
