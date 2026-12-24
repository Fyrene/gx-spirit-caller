"""Compare isolated UpdateJanken calls with an independent clean-boot trace."""
import sys
from pathlib import Path

def records(path, tag):
    for line in Path(path).read_text(errors="replace").splitlines():
        if line.startswith(tag+" "):
            yield list(map(int,line.split()[1:]))

fields="tick frame duelStep firstPlayer rng looks state step phase timer hand opponentHand figureX playerChoice opponentChoice order result".split()
expected=[r[:6]+r[7:] for r in records(sys.argv[1],"janken") if 43441<=r[0]<=43986]
if [r[0] for r in expected]!=list(range(43441,43987)):
    sys.exit("Incomplete reference")
actual=list(records(sys.argv[2],"update"))
if len(actual)!=2*len(expected):
    sys.exit(f"Expected two complete replays, got {len(actual)} updates")
for host,start in (("Linux",0),("Wine",len(expected))):
    for ref,run in zip(expected,actual[start:],strict=False):
        if ref!=run:
            sys.exit(f"{host} {ref[0]} mismatches (field, reference, actual) "+
                     str([(f,x,y) for f,x,y in zip(fields,ref,run,strict=True) if x!=y]))
    print(host,len(expected),"updates match across",len(fields)-1,"fields")
