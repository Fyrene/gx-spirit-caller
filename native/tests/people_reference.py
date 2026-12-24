"""Observe EUR RNG, duelist records and people in the test core only."""
from choice_reference import reference, START, HASHES, choice_keys
from ctypes import c_uint32
from pathlib import Path
import hashlib,sys
import numpy as np

def capture(rom):
    anchor=hashlib.sha256()
    keys={START+t:(v,0,0,0) for t,v in choice_keys(0).items()}
    rows=[]
    def observe(tick,lib):
        t=tick-START
        if not (220<=t<320 or 6190<=t<6250 or t>=9800): return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('missing memory')
        def word(offset):
            return c_uint32.from_address(ram+offset).value
        syswork=0x104f4c+12
        people=0x1d4660
        seed=word(0x102c64)+(word(0x102c68)<<32)
        slots=[word(people+i*40+24) for i in range(10)]
        shown=sum((v>>6)&1 for v in slots[1:])
        present=sum((v>>7)&1 for v in slots[1:])
        total=word(syswork+0x8f8)&255
        rows.append([t,seed,shown,present,total,word(syswork+0x91c),word(syswork+0x920),
                     word(people),word(people+4),word(people+8),word(0x1d403c+0x264),word(0x1c8c40+0xfc0)&0x3ffff,word(0x1c8c40+0xfa8),
                     *[word(syswork+i*24+8)&0x1ffff for i in range(86)]])
    for tick,img,_ in reference.run(rom,START+12850,keys,observe):
        if 11672<=tick-START<=11804: anchor.update(img.tobytes())
    if anchor.hexdigest()!=HASHES[0]: raise ValueError('choice anchor mismatch')
    path=Path('build/reference')
    path.mkdir(exist_ok=True,parents=True)
    np.save(path/'people.npy',np.asarray(rows,dtype='<u8'))
    prev=None
    for row in rows:
        if row[1:7]!=prev:
            print(row[0],hex(row[1]),*row[2:7])
            prev=row[1:7]

if __name__=='__main__': capture(sys.argv[1])
