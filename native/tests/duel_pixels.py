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
    introduction=[]
    before=[]
    previous=None
    def observe(tick,core):
        nonlocal previous
        t=tick-START
        if 43000 <= t < 44000:
            ram=core.retro_get_memory_data(2)
            if not ram or core.retro_get_memory_size(2)<0x2d3000:
                raise ValueError('EUR main RAM absent')
            def read_word(offset):
                return ctypes.c_uint32.from_address(ram+offset).value
            shared=0x1040ac
            save=0x104f4c
            block=lambda addr,n: ctypes.string_at(ram+addr,n)
            if read_word(shared+0xb64)==4 and not before:
                previous=(t, b'GXS1'+block(shared+0x38,16)+block(shared+0xb64,4)+
                          block(0x102aa0,4)+block(save,8)+block(save+0x81c,32)+
                          block(save+0x928,8)+block(save+0x9b8,132)+
                          block(save+0xa3c,44)+block(save+0xb00,292))
                if 43369 <= t <= 43408:
                    vm=0x1c7c8c
                    code=read_word(vm+0x1f54)
                    if 0x02000000 <= code <= 0x023ffd00:
                        import hashlib
                        digest=hashlib.sha256(block(code-0x02000000,59*12)).hexdigest()
                        portrait=0x1c9c18
                        with (out/'story.txt').open('a' if t>43369 else 'w') as log:
                            print(t, digest, read_word(vm+0x1f58), read_word(vm+0x1f5c),
                                  read_word(save+0x820), read_word(save+0x838),
                                  read_word(save+0x8ec), read_word(save+0x8dc),
                                  read_word(0x105884), read_word(portrait+0x80),
                                  read_word(portrait+0x84),read_word(portrait+0x98),
                                  read_word(portrait+0x9c),file=log)
                        if t==43371:
                            (out/'before-command.bin').write_bytes(previous[1]+
                                block(vm,0x1f54)+block(vm+0x1f58,8)+block(save+0x8dc,20)+
                                block(0x105884,128)+block(portrait+0x78,40))
            if read_word(shared+0xb64)==52:
                if not before:
                    if read_word(shared+0xba0)!=0 or read_word(shared+0xc48)!=2:
                        raise ValueError('missing initial local duel request')
                    # Initial request only, before the decks or first player are decided.
                    if previous is None or previous[0] != t-1:
                        raise ValueError('no preceding map exit')
                    (out/'map-exit.bin').write_bytes(previous[1])
                    (out/'scene-stack.bin').write_bytes(block(save+0x9b8,132))
                    entry=(b'GXJ1'+block(shared+0x38,4)+block(shared+0xb84,0x48)+
                           block(shared+0xc38,20)+block(save,8)+block(save+0x928,8)+
                           block(save+0xa3c,44)+block(save+0xb00,292))
                    (out/'local-request.bin').write_bytes(entry)
                before.append([t,read_word(shared+0x38),read_word(shared+0xba0),
                               read_word(shared+0xc48),read_word(0x102aa0),read_word(0x1cf6c0),
                               *(read_word(0x1cf72c+4*i) for i in range(7)),
                               *(read_word(0x1cf704+4*i) for i in range(4))])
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
        if before and before[-1][0]==tick-START:
            introduction.append(img.copy())
        if state and state[-1][0]==tick-START:
            frames.append(img.copy())
    if not state or len(frames)!=len(state):
        raise ValueError('no complete duel opening')
    np.save(out/'images.npy',np.array(frames,dtype='<u2'))
    if not before or len(before)!=len(introduction):
        raise ValueError('missing local duel request')
    np.save(out/'janken.npy',np.array(introduction,dtype='<u2'))
    np.savetxt(out/'janken.txt',np.array(before),fmt='%d')
    np.savetxt(out/'states.txt',np.array(state),fmt='%d')
    np.savetxt(out/'timing.txt',np.array(timing),fmt='%d')
    print('captured',len(state),state[0],state[-1])

if __name__=='__main__':
    capture(Path(sys.argv[1]),Path(sys.argv[2]))
