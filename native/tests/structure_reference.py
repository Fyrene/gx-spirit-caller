"""Observe EUR script, camera and movement without retaining additional screens."""
from ctypes import c_uint32
from pathlib import Path
import hashlib
import sys
import numpy as np
from choice_reference import choice_keys,START,reference


def capture(rom):
    rows=[]
    def observe(tick,lib):
        t=tick-START
        if t<11672: return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d42c8:
            raise ValueError("No overlay memory")
        def word(offset):
            return c_uint32.from_address(ram+offset).value
        view=(0x238,0x23c,0x26c,0x270,0x2a0,0x2a4,0x2ac,0x2b0,0x2bc,0x2c0,0x2c4)
        rows.append([t,word(0x1c8c40+0xfa8),*(word(0x1d4000+i) for i in view)])
    events={START+t:(pad,0,0,0) for t,pad in choice_keys(0).items()}
    for _ in reference.run(rom,START+12830,events,observe): pass
    return np.asarray(rows,dtype='<u4')


if __name__=='__main__':
    path=Path('build/reference/structure-state.npy')
    rows=capture(sys.argv[1]) if len(sys.argv)>1 else np.load(path)
    digest=hashlib.sha256(rows.tobytes()).hexdigest()
    if digest!='bf6ece54f9c05bb4a1cc43d89f89dc285af6c89fe6ede054b13e4040bc34b4f9':
        raise ValueError(digest)
    if len(sys.argv)>1: np.save(path,rows)
    for t in (11672,12613,12614,12615,12631,12646,12653):
        row=list(map(int,rows[t-11672]))
        print(t,'PC',row[1],'origin',row[2]>>12,row[3]>>12,'view',row[6],
              'region',row[7]>>5&15,'fade',row[9]>>13&255,'movement',row[11]&255)
