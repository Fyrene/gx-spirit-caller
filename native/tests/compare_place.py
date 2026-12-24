"""Compare the first card placement to EUR and between the two hosts."""
from pathlib import Path
import sys

def records(path, name):
    return [tuple(map(int, line[len(name):].split()))
            for line in Path(path).read_text().splitlines() if line.startswith(name + " ")]

def both(path):
    rows = records(path, "place")
    if len(rows) != 26 or rows[:13] != rows[13:]:
        raise ValueError((path, "Linux and Wine must agree on all 13 samples"))
    for tick, row in enumerate(rows[:13], 44638):
        if len(row) != 10 or row[0] != tick:
            raise ValueError((path,tick,row))
    return rows[:13]

eur = {r[0]: (*r[1:6],r[12],*r[7:10]) for r in records(sys.argv[1], "queue")}
natural, matched, delayed = map(both, sys.argv[2:])
if natural != delayed:
    raise ValueError("different placement after delayed draw confirmation")
for name,rows in (("matched",matched),("natural",natural)):
    diff = [(r[0],i,eur[r[0]][i],v) for r in rows
            for i,v in enumerate(r[1:]) if v != eur[r[0]][i]]
    print(name,117-len(diff),"of 117 equal. First (tick,field,EUR,host)",diff[:1])
    if diff and name == "matched":
        raise SystemExit(1)
for path in (sys.argv[2],sys.argv[4]):
    if records(path,"sound request") != [(146,-1,0,1)]*2:
        raise ValueError("set effect should request sound once per host")
if natural != matched:
    raise SystemExit(1)
