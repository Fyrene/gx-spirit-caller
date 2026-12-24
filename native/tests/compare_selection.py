"""Compare the input path with the independent EUR RAM trace."""
import sys
from pathlib import Path

def rows(path):
    for s in Path(path).read_text().splitlines():
        if s.startswith('choice '):
            t,*fields=map(int,s.split()[1:])
            if len(fields)!=25:
                raise ValueError((t,len(fields)))
            yield t,fields

def pair(path,n):
    trace=list(rows(path))
    if len(trace)!=2*n or trace[:n]!=trace[n:] or [t for t,_ in trace[:n]]!=list(range(1,n+1)):
        raise ValueError((path,'expected two complete, identical runs',len(trace)))
    return [fields for _,fields in trace[:n]]

if len(sys.argv)!=5:
    raise SystemExit('expected select-eur.log obj-check.log queue-matched.log choice-delay.log')
ref=dict(rows(sys.argv[1]))
start=next(t for t in sorted(ref) if ref[t][1:3]==[1,1] and ref[t][5]==1<<13)
end=next(t for t in sorted(ref) if t>=start and ref[t][:4]==[6,0,0,1])
expected=[ref[t] for t in range(start,end+1)]
for name in sys.argv[2:4]:
    for i,actual in enumerate(pair(name,len(expected))):
        if actual!=expected[i]:
            raise ValueError((name,start+i,expected[i],actual))
delayed=pair(sys.argv[4],len(expected)+7)
if delayed[-2:]!=expected[-2:] or any(state[3] for state in delayed[:-1]):
    raise ValueError('delayed confirmation')
print(start,end,len(expected),'frames x 25 selection fields on Linux and Wine at both counters, key delayed by 7 OK')
