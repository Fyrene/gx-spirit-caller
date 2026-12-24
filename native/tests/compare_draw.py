"""Independent EUR queue fields at the first transfer from deck to hand."""
from pathlib import Path
import hashlib,sys

rows=[s for s in Path(sys.argv[1]).read_text().splitlines() if s.startswith('queue ')]
if hashlib.sha256(('\n'.join(rows)+'\n').encode()).hexdigest()!='b25396f1b02cb32ace74e4aaad48282da060abab5a08bafe3195fe488b0dceb6':
    raise ValueError('unexpected EUR queue capture')
reference=next(s.split()[2:] for s in rows if int(s.split()[13])==1)
fields='command size pending active phase state mode step timer banner frame hand0 deck0 hand1 deck1 card top id x y z dx dy dz'.split()
# The next four cards are the tops *before* the corresponding move.
snapshots=[list(map(int,row.split()[1:])) for row in rows]
draws=[next(x for x in snapshots if x[12]==n) for n in range(1,6)]
expected=[(b[0]-draws[0][0],b[12],b[13],a[17]) for a,b in zip(draws,draws[1:])]
for i,name in enumerate(sys.argv[2:]):
    linux,wine=[s.split()[1:] for s in Path(name).read_text().splitlines() if s.startswith('first-draw ')]
    if linux!=wine:raise ValueError('host divergence')
    delta=[k for k,a,b in zip(fields,reference,linux,strict=True) if a!=b]
    print(name,'differences',delta)
    if delta and (i or not set(delta)<={'card','top','id'}):raise ValueError((reference,linux))

    moves=[tuple(map(int,s.split()[1:])) for s in Path(name).read_text().splitlines() if s.startswith('opening ')]
    if len(moves)!=8 or moves[:4]!=moves[4:]:raise ValueError('host hand mismatch')
    changed=[j+2 for j,(a,b) in enumerate(zip(expected,moves[:4],strict=True)) if a!=b]
    if any(a[:3]!=b[:3] or (i and a!=b) for a,b in zip(expected,moves[:4])):raise ValueError((expected,moves))
    print(name,'five draws, EUR intervals and sizes agree, subsequent card differences',changed)

    # The second dispatch follows release of the first queued draw. The
    # isolated test deliberately stresses all five previous effects together,
    # so compare relative to the queue boundary, never to a global frame.
    release=next(x for x in snapshots if x[0]>draws[-1][0] and not x[4])
    expected_rival=[next(x for x in snapshots if x[14]==n) for n in range(1,6)]
    expected_rival=[(x[0]-release[0],x[14],x[15],x[18]) for x in expected_rival]
    rival=[tuple(map(int,s.split()[1:])) for s in Path(name).read_text().splitlines() if s.startswith('rival ')]
    if len(rival)!=10 or rival[:5]!=rival[5:]:raise ValueError('host opponent mismatch')
    if any(a[:3]!=b[:3] or (i and a!=b) for a,b in zip(expected_rival,rival[:5],strict=True)):
        raise ValueError((expected_rival,rival))
    print(name,'opponent draw timing and sizes agree, differing IDs',
        [j+1 for j,(a,b) in enumerate(zip(expected_rival,rival[:5])) if a!=b])
