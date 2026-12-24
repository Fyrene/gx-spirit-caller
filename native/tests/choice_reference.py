"""Verify AYXP screen hashes and compare cursor motion with isolated native runs."""
import hashlib
import numpy as np
import sys
from pathlib import Path
import subprocess
from ctypes import c_uint32
from compare import CASES, START
import reference

HASHES=["e49da49335d77f0a7d6853fc85c6d91ff5bab37bd5e2d86680fd3b0fc8b73620",
            "6e68135410db683c7e5ec9813ea53de819670d8a168e086383b4c6af7039db9b"]

def choice_keys(second,delay=0):
    keys=dict(CASES["character"][1])
    keys.update({i:1 for i in range(6450,15000,90)})
    if second:
        keys[11710]=128
    if delay:
        keys[11760+delay]=keys.pop(11760)
    return keys

def run(rom,second):
    keys=choice_keys(second)
    frames=[]
    states=[]
    events={START+t:(pad,0,0,0) for t,pad in keys.items()}
    phases=[]
    pcs=[]
    selected=[]
    cursor=[]
    def observe(tick,lib):
        t=tick-START
        if t<11650: return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1c9d58:
            raise ValueError("No overlay memory")
        def word(offset):
            return c_uint32.from_address(ram+offset).value
        base=0x1c758c
        if word(base+0x1a4)!=0x021ad660:
            raise ValueError("unexpected window callback")
        raw=word(base+0x2a8)
        if 11672<=t<=11804:
            states.append((word(0x1c8c40+0xfa8),raw>>24,(raw>>12)&15))
        if 11709<=t<=11727:
            cursor.append((t,word(base+0x188),(word(base+0x2a4)>>13)&255))
        for values,current in [(phases,raw>>24),(selected,(raw>>12)&15),(pcs,word(0x1c8c40+0xfa8))]:
            if not values or current!=values[-1][1]:
                values.append((t,current))
    digest=hashlib.sha256()
    for tick,img,_ in reference.run(rom,START+11820,events,observe):
        if 11672<=tick-START<=11804:
            digest.update(img.tobytes())
            frames.append(img.copy())
    expected_phases=[(11650,0),(11672,2),(11675,3),(11685,4),(11760,5),
                     (11792,6),(11803,7),(11804,8)]
    changes=[(11650,0),(11672,1)]+([(11710,2)] if second else [])
    branches=[(11650,66),(11671,67),(11672,71),(11805,72)]
    branches+=([(11806,105),(11807,108),(11808,111)] if second else [(11806,79),(11807,82)])
    if (phases,selected,pcs,digest.hexdigest())!=(expected_phases,changes,branches,HASHES[second]):
        raise ValueError((phases,selected,pcs,digest.hexdigest()))
    dest=Path("build/reference")
    dest.mkdir(exist_ok=True,parents=True)
    np.savez_compressed(dest/f"choice-{second}.npz",frames=frames,states=states)
    if second:
        for path in sys.argv[3:]:
            exe=Path(path).resolve()
            cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe)]
            output=subprocess.check_output(cmd,cwd=exe.parent,text=True)
            actual=[tuple(map(int,line.split()[1:])) for line in output.splitlines()
                    if line.startswith("cursor ")]
            if actual!=cursor:
                raise ValueError((exe.name,actual,cursor))
            print(exe.name,"cursor Y and interpolation timer match",len(cursor),"samples")
    print("second",second,"phases",phases,"selections",selected,"PC",pcs,"SHA256",digest.hexdigest(),flush=True)

if __name__=="__main__":
    run(sys.argv[1],int(sys.argv[2]))
