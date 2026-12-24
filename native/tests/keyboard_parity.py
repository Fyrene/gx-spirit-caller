"""Compare isolated ov005 from its first update. The oracle boots through CH01."""
from ctypes import c_int
from pathlib import Path
import hashlib
import subprocess
import sys
import tempfile

import numpy as np
import reference
from compare import CASES, START

FIRST=5899
COUNT=202
# The boot reference has the default firmware profile and French settings.
# The first keyboard update at tick 5899 is visible after VBlank at 5900.
PHASE=6336
KEYS={5960:16,5980:1,6000:2,6020:32,6040:128,6060:64}
def sample(t):
    return (KEYS.get(t,0),0,0,0)

def observe(tick,lib):
    if tick!=START+FIRST:
        return
    ram=lib.retro_get_memory_data(2)
    if not ram or lib.retro_get_memory_size(2)<0x1b2240:
        raise ValueError("Missing RAM")
    actual=tuple(c_int.from_address(ram+offset).value for offset in
                 (0x1040ac+0xb64,0x1b1e4c,0x1b1e78,0x1040ac+0x38))
    if actual!=(42,1,1,PHASE):
        raise ValueError(actual)

def main(rom,paths):
    events={START+t:(pad,0,0,0) for t,pad in CASES["chapter"][1].items()}
    events.update({START+t:sample(t) for t in KEYS})
    inputs="".join("%d %d %d %d\n"%sample(t) for t in range(FIRST,FIRST+COUNT))
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        results={}
        for exe in map(Path,paths):
            exe=exe.resolve()
            dest=Path(tmp).resolve()/(exe.name+".bin")
            cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),str(dest.relative_to(exe.parent)),str(PHASE),str(COUNT)]
            if dest.exists(): raise ValueError(dest)
            try:
                subprocess.run(cmd,cwd=exe.parent,input=inputs.encode(),check=True)
                results[exe.name]=np.fromfile(dest,"<u2").reshape(COUNT,384,256)
            finally:
                dest.unlink(missing_ok=True)
        digest=hashlib.sha256()
        errors={key:[] for key in results}
        for index,ref,_ in reference.run(rom,START+FIRST+COUNT+1,events,observe):
            j=index-START-FIRST-1
            if j<0: continue
            digest.update(ref.tobytes())
            for key,frames in results.items():
                diff=(frames[j]!=ref).reshape(2,-1).sum(axis=1)
                if diff.any():
                    errors[key].append((j+FIRST+1,*map(int,diff)))
        for key,rows in errors.items():
            print(key,COUNT,"keyboard frames,",len(rows),"different",rows[:8],digest.hexdigest())
        return any(errors.values())
if __name__=="__main__":
    if len(sys.argv)<3: raise SystemExit("ROM and at least one keyboard test executable required")
    raise SystemExit(main(sys.argv[1],sys.argv[2:]))
