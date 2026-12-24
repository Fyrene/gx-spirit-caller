"""Strict comparison from the end of draw to the entry of main phase one."""
import sys
from pathlib import Path

def rows(path, tag):
    return [list(map(int,line[len(tag)+1:].split())) for line in Path(path).read_text().splitlines()
            if line.startswith(tag+" ")]

def both(path):
    data = rows(path, "standby phase")
    if len(data) != 110 or data[:55] != data[55:]:
        raise ValueError((path,"need identical Linux and Wine records for 55 updates"))
    for i, row in enumerate(data[:55], 1):
        if len(row) != 18 or row[0] != i:
            raise ValueError((path,i,row))
    if data[41][-2:] != [6,1] or data[42][-2:] != [67,0] or data[54][-3] != 3:
        raise ValueError("unexpected standby cursor or phase boundary")
    return [row[1:15] for row in data[:55]]

if len(sys.argv) != 6:
    raise SystemExit("expected core-eur queue-eur standby-natural standby-matched standby-delayed")
core = {r[0]:r[1:] for r in rows(sys.argv[1],"core")}
queue = {r[0]:r[1:] for r in rows(sys.argv[2],"queue")}
natural, matched, delayed = map(both, sys.argv[3:])
if natural != matched or natural != delayed:
    raise ValueError("standby state changed with seed or confirmation delay")
if not all(t in core for t in (44385,44386,44426,44439)):
    raise ValueError("incomplete core capture")
errors = {"core":[], "command":[], "banner":[]}
for tick, state in enumerate(natural,44385):
    if tick in core:
        last = core[tick]
    q = queue[tick]
    for name,a,b in (("core",last,state[5:]),("command",q[:2]+[q[4]],state[:3]),
                     ("banner",q[9:11],state[3:5])):
        if a != b:
            errors[name].append((tick,a,b))
for name,diff in errors.items():
    print(name,55-len(diff),"of 55 records equal. First (tick,EUR,host)",diff[:1])
if any(errors.values()):
    raise SystemExit(1)
