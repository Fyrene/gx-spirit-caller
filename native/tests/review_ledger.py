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
                         'query','cards','heap','dispatch','pool','messages','moves','animation','clear','reply-rows','ai-rows','summon-rows','grave-owner','paired-rows','hand-rows','list-domain','attack-gate','move-single','ai-score','ai-bank','move-prefix','immunity','action-queue','target-words','last-will','recipe-storage','card-panel','track-memory','residency','glyphs','text-layout','font-state','spirit-filter','script-pools','hand-filter','copy-list','script-open','trap-keys','script-state','display','machine','limits','filters','backup','life'},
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

# Keep the differential gate fixture independent of the native implementation.
original = (root/'src/overlay002/Ov002_PassesAttackRestrictions.c').read_text().rstrip()
frozen = (root/'native/tests/review_gates_eur.c').read_text().split('\n',3)
if (frozen[1:3]!=['#define Ov002_PassesAttackRestrictions eur_attack_gate',
                  '#define Ov002_ComputeCardStats eur_compute']
        or original.count('17c+off)<count)')!=1
        or frozen[3].rstrip()!=original.replace('17c+off)<count)','17c+off)<(u32)count)')):
    raise ValueError('EUR attack gate fixture changed')
