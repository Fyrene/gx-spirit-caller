"""The three updates from the player confirming the deck to receipt of a card."""
from pathlib import Path
import sys

def rows(path, tag):
    return [list(map(int,s.split()[1:])) for s in Path(path).read_text().splitlines()
            if s.startswith(tag+' ')]

def both(path):
    src=rows(path,'sixth')
    if len(src)!=6 or src[:3]!=src[3:] or [r[0] for r in src[:3]]!=[1,2,3]:
        raise ValueError((path,'need identical Linux and Wine samples'))
    return [r[1:] for r in src[:3]]

if len(sys.argv)!=5:
    raise SystemExit('expected queue-eur.log obj-check.log queue-matched.log choice-delay.log')
ref=[r[1:] for r in rows(sys.argv[1],'queue') if 44362<=r[0]<=44364]
if len(ref)!=3 or any(len(r)!=24 for r in ref):
    raise ValueError('incomplete EUR capture')
natural=both(sys.argv[2])
control=both(sys.argv[3])
if control!=ref:
    raise ValueError('counter-matched card or queue differed')
if both(sys.argv[4])!=natural:
    raise ValueError('delayed A affected the draw')
print('EUR 44362-44364 equal counter 72/72, both hosts. Delayed A gives the same natural draw.')
diffs=[(44362+t,j,a,b) for t,(r,s) in enumerate(zip(ref,natural))
       for j,(a,b) in enumerate(zip(r,s,strict=True)) if a!=b]
print('Natural',72-len(diffs),'/72. Differences (tick,field,EUR,host)',diffs)
if diffs:
    raise SystemExit(1)
