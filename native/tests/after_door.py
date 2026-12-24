"""Continue the independent door input trace with ordinary A presses."""
import os,sys,subprocess,tempfile
from pathlib import Path
from ctypes import c_uint32
from door_reference import door_keys,START,reference

keys=door_keys()
limit=int(sys.argv[2]) if len(sys.argv)>2 else 38000
keys.update({i:1 for i in range(25500,limit,90)})
bed=sys.argv[3:] in (['bed'],['sleep'],['leave'])
if bed:
    if limit<42100:raise ValueError('short bed route')
    keys.update({42000:64,42005:16,42010:1,42090:128,42100:1})
    if sys.argv[3] in ('sleep','leave'): keys[42056]=128
    if sys.argv[3]=='leave': keys[42400]=32
path=Path(sys.argv[1]).resolve()
if path.suffix=='.nds':
    prev=None
    def observe(tick,lib):
        global prev
        t=tick-START
        if t<25499:return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('RAM')
        def read(off):return c_uint32.from_address(ram+off).value
        state=read(0x1040ac+0xb64)
        now=state,read(0x1040ac+0xb6c),read(0x1040ac+0x3c),read(0x1c8c40+0xfa8) if state in (4,6,8) else -1
        if bed and t>=41999 and state==6:
            now+=((read(0x1cc6dc+0x168)>>16)&255,read(0x1cc6dc+0x160)&15)
        if prev!=now or t in (37999,limit-1): print('reference',t,*now,flush=True)
        prev=now
    for _ in reference.run(str(path),START+limit,{START+t:(v,0,0,0) for t,v in keys.items()},observe): pass
else:
    cmd=(['wine'] if path.suffix=='.exe' else [])+[str(path),'--trace']
    with tempfile.TemporaryFile() as log:
        result=subprocess.run(cmd,cwd=path.parent,stdout=subprocess.DEVNULL,stderr=log,
            input=''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(limit)).encode(),
            env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_MAP='1',GX_TRACE_STATE='1',GX_TRACE_OBJECT='1'))
        log.seek(0)
        lines=log.read().decode(errors='replace').splitlines()
    prev=None
    for s in lines:
        if bed and s.startswith('room-object ') and int(s.split()[1])>=41999:
            now=s.split()[2:]
            if prev!=now:print(s)
            prev=now
        if s.startswith(('map-state 25499 ','map-state 37999 ','BYSC selected','Unsupported','Unported','Unbound','navigation ','area opened ')) or (
                s.startswith('state ') and int(s.split()[1])>=25499):print(s)
    print(*lines[-8:],sep='\n')
    print('exit',result.returncode)
    if result.returncode: raise SystemExit(1)
