"""Independent EUR opening. Only the test core sees the ROM during capture."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from door_reference import START, reference, walk_keys

def capture(rom,out):
    out=out.resolve()
    out.mkdir(parents=True,exist_ok=True)
    keys=walk_keys()
    keys.update({i:16 for i in range(42651,42666)})
    keys.update({i:64 for i in range(42690,42697)})
    keys.update({42775:1,42785:1})
    keys.update({i:1 for i in range(43100,44000,90)})
    # End before manual draw. Do not change memory or match a host trace.
    events={START+t:(k,0,0,0) for t,k in keys.items()}
    frames=[]
    timing=[]
    state=[]
    def observe(tick,core):
        t=tick-START
        if t<44000:
            return
        ram=core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2)<0x2d3000:
            raise ValueError('EUR main RAM absent')
        def read(addr):
            return ctypes.c_uint32.from_address(ram+addr).value
        if read(0x2d0f2c)!=2:
            return
        if not state:
            if read(0x1040ac+0xb84)!=21:
                raise ValueError('unexpected duel')
            snapshot=ctypes.string_at(ram+0x104ce4,556)+ctypes.string_at(ram+0x104f50,4)
            (out/'eur-entry.bin').write_bytes(snapshot)
        # Main_RunLoop counters at the end of this physical display.
        timing.append((t,read(0x197434),read(0x1040d8),read(0x1040dc),
                       read(0x1040e4),read(0x104f4c),read(0x2d0f30)))
        state.append((t,read(0x197434),read(0x1040e4),read(0x2cf16c+12),read(0x2cf16c+0x868+12)))
    for tick,img,_ in reference.run(rom,START+44380,events,observe):
        if state and state[-1][0]==tick-START:
            frames.append(img.copy())
    if not state or len(frames)!=len(state):
        raise ValueError('no complete duel opening')
    np.save(out/'images.npy',np.array(frames,dtype='<u2'))
    np.savetxt(out/'states.txt',np.array(state),fmt='%d')
    np.savetxt(out/'timing.txt',np.array(timing),fmt='%d')
    print('captured',len(state),state[0],state[-1])

if __name__=='__main__':
    capture(Path(sys.argv[1]),Path(sys.argv[2]))
