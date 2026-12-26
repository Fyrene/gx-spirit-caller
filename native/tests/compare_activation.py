"""Observe the EUR queue, field state and message independently, without retiming."""
import sys
from pathlib import Path

def read(path, tag):
    return [tuple(map(int, row.split()[1:])) for row in Path(path).read_text().splitlines()
            if row.startswith(tag + ' ') and 44653 <= int(row.split()[1]) <= 44735]

def paired(tag):
    rows = read(sys.argv[2], tag)
    if len(rows) != 166 or rows[:83] != rows[83:]:
        raise ValueError((tag, 'expected identical Linux and Wine records'))
    return rows[:83]

eur = read(sys.argv[1], 'queue')
if [row[0] for row in eur] != list(range(44653,44736)):
    raise ValueError('incomplete EUR capture')
place, field = paired('place'), paired('field')
differences = []
for name, actual, expected in [
    ('field', field, [(r[0],r[10],r[11]) for r in eur]),
    ('queue', [r[:6] for r in place], [r[:6] for r in eur]),
    ('message', [(r[0],*r[7:]) for r in place], [(r[0],*r[7:10]) for r in eur])]:
    diff = [(a,b) for a,b in zip(actual,expected) if a != b]
    print(name,83-len(diff),'of 83 frames agree, first host/EUR',diff[:1])
    differences.extend(diff)
if differences:
    raise SystemExit(1)
