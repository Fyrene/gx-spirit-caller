"""Compare life and grave state with the same EUR input route, without shifting frames."""
from pathlib import Path
import sys

def read(path,tag):
    return [tuple(map(int,row.split()[1:])) for row in Path(path).read_text().splitlines()
            if row.startswith(tag+' ') and 44648 <= int(row.split()[1]) <= 44899]

reference = read(sys.argv[1],'life')
def both(tag):
    rows = read(sys.argv[2],tag)
    if len(rows)!=504 or rows[:252]!=rows[252:]:
        raise ValueError((tag,'Linux and Wine traces must agree'))
    return rows[:252]

actual = both('life')
if [row[0] for row in reference] != list(range(44648,44900)):
    raise ValueError('missing EUR frames')
if any(len(row)!=9 for row in reference+actual):
    raise ValueError('incomplete state')
differ = False
for label,columns in [('life',slice(0,3)),('display',slice(3,5)),('animation',slice(5,7)),('grave',slice(7,9))]:
    delta = [(a[0],a[columns],r[columns]) for a,r in zip(actual,reference) if a[columns]!=r[columns]]
    print(label,252-len(delta),'of 252 frames agree, first host/EUR',delta[:1])
    differ |= bool(delta)
states = both('resolve')
returned = next(row[0] for row in states if row[0]>44823 and row[1:4]==(3,2,1))
print('host return to main selection',returned,'last life and grave state',actual[-1])
if differ:
    raise SystemExit(1)
