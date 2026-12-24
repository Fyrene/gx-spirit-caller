"""Compare whole snapshots by script frame and object slot, without resampling."""
from pathlib import Path
import sys

names='x y z rx_ry rz sx sy sz flags diffuse_specular ambient_emission mask0 mask1 mask2 mask3 polygon animation parent'.split()

def samples(path):
    frame=None
    for line in Path(path).read_text().splitlines():
        if line.startswith('view '):
            if frame is not None:yield tick,frame,fields
            tick,frame,banner,*camera=map(int,line.split()[1:])
            if len(camera)!=12:raise ValueError(line)
            fields={f'camera.{i}':v for i,v in enumerate(camera)}
        if line.startswith('model '):
            t,f,slot,*words=map(int,line.split()[1:])
            if (tick,frame)!=(t,f) or len(words)!=len(names) or f'{slot}.x' in fields:raise ValueError(line)
            fields.update({f'{slot}.{k}':v for k,v in zip(names,words)})
    if frame is not None:yield tick,frame,fields

reference={}
for tick,frame,fields in samples(sys.argv[1]):
    if frame in (1,2,3):
        if frame in reference:raise ValueError('ambiguous EUR frame')
        reference[frame]=tick,fields
if not {1,2}<=reference.keys():raise ValueError('missing EUR snapshots')
runs=list(samples(sys.argv[2]))
if len(runs)!=12:raise ValueError('expected three frames each from Linux and Wine at both counters')
failed=False
for i in range(3):
    tick,frame,fields=runs[i]
    if tick!=i or frame!=i+1 or len(fields)!=228:raise ValueError((tick,frame,len(fields)))
    if any(r!=runs[i] for r in runs[i::3]):raise ValueError('host or counter mismatch')
    if frame not in reference:
        print('No EUR sample for script frame',frame)
        failed=True
        continue
    t,expected=reference[frame]
    diff={k:(expected.get(k),fields.get(k)) for k in sorted(fields.keys()|expected.keys()) if expected.get(k)!=fields.get(k)}
    print('EUR',t,'script',frame,'fields',len(expected),'differences (EUR,host)',diff)
    failed|=bool(diff)
sys.exit(int(failed))
