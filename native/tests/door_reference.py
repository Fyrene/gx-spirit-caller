"""Compare an extension of the frozen room run. Screens are private test data."""
from pathlib import Path
from ctypes import c_uint32
import hashlib,sys
import numpy as np
from choice_reference import reference,START,choice_keys

ticks=(19115,19131,19150,19200,20500,24999,25001,25006,25034,25064,25150,25499)
def door_keys():
    keys=choice_keys(0,0)
    keys.update({i:1 for i in range(15000,25000,90)})
    keys.update({25000:64,25005:1})
    return keys

def capture(rom):
    states=[]
    samples=[]
    def observe(tick,lib):
        t=tick-START
        if t<19091: return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('RAM')
        def read(off): return c_uint32.from_address(ram+off).value
        scene=read(0x1040ac+0xb64)
        step=read(0x1040ac+0xb6c)
        room=0x1cc6dc
        row=[t,scene,step,read(0x1040ac+0x3c),read(0x1c8c40+0xfa8),
             (read(room+0x168)>>16)&255 if scene==6 else -1,
             read(room+0x160)&15 if scene==6 else -1]
        if not states or states[-1][1:]!=row[1:]: print(*row,flush=True)
        states.append(row)
    hashes=np.load('build/reference/dorm-hash.npy')
    if hashlib.sha256(hashes.tobytes()).hexdigest()!='78b8d7a64254f7a8825002dc5977111d8e581d950568266c7c4ced85ef320cc9':
        raise ValueError('dorm digest')
    events={START+t:(v,0,0,0) for t,v in door_keys().items()}
    for tick,img,_ in reference.run(rom,START+25500,events,observe):
        t=tick-START
        if 19091<=t<=20500:
            for s,screen in enumerate(np.split(img,2)):
                if hashlib.sha256(screen.tobytes()).digest()!=hashes[t-13001,s].tobytes():
                    raise ValueError(('room anchor',t,s))
        if t in ticks: samples.append(img.copy())
    if len(samples)!=len(ticks) or len(states)!=25500-19091: raise ValueError('short capture')
    with Path('build/reference/door.npz').open('xb') as f:
        np.savez_compressed(f,ticks=ticks,frames=samples,states=states)
if __name__=='__main__': capture(sys.argv[1])

def walk_keys():
    keys=door_keys()
    keys.update({i:1 for i in range(25500,42421,90)})
    keys.update({42000:64,42005:16,42010:1,42056:128,42090:128,42100:1,42400:32})
    keys.update({i:16 for i in range(42530,42550)})
    keys.update({i:128 for i in range(42580,42588)})
    return keys
