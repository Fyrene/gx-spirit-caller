"""Post-selection EUR state and queue comparison, including the two response windows."""
from pathlib import Path
import sys

def rows(path, tag):
    return [list(map(int, line.split()[1:])) for line in Path(path).read_text().splitlines()
            if line.startswith(tag + " ")]

def both(path, tag, width):
    records = rows(path, tag)
    if len(records) != 46 or records[:23] != records[23:]:
        raise ValueError((path, tag, "need 23 identical Linux and Wine records"))
    if any(r[0] != i or len(r) != width + 1 for i, r in enumerate(records[:23], 1)):
        raise ValueError((path, tag, "wrong index or width"))
    return [r[1:] for r in records[:23]]

def reference(path, tag, width):
    change = {r[0]: r[1:] for r in rows(path, tag)}
    # Core reports changes, queue reports every logical update.
    result = []
    for tick in range(44362, 44385):
        if tick in change:
            result.append(change[tick])
        elif tag == "core" and result:
            result.append(result[-1])
        else:
            raise ValueError((tag, tick))
        if len(result[-1]) != width:
            raise ValueError((tag, tick, width))
    if tag == "core" and not all(t in change for t in (44362,44363,44364,44372,44377,44383,44384)):
        raise ValueError("incomplete core trace")
    return result

if len(sys.argv) != 6:
    raise SystemExit("expected core-eur queue-eur response-natural response-matched response-delayed")
core = reference(sys.argv[1], "core", 9)
queue = reference(sys.argv[2], "queue", 24)
runs = [(both(p,"response",14), both(p,"sixth",24)) for p in sys.argv[3:]]
if runs[0] != runs[2]:
    raise ValueError("delayed key changed a post-confirmation record")
for states, _ in runs:
    if [s[:9] for s in states] != core:
        raise ValueError("core mismatch")
    # The last five fields are local invariants, not oracle fields.
    if states[-1][9:] != [2,50,0,0,1] or not all(s[9] == 1 for s in states[:-1]):
        raise ValueError("turn did not leave draw phase correctly")
    for start, kind in ((10,25),(16,1)):
        if [s[10:] for s in states[start:start+5]] != [
                [2,0,1,kind],[50,0,1,kind],[0,1,1,kind],[50,1,1,kind],[50,0,0,kind]]:
            raise ValueError(("response order",kind))
if runs[1][1] != queue:
    raise ValueError("equal-counter queue differs")
print("44362-44384 Linux and Wine. Core 207/207 all runs. Equal-counter queue 552/552.")
diff = [(44362+i,j) for i,(a,b) in enumerate(zip(queue,runs[0][1],strict=True))
        for j,(x,y) in enumerate(zip(a,b,strict=True)) if x != y]
print("Natural queue",552-len(diff),"/552. Differing fields",sorted({j for _,j in diff}))
if diff:
    raise SystemExit(1)
