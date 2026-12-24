"""Check the first actual duelStep transition independently of rendering."""
from pathlib import Path
import sys

def rows(path):
    result=[]
    for line in Path(path).read_text().splitlines():
        if line.startswith('core '):
            tick,*state=map(int,line.split()[1:])
            if len(state)!=9:raise ValueError(line)
            result.append((tick,state))
    return result

if len(sys.argv)!=4:raise SystemExit('expected EUR log and two independent placement-test logs')
reference=rows(sys.argv[1])
idx=next(i for i,(_,s) in enumerate(reference) if s[0]==1)
if not idx or any(s[0] for _,s in reference[:idx]):raise ValueError('missing step zero')
tick,expected=reference[idx]
before,previous=reference[idx-1]
if previous[2]!=1 or previous[-1]!=1 or expected[-2:]!=[0,0]:raise ValueError('queue release')
for path in sys.argv[2:]:
    samples=rows(path)
    if len(samples)!=2:raise ValueError('one Linux and one Wine run required')
    for _,state in samples:
        if state!=expected:raise ValueError((path,state,expected))
print('EUR queue release at',tick,'after',before,'matches 9 fields on both hosts and both counters')
