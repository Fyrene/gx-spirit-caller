"""Audit symbols in two already-built archives. No ROM and no build-time generation."""
from collections import Counter
import csv
from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
build = Path(sys.argv[1]) if len(sys.argv) > 1 else root / 'native/build/direct'
pattern = re.compile(r'^((?:Sound_|Snd_|SND_|SNDi_|NNS_Snd|Seq)\w+) kind:function.* addr:(0x[0-9a-f]+)', re.M)
expected = Counter((p.parent.name, address, name)
                   for p in (root / 'config/eur/arm9').rglob('symbols.txt')
                   for name, address in pattern.findall(p.read_text()))
with (root / 'docs/batches/audio-eur.tsv').open() as file:
    rows = list(csv.DictReader(file, delimiter='\t'))
observed = Counter((r['segment'], r['adresse'], r['symbole']) for r in rows)
if expected != observed or len(observed) != 305 or len(rows) != len(observed):
    raise ValueError(('inventory', expected-observed, observed-expected))
names = {r['symbole'] for r in rows}
exports = {r['symbole'] for r in rows if r['exporté'] == 'oui'}
for row in rows:
    if not all(row.values()) or row['état'] not in {'C amont','adapté','natif','hors solo','restant'}:
        raise ValueError(row)
    if row['état'] == 'C amont' and not (root / row['implémentation']).is_file():
        raise ValueError(row)
for target in ['host', 'win64']:
    archive = build / target / 'libgxpc.a'
    text = subprocess.check_output(['nm', '-g', str(archive)], text=True)
    defined = Counter(re.findall(r' T (\w+)$',text,re.M))
    refs = set(re.findall(r' U (\w+)$',text,re.M)) & names
    if defined.keys() & names != exports or refs - exports or any(defined[s] != 1 for s in exports):
        raise ValueError((target, exports-defined.keys(), (defined.keys() & names)-exports, refs-exports))
    print(target, len(exports), 'exports,', len(refs), 'referenced names, no missing provider')
print('EUR',len(rows),Counter(row['état'] for row in rows))
