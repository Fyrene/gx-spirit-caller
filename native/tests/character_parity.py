"""Compare the full original ov014 step table against a fresh boot of AYXP."""
from ctypes import c_int, string_at
from pathlib import Path
import hashlib
import subprocess
import sys
import tempfile

import numpy as np
import reference
from compare import CASES, START, CHARACTER_KEYS as KEYS

FIRST=6332
LAST=6598

def main(rom,paths):
    events={START+t:(pad,0,0,0) for t,pad in {**CASES["chapter"][1],**KEYS}.items()}
    phases={}
    def observe(tick,lib):
        t=tick-START
        if t<5889 and t not in (-3,0): return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x106000:
            raise ValueError("Missing DS RAM")
        def word(offset):
            return c_int.from_address(ram+offset).value
        if t<5889:
            expected=(2,0,489) if t==-3 else (2,1,490)
            actual=tuple(word(0x1040ac+offset) for offset in (0xb64,0xb6c,0x38))
            if actual!=expected: raise ValueError(("title state, step, counter",actual))
            return
        phases[t]=word(0x1040ac+0x38)
        if word(0x1040ac+0xb64)!=(42 if t<6177 else 4):
            raise ValueError(("unexpected scene",t))
        if t==6177:
            name=string_at(ram+0x104f4c+0xa3d,8)
            looks=word(0x104f4c+0xa64)
            if (name,looks)!=(b"DeSmuMa\0",0x52008442):
                raise ValueError((name,hex(looks)))
    refs={}
    digest=hashlib.sha256()
    for tick,ref,_ in reference.run(rom,START+6178,events,observe):
        t=tick-START
        if t>=5890:
            refs[t]=ref.copy()
            digest.update(ref.tobytes())
    if set(phases.values())!=set(range(FIRST,LAST+1)) or len(refs)!=288:
        raise ValueError("Unexpected reference timing")
    # Input is sampled on logical updates. During card waits the DS can
    # display intermediate VRAM contents. Include every such frame too.
    keys={phases[t]:v for t,v in KEYS.items()}
    stream="".join(f"{keys.get(i,0)}\n" for i in range(FIRST,LAST+1))
    failed=False
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        for exe in map(Path,paths):
            exe=exe.resolve()
            dest=Path(tmp).resolve()/(exe.name+".bin")
            cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),str(dest.relative_to(exe.parent))]
            subprocess.run(cmd,cwd=exe.parent,input=stream.encode(),check=True)
            frames=np.fromfile(dest,"<u2").reshape(LAST-FIRST+1,384,256)
            errors=[]
            for t,ref in refs.items():
                j=phases[t]-FIRST-1 # visible on the next VBlank
                if not 0<=j<len(frames): raise ValueError((t,j))
                diff=(frames[j]!=ref).reshape(2,-1).sum(axis=1)
                if diff.any():
                    errors.append((t,*map(int,diff)))
            print(exe.name,len(refs),"character frames,",len(errors),"different",errors[:8],digest.hexdigest())
            failed |= bool(errors)
    return failed

if __name__=="__main__":
    if len(sys.argv)<3: raise SystemExit("ROM and character executable required")
    raise SystemExit(main(sys.argv[1],sys.argv[2:]))
