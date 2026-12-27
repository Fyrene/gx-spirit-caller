"""Audit the fixed EUR population against the two native archives."""
from collections import Counter
import csv
from hashlib import sha256
from pathlib import Path
import sys
from review_inventory import exports

root = Path(__file__).resolve().parents[2]
ledger = root / 'docs/batches/eur-review.tsv'
rows = list(csv.DictReader(ledger.open(), delimiter='\t'))
fingerprint = sha256(''.join('\t'.join(line.split('\t')[:5])+'\n'
                             for line in ledger.read_text().splitlines()).encode())
if fingerprint.hexdigest() != 'cc9a948b41ccad57126c0d4a344eca5eb2a9ca84e0e5c0897f95b333651761a0':
    raise ValueError("review population changed")
if len(set(r['name'] for r in rows)) != 1627:
    raise ValueError("duplicate or missing function")
libs = [exports(Path(sys.argv[1])/t/'libgxpc.a') for t in ('host','win64')]
allowed = {'restored': {'original','video','fx','activation','banks','animation','window-reset','resident-glyph'},
           'justified': {'records','duel','end','video','fx','script','slots','rewards',
                         'catalog','map','walk','activation','banks','sprites','texture',
                         'query','cards','heap','dispatch','pool','messages','moves','animation','clear','move-single','ai-score','ai-bank','move-prefix','immunity','action-queue','target-words','last-will','recipe-storage','card-panel','track-memory','residency','glyphs','text-layout','font-state','spirit-filter','script-pools','hand-filter','copy-list','script-open','trap-keys','script-state','display','machine','limits','filters','backup','life'},
           'unproven': {'pending','excluded','clock'}}
proofs = list(csv.DictReader((ledger.parent/'eur-machine.tsv').open(), delimiter='\t'))
for r, proof in zip(rows, proofs, strict=True):
    if (r['module'], r['name']) != (proof['module'], proof['name']):
        raise ValueError(proof)
    if (r['evidence']=='machine') != (proof['comparison']=='equal/equal'):
        raise ValueError(proof)
    if r['evidence'] not in allowed[r['status']]:
        raise ValueError(r)
    if not all((root/r[p]).is_file() for p in ('native','eur')):
        raise FileNotFoundError(r)
    if not all(lib[r['name']] == 1 for lib in libs):
        raise ValueError(f"export count: {r['name']}")
triage = list(csv.DictReader((ledger.parent/'eur-diagnostics.tsv').open(), delimiter='\t'))
keys = ('module','address','name')
expected = [tuple(proof[k] for k in keys) for row, proof in zip(rows,proofs,strict=True)
            if row['evidence']=='pending']
if [tuple(r[k] for k in keys) for r in triage]!=expected:
    raise ValueError('missing or stale diagnostic addresses')
for cohort in ('reviewed','unproven','other',None):
    print(cohort or 'total', dict(Counter(r['status'] for r in rows
                                           if not cohort or cohort == r['cohort'])))
print('evidence', dict(Counter(r['evidence'] for r in rows)))
