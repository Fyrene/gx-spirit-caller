"""Functional test only. Pixel comparisons are separate and remain strict."""
import os
from pathlib import Path
import subprocess
import sys
from compare import CASES, CHARACTER_KEYS

def check(path,delay):
    exe=Path(path).resolve()
    events=dict(CASES["chapter"][1])
    events.update({t+delay:key for t,key in CHARACTER_KEYS.items()})
    stream="".join(f"{events.get(t,0)} 0 0 0\n" for t in range(6450+delay))
    cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),"--trace"]
    proc=subprocess.run(cmd,cwd=exe.parent,input=stream.encode(),env=dict(os.environ,GX_OWNER="DeSmuME"),
                        stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,timeout=300)
    lines=proc.stderr.decode().splitlines()
    if proc.returncode:
        raise RuntimeError((proc.returncode,lines[-8:]))
    markers=["BYSC selected /BSC/CH01_1_0.bysc","VM started handle=",
             "character begin frame=","character return state=4 name=DeSmuMa looks=52008442",
             "map position=80,318 stride=2","BYSC selected /BSC/CH01_1_1.bysc","VM started handle="]
    matches=[]
    for line in lines:
        if markers and line.startswith(markers[0]):
            matches.append(line)
            markers.pop(0)
    if markers or matches[1]==matches[-1]:
        raise RuntimeError((markers,lines[-12:]))
    print(exe.name,delay,"extra keyboard ticks,",matches[3],matches[-1])

if __name__=="__main__":
    if len(sys.argv)<2: raise SystemExit("expected program paths")
    for path in sys.argv[1:]:
        for delay in (0,17): check(path,delay)
