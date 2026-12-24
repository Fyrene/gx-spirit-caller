"""Separate physical key variation after the unchanged 25,000-frame trace."""
from pathlib import Path
import os,subprocess,sys,tempfile
import numpy as np
from door_reference import door_keys,ticks

exe=Path(sys.argv[1]).resolve()
keys=door_keys()
cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
samples=[]
with tempfile.TemporaryFile() as log,tempfile.TemporaryFile() as stream:
    stream.write(''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(25500)).encode())
    stream.seek(0)
    with subprocess.Popen(cmd,cwd=exe.parent,stdin=stream,stdout=subprocess.PIPE,
            stderr=log,env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_MAP='1',GX_TRACE_STATE='1')) as p:
        for t in range(25500):
            data=p.stdout.read(256*384*2)
            if not data: break
            if len(data)!=256*384*2: raise ValueError('short frame')
            if t in ticks: samples.append(np.frombuffer(data,'<u2').reshape(384,256))
        code=p.wait()
    log.seek(0)
    lines=log.read().decode(errors='replace').splitlines()
local=[]
for line in lines:
    if line.startswith(('Unsupported','Unported','Unbound','BYSC selected','area opened','map mask=')):
        print(line)
    if line.startswith('room-local '):
        row=list(map(int,line.split()[1:]))
        if not local or local[-1][1:]!=row[1:]: print(line)
        local.append(row)
print(*lines[-3:],sep='\n')
print('exit',code)
np.savez_compressed('build/'+exe.name+'-door.npz',ticks=ticks,frames=samples,local=local)
assert len(samples)==len(ticks) and code==0
assert 'room-local 24999 1 0' in lines
assert any(t>=25005 and step==2 for t,step,pc in local)
assert any(s.startswith('room-state ') and s.endswith(' 4 1') for s in lines)
assert 'BYSC selected /BSC/CH02_6_0.bysc' in lines
assert any(s.startswith('map-state 25499 ') for s in lines)
assert not any(s.startswith(('Unsupported','Unported','Unbound')) for s in lines)
