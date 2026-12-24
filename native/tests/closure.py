"""Reconcile each COFF probe with the initial imports and the actual linker logs."""
from pathlib import Path
import csv
import json
import re

base=Path("build/duel-win64")
def read(path):
    with path.open() as f:
        return list(csv.DictReader(f,delimiter="\t"))

initial={r['symbol'] for r in read(base/'imports.tsv')}
for name in ('closure','closure-platform'):
    path=base/name
    summary=json.loads((path/'summary.json').read_text())
    owners=read(path/'owners.tsv')
    assert any(r['symbol']=='func_020216b0' and r['unit']=='src/main/func_020216b0.c'
               and int(r['incoming'])>=7 for r in owners)
    assert any(r['symbol']=='func_ov002_0229cdb8' and r['module']=='overlay(2)' for r in owners)
    remaining=initial
    for n,row in enumerate(summary['rounds'],1):
        log=(path/f'link-{n}.log').read_text()
        current=set(re.findall(r'undefined symbol: (\S+)',log))
        assert 'duplicate symbol:' not in log
        assert len(remaining-current)==row['resolved'] and len(current-remaining)==row['new']
        remaining=current
    resolved={r['symbol'] for r in read(path/'resolved.tsv') if r['initial']=='1'}
    assert resolved==initial-remaining and len(resolved)==summary['initial_resolved']
    assert not resolved.intersection(('memcpy','memset','strcpy','sprintf'))
    blockers={r['symbol']:r['category'] for r in read(path/'remaining.tsv')}
    assert set(blockers)==remaining and 'candidate' not in blockers.values()
    if name=='closure-platform':
        assert blockers['Task_Invoke']=='existing host export to review'
    assert any(r['symbol']=='func_0202b100' and r['argument']=='return'
               and r['defined']=='pointer' for r in read(path/'abi.tsv'))
    print(name,len(summary['rounds']),'links,',len(resolved),'original imports resolved,',len(remaining),'remaining')
