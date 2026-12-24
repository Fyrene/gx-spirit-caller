"""Unscripted movement from the title through the second room visit."""
from pathlib import Path
import os,sys,tempfile,subprocess
import numpy as np
from ctypes import c_uint32
from door_reference import door_keys,reference,START

ticks=(41999,42006,42041,42058,42100,42107,42334,42466,42510,42549,42580,42650)
limit=ticks[-1]+1
keys=door_keys()
keys.update({i:1 for i in range(25500,42421,90)})
keys.update({42000:64,42005:16,42010:1,42056:128,42090:128,42100:1,42400:32})
keys.update({i:16 for i in range(42530,42550)})
keys.update({i:128 for i in range(42580,42588)})
frames=[]
states=[]
def observe(tick,lib):
    t=tick-START
    if t<41999:return
    ram=lib.retro_get_memory_data(2)
    if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('RAM')
    def read(off):return c_uint32.from_address(ram+off).value
    scene=read(0x1040ac+0xb64)
    if scene==6:
        states.append([t,6,(read(0x1cc6dc+0x168)>>16)&255,read(0x1c8c40+0xfa8),read(0x1cc6dc+0x160)&15])
    elif scene==4:
        states.append([t,4,read(0x1d426c),read(0x1d4270),read(0x1d42b0)&0x1fff])
    else:raise ValueError((scene,t))
exe=Path(sys.argv[1]).resolve()
if exe.suffix=='.nds':
    events={START+t:(v,0,0,0) for t,v in keys.items()}
    for tick,img,_ in reference.run(exe,START+limit,events,observe):
        if tick-START in ticks: frames.append(img.copy())
    dest=Path('build/reference/walk.npz')
    mode='xb'
else:
    cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
    with tempfile.TemporaryFile() as log,tempfile.TemporaryFile() as stream:
        stream.write(''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(limit)).encode())
        stream.seek(0)
        with subprocess.Popen(cmd,cwd=exe.parent,stdin=stream,stdout=subprocess.PIPE,
                stderr=log,env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_MAP='1',GX_TRACE_STATE='1',GX_TRACE_OBJECT='1')) as p:
            for t in range(limit):
                data=p.stdout.read(256*384*2)
                if not data:break
                if len(data)!=256*384*2:raise ValueError('short frame')
                if t in ticks:frames.append(np.frombuffer(data,'<u2').reshape(384,256))
            code=p.wait()
        log.seek(0)
        lines=log.read().decode(errors='replace').splitlines()
    for line in lines:
        if line.startswith(('Unported','Unsupported','Unbound','BYSC selected','effect-state ')):print(line)
        if line.startswith(('map-state ','room-object ')):
            r=list(map(int,line.split()[1:]))
            if r[0]<41999:continue
            if line.startswith('room-object '):states.append([r[0],6,*r[1:]])
            else:states.append([r[0],4,r[4],r[5],r[9]&0x1fff])
    print(*lines[-4:],sep='\n')
    if code: raise SystemExit(code)
    dest=Path('build/'+exe.name+'-walk.npz')
    mode='wb'
if len(frames)!=len(ticks):raise ValueError('missing screens')
with dest.open(mode) as f:np.savez_compressed(f,ticks=ticks,frames=frames,states=states)
print(len(frames),'pairs',len(states),'states',states[-1])
