"""Private, independent observations from the area transition to the academy."""
from choice_reference import reference, START, choice_keys
from pathlib import Path
from ctypes import c_uint32
import hashlib,sys
import numpy as np

def capture(rom):
    events={START+t:(v,0,0,0) for t,v in choice_keys(0).items()}
    anchor=hashlib.sha256()
    frames=[]
    states=[]
    def observe(tick,lib):
        t=tick-START
        if t<12729: return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800: raise ValueError('missing RAM')
        def read(off): return c_uint32.from_address(ram+off).value
        fields=(0x238,0x23c,0x26c,0x270,0x2a0,0x2a4,0x2ac,0x2b0,0x2bc,0x2c0,0x2c4)
        states.append([t,read(0x1c8c40+0xfa8),*[read(0x1d4000+x) for x in fields]])
    for tick,img,_ in reference.run(rom,START+13001,events,observe):
        t=tick-START
        if 12654<=t<=12728: anchor.update(img.tobytes())
        if t>=12729: frames.append(img.copy())
    if anchor.hexdigest()!='5906b42b10583712a682338ef582d0ea2196632eaf55603235d385c922cfeaa6':
        raise ValueError('independent zoom reference diverged')
    if len(frames)!=272 or len(states)!=272: raise ValueError(len(frames))
    for name,a in [('centre',np.asarray(frames)),('centre-state',np.asarray(states,dtype='<u4'))]:
        print(name,a.shape,hashlib.sha256(a.tobytes()).hexdigest())
        with Path('build/reference/'+name+'.npy').open('xb') as f: np.save(f,a)
if __name__=='__main__': capture(sys.argv[1])
