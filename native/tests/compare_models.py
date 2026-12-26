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

def opening(oracle, log):
    """Compare isolated runs at the queue position observed independently."""
    expected = {}
    queue = {}
    for line in Path(oracle).read_text().splitlines():
        if line.startswith('transfers '):
            tick, frame, head, tail, pending, *_ = map(int, line.split()[1:])
            if frame in (1, 2):
                if frame in queue or tail - head != pending:
                    raise ValueError(line)
                queue[frame] = (tick, head, tail, pending)
    for tick, frame, fields in samples(oracle):
        if frame in (1, 2):
            if frame in expected or tick != queue[frame][0] or len(fields) != 228:
                raise ValueError((tick, frame, len(fields)))
            expected[frame] = fields
    if set(expected) != {1, 2} or queue[1][1:3] != (0, 9) or queue[2][2] != 9:
        raise ValueError('unexpected EUR opening queue')
    budgets = [tuple(map(int, row.split()[1::2])) for row in Path(log).read_text().splitlines()
               if row.startswith('budget ')]
    runs = list(samples(log))
    if len(runs) != 20 or len(budgets) != len(runs):
        raise ValueError('one target per log, ten budgets of two frames each')
    counts = []
    for i, (tick, frame, fields) in enumerate(runs):
        budget, pending = budgets[i]
        if (tick, frame, budget) != (i % 2, i % 2 + 1, i // 2) or len(fields) != 228:
            raise ValueError((i, tick, frame, budget, len(fields)))
        if pending != (9 if frame == 1 else 9 - budget):
            raise ValueError((frame, budget, pending))
        ref = expected[frame]
        diff = {k: (ref.get(k), fields.get(k)) for k in ref.keys() | fields.keys()
                if ref.get(k) != fields.get(k)}
        if frame == 2:
            counts.append(len(diff))
        if pending == queue[frame][3] and diff:
            raise ValueError((frame, pending, diff))
    print('Opening at EUR transfer progress', queue[2][1], 'of 9, 2 x 228 fields exact.')
    print('Frame 2 differences for 0..9 transfers', counts)
    return runs


if sys.argv[1] == '--opening':
    if len(sys.argv) != 5:
        raise ValueError('expected oracle, Linux log, Wine log')
    if opening(sys.argv[2], sys.argv[3]) != opening(sys.argv[2], sys.argv[4]):
        raise ValueError('Linux and Wine differ across the sweep')
    sys.exit(0)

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
