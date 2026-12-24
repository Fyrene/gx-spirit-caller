"""Check unmodified full-route inputs against independent EUR states and pairs."""
from pathlib import Path
import sys

fields='frame duelStep firstPlayer rng looks sceneStep state step phase timer hand opponentHand figureX playerChoice opponentChoice order result'.split()
def read(path):
    states,pairs={},{}
    for line in Path(path).read_text().splitlines():
        if line.startswith(('janken ','pair ')):
            tag,t,*values=line.split()
            rows=pairs if tag=='pair' else states
            if int(t) in rows: raise ValueError('duplicate tick')
            rows[int(t)]=values
    return states,pairs

ref,images=read(sys.argv[1])
if list(ref)!=list(range(43409,43991)) or list(images)!=list(ref):
    raise ValueError('incomplete independent trace')
runs=[read(path) for path in sys.argv[2:]]
if len(runs)!=2 or runs[0]!=runs[1]:sys.exit('Linux and Wine differ or missing')
actual,pairs=runs[0]
if not actual or list(actual)!=list(range(43409,max(actual)+1)):sys.exit('missing state')
if not pairs or list(pairs)!=list(range(43409,min(max(actual),43991))):sys.exit('missing image')
requested=next(t for t,row in actual.items() if row[1]=='3')
actual={t:v for t,v in actual.items() if t<=requested}
pairs={t:v for t,v in pairs.items() if t<requested}
bad=[]
for t,state in actual.items():
    if t not in ref:continue
    # Until the overlay is loaded, its data addresses belong to another bank.
    n=5 if t<43413 else len(fields)
    if len(state)!=len(fields):raise ValueError(t)
    delta=[(fields[i],ref[t][i],state[i]) for i in range(n) if ref[t][i]!=state[i]]
    if delta:bad.append((t,delta))
wrong=[t for t,h in pairs.items() if images[t]!=h]
common=actual.keys() & ref.keys()
print('State differences',len(bad),'of',len(common),'first',bad[:1],
      'native ticks without a reference',len(actual)-len(common))
print('Screen differences',len(wrong),'of',len(pairs),'first',wrong[:1])
print('Last tick',max(actual),'stage and first player',actual[max(actual)][1:3])
sys.exit(bool(bad or wrong or max(actual)!=43988))
