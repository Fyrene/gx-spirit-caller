"""Strict comparison from the end of draw through the first main selection."""
import sys
from pathlib import Path

def rows(path, tag):
    return [list(map(int,line[len(tag)+1:].split())) for line in Path(path).read_text().splitlines()
            if line.startswith(tag+" ")]

main = sys.argv[1:2] == ["--main"]
if main:
    sys.argv.pop(1)
count, start = (43,44440) if main else (55,44385)
tag = "main phase" if main else "standby phase"

def both(path):
    data = rows(path, tag)
    if len(data) != count*2 or data[:count] != data[count:]:
        raise ValueError((path,"need identical Linux and Wine records for the full phase"))
    for i, row in enumerate(data[:count], 1):
        if len(row) != 18 or row[0] != i:
            raise ValueError((path,i,row))
    if main:
        if data[42][-3:] != [3,2,1]:
            raise ValueError("missing main selection")
    elif data[41][-2:] != [6,1] or data[42][-2:] != [67,0] or data[54][-3] != 3:
        raise ValueError("unexpected standby cursor or phase boundary")
    return [row[1:15] for row in data[:count]]

if len(sys.argv) != 6:
    raise SystemExit("expected core-eur queue-eur standby-natural standby-matched standby-delayed")
core = {r[0]:r[1:] for r in rows(sys.argv[1],"core")}
queue = {r[0]:r[1:] for r in rows(sys.argv[2],"queue")}
natural, matched, delayed = map(both, sys.argv[3:])
if natural != matched or natural != delayed:
    raise ValueError("phase state changed with seed or confirmation delay")
if not all(t in core for t in ((44440,44441,44481) if main else (44385,44386,44426,44439))):
    raise ValueError("incomplete core capture")
errors = {"core":[], "command":[], "banner":[]}
for tick, state in enumerate(natural,start):
    if tick in core:
        last = core[tick]
    q = queue[tick]
    for name,a,b in (("core",last,state[5:]),("command",q[:2]+[q[4]],state[:3]),
                     ("banner",q[9:11],state[3:5])):
        if a != b:
            errors[name].append((tick,a,b))
for name,diff in errors.items():
    print(tag,name,count-len(diff),"of",count,"records equal. First (tick,EUR,host)",diff[:1])
if any(errors.values()):
    raise SystemExit(1)
