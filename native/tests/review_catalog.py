"""Compare the production catalogue trace to the five EUR callback words."""
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base, data = overlay(Path(sys.argv[1]).read_bytes(), 2)
symbols = Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
names = {k: int(v, 16) for k, v in re.findall(r'^(\w+) kind:function.*?addr:(0x[\da-f]+)', symbols, re.M)}
names['None'] = 0
enums = Path('pc/effects/effects.h').read_text()
columns = [[names[k] for k in re.findall(r'^    ' + prefix + r'_(\w+),', enums, re.M)]
           for prefix in ('Resolve', 'Fit', 'Activate', 'Start', 'Choose')]
tables = [(0x022c357c, 812), (0x022c08c4, 477), (0x022be1ac, 193), (0x022bf3c4, 224)]
expected = []
for mode, (address, count) in enumerate(tables + tables[:1]):
    for i in range(count):
        row = struct.unpack_from('<6I', data, address - base + 24*i)
        expected.append((mode, row[0], *row))

for path in sys.argv[2:]:
    lines = Path(path).read_text().splitlines()
    if lines.pop() != 'done':
        raise SystemExit(f'{path}: incomplete scan')
    for line, want in zip(lines, expected, strict=True):
        mode, key, card, *ids = map(int, line.split())
        got = (mode, key, card, *(c[i] for c, i in zip(columns, ids, strict=True)))
        if got != want:
            raise SystemExit(f'{path}: {got} != EUR {want}')
    print(path, '327680 queries, 1706 rows + 812 subtype hits, 256 boards, unique nonzero callbacks',
          [len({row[i] for row in expected} - {0}) for i in range(3, 8)])
