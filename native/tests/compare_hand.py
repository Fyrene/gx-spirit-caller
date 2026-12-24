"""Compare main-phase actions from independent EUR and paired host logs."""
import sys
from pathlib import Path

def read(path, tag):
    return [tuple(map(int, line[len(tag):].split()))
            for line in Path(path).read_text().splitlines() if line.startswith(tag)]

def pair(path):
    rows = read(path, "hand action ")
    count = len(rows) // 2
    if count not in (156,168) or rows[:count] != rows[count:]:
        raise ValueError((path, "expected Linux and Wine to agree on all action records"))
    for tick, row in enumerate(rows[:count], 44483):
        if len(row) != 11 or row[0] != tick:
            raise ValueError((path, tick, row))
    return rows[:count]

eur = {r[0]: r for r in read(sys.argv[1], "action ")}
natural, matched, delayed = map(pair, sys.argv[2:])
if delayed != natural:
    raise ValueError("delayed confirmation changed action sequence relative to selection")
for label, rows in (("matched", matched), ("natural", natural)):
    diff = [(r[0], i, eur[r[0]][i], value) for r in rows
            for i, value in enumerate(r[1:], 1) if value != eur[r[0]][i]]
    print(label, 10*len(rows)-len(diff), "of", 10*len(rows), "equal. First difference", diff[:1], "last", rows[-1])
    if diff and label == "matched":
        raise SystemExit(1)
    if any(i not in (3,4,5) for _,i,_,_ in diff):
        raise ValueError("unexpected difference outside card, copy and action")
if natural != matched:
    raise SystemExit(1)
