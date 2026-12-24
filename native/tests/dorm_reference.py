"""Fresh EUR boot, observe the map exit and room dispatch independently."""
import hashlib,sys
from pathlib import Path
from ctypes import c_uint32
import numpy as np
from choice_reference import reference, START, choice_keys

def capture(rom):
    keys=choice_keys(0)
    keys.update({t:1 for t in range(15000,25000,90)})
    events={START+t:(v,0,0,0) for t,v in keys.items()}
    states=[]
    hashes=[]
    anchor=hashlib.sha256()
    def observe(tick,lib):
        t=tick-START
        if t<13001: return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('RAM')
        def read(o): return c_uint32.from_address(ram+o).value
        values=[t,read(0x1040ac+0xb64),read(0x1040ac+0xb6c),read(0x1040ac+0x3c),
                read(0x1040ac+0x40),read(0x1c8c40+0xfa8)]
        if not states or states[-1][1:5]!=values[1:5]: print('transition',*values,flush=True)
        states.append(values)
    for tick,img,_ in reference.run(rom,START+20501,events,observe):
        t=tick-START
        if 12729<=t<=13000: anchor.update(img.tobytes())
        if t>13000: hashes.append([hashlib.sha256(s.tobytes()).digest() for s in np.split(img,2)])
    if anchor.hexdigest()!='6a7717e8c2b971004498a0e45a48c9725879db394ad44209d658fd05b047eb58':
        raise ValueError('Centre anchor differs')
    if len(states)!=7500 or len(hashes)!=7500: raise ValueError('missing data')
    for key,a in [('dorm-state',np.asarray(states,dtype='<u4')),('dorm-hash',np.asarray(hashes,dtype='V32'))]:
        print(key,a.shape,hashlib.sha256(a.tobytes()).hexdigest())
        with Path('build/reference/'+key+'.npy').open('xb') as f: np.save(f,a)
if __name__=='__main__': capture(sys.argv[1])
