"""Independent EUR queue fields at the first transfer from deck to hand."""
from pathlib import Path
import hashlib,sys

rows=[s for s in Path(sys.argv[1]).read_text().splitlines() if s.startswith('queue ')]
if hashlib.sha256(('\n'.join(rows)+'\n').encode()).hexdigest()!='b25396f1b02cb32ace74e4aaad48282da060abab5a08bafe3195fe488b0dceb6':
    raise ValueError('unexpected EUR queue capture')
reference=next(s.split()[2:] for s in rows if int(s.split()[13])==1)
fields='command size pending active phase state mode step timer banner frame hand0 deck0 hand1 deck1 card top id x y z dx dy dz'.split()
for i,name in enumerate(sys.argv[2:]):
    linux,wine=[s.split()[1:] for s in Path(name).read_text().splitlines() if s.startswith('first-draw ')]
    if linux!=wine:raise ValueError('host divergence')
    delta=[k for k,a,b in zip(fields,reference,linux,strict=True) if a!=b]
    print(name,'differences',delta)
    if delta and (i or not set(delta)<={'card','top','id'}):raise ValueError((reference,linux))
