"""Compare the draw-phase probe with independent EUR queue and core captures.

Start at the command pair after turn start. Never discard samples or retime
the captures to compensate for a partially observed DS update.
"""
import sys
from pathlib import Path

def records(path, tag):
    for line in Path(path).read_text().splitlines():
        if line.startswith(tag+' '):
            t,*state=map(int,line.split()[1:])
            yield t,state

def runs(path):
    batches=[]
    for tick,values in records(path,'phase'):
        if tick==1:
            batches.append([])
        if not batches or tick!=len(batches[-1])+1 or len(values)!=14:
            raise ValueError((path,tick,values))
        batches[-1].append(values)
    if len(batches)!=2 or batches[0]!=batches[1]:
        raise ValueError('Linux and Wine phase traces missing or different')
    return batches[0]

if len(sys.argv)!=5:
    raise SystemExit('expected core-eur.log queue-eur.log obj-check.log queue-matched.log')
core=dict(records(sys.argv[1],'core'))
queue=dict(records(sys.argv[2],'queue'))
start=next(t for t,s in core.items() if s[:3]==[1,1,0] and s[-2:]==[2,0])
end=next(t for t,s in core.items() if t>start and s[:3]==[1,5,0])
native=runs(sys.argv[3])
if native!=runs(sys.argv[4]) or len(native)!=end-start+1:
    raise ValueError('different duration or different behaviour between counters')
diffs={k:[] for k in ('core','queue','banner')}
for t,row in enumerate(native,start):
    q=queue[t]
    if t in core:
        # This trace publishes only changes, unlike the queue trace.
        last=core[t]
    for name,ref,host in (('core',last,row[5:]),('queue',q[:2]+[q[4]],row[:3]),('banner',q[9:11],row[3:5])):
        if ref!=host:
            diffs[name].append((t,ref,host))
for name,errors in diffs.items():
    print(name,start,end,'different',len(errors),'of',len(native),'first (EUR,host)',errors[:1])
if any(diffs.values()):
    raise SystemExit(1)
