"""Host-only lifetime test. Never use these records as an EUR oracle."""
from pathlib import Path
import sys

def trace(path):
    lines = Path(path).read_text().splitlines()
    def paired(tag):
        data = [tuple(map(int, line[len(tag):].split())) for line in lines if line.startswith(tag)]
        mid = len(data) // 2
        if not mid or data[:mid] != data[mid:]:
            raise ValueError((path,tag,"host disagreement"))
        return data[:mid]
    uploads, = paired("model transfers ")
    states = paired("resolve ")
    if [r[0] for r in states] != list(range(44648,44900)):
        raise ValueError("missing request observations")
    if any(len(r)!=14 or r[6]!=7 or r[10:]!=(4890,54,0,5) for r in states):
        raise ValueError("the face-down card, its copy, slot or hand size changed")
    closed = next(r[0] for r in states if r[9]==2)
    released = next(r[0] for r in states if not any(r[i] for i in (4,5,7,8)))
    ready = next(r[0] for r in states if r[1:4]==(3,2,1))
    if uploads[1]!=9 or not uploads[0] < closed < released < ready:
        raise ValueError((uploads,closed,released,ready))
    print(path, "uploads, close, release, selection",uploads,closed,released,ready)
    return uploads[0],closed,released,ready

base, deferred = map(trace,sys.argv[1:])
if not all(b > a for a,b in zip(base,deferred)):
    raise ValueError("deferring uploads must also defer effect release and selection")
