"""Compare independent, end-of-tick EUR observations against both hosts."""
from pathlib import Path
import hashlib
import numpy as np
import re

ref=np.load('build/reference/people.npy')
if hashlib.sha256(ref.tobytes()).hexdigest()!='c24e1b1c43251c6b7c6048be041b84ef242b6f41de308318fce0a5f593888880':
    raise ValueError("independent state capture differs")
failed=False
for target in ['linux','wine']:
    log=Path(f'build/route-{target}.log').read_text()
    changes=[(int(t),int(seed,16)) for t,seed in re.findall(r'^map-random (\d+) ([0-9a-f]+)$',log,re.M)]
    groups=re.findall(r'^placement area=2 rng=([0-9a-f]+)->([0-9a-f]+) shown=(\d+) present=(\d+) assigned=(\d+)$',log,re.M)
    if len(groups)<2 or 'completed frames' not in log: raise ValueError(target)
    for tick,group in zip((231,6204),groups):
        row=ref[ref[:,0]==tick][0]
        before=ref[ref[:,0]==tick-1][0,1]
        expected=[int(before)]+list(map(int,row[1:5]))
        actual=[int(x,16 if i<2 else 10) for i,x in enumerate(group)]
        if expected!=actual: raise ValueError((tick,expected,actual))
    mismatches=[]
    total=0
    for tick,seed in ref[:,:2]:
        if tick>12724: break
        current=next(v for t,v in reversed(changes) if t<=tick)
        total+=1
        if current!=int(seed): mismatches.append(int(tick))
    print(target,total,'RNG samples, different ticks',len(mismatches),mismatches[:12])
    failed |= bool(mismatches)
raise SystemExit(int(failed))
