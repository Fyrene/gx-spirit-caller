"""Replay a fixed input stream on both machines. No frame searching or rescaling."""
import argparse
import os
import hashlib
from pathlib import Path
import subprocess
import tempfile
import numpy as np
import reference

# EUR fresh boot. First visible title fade is retro_run 523 (zero based).
# The native target starts with two black setup frames, without the boot logos.
START=521
CASES={"portrait":(1530,{40:1,110:1,1039:1,1379:1}),"sea":(1042,{40:1,110:1,1039:1}),"title": (820, {720:1}), "skip": (210, {40:1,110:1}), "touch":(210,{})}

CASES["crossing"]=(4329,{t:1 for t in (40,110,1039,1379,1829,2329,2879,3379,3879)})

CASES["chapter"]=(5875,{**CASES["crossing"][1],**{t:1 for t in range(4410,5875,90)}})

CHARACTER_KEYS={5937:2,5947:1,5960:8,5962:1,6040:128,6050:16,6060:1,
                6080:128,6090:1,6110:8,6120:1,6150:1}
CASES["character"]=(6250,{**CASES["chapter"][1],**CHARACTER_KEYS})

def compare(args):
    count,keys=CASES[args.case]
    events={START+t:(pad,0,0,0) for t,pad in keys.items()}
    if args.case=="touch":
        events={START+40:(0,1,5,5),START+110:(0,1,128,88)}
    path=Path(args.exe).resolve()
    cmd=(["wine"] if path.suffix==".exe" else [])+[str(path),"--trace"]
    digest=hashlib.sha256()
    errors=np.zeros(2,dtype=np.int64)
    wrong=0
    dest=Path("build/reference").resolve()
    dest.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryFile() as inputs:
        for tick in range(count):
            inputs.write(("%d %d %d %d\n"%events.get(START+tick,(0,0,0,0))).encode())
        inputs.seek(0)
        with subprocess.Popen(cmd,cwd=path.parent,env=dict(os.environ,GX_OWNER="DeSmuME") if args.case=="character" else None,stdin=inputs,stderr=subprocess.PIPE,stdout=subprocess.PIPE) as port:
            for index,expected,state in reference.run(args.rom,START+count,events):
                if index<START or index>=START+count:
                    continue
                actual=np.frombuffer(port.stdout.read(256*384*2),"<u2").reshape(384,256)
                digest.update(expected.tobytes())
                diff=(actual!=expected).reshape(2,-1).sum(axis=1)
                if diff.any():
                    if not wrong:
                        print("first difference",index-START,"top/bottom",diff)
                        np.savez_compressed(dest/(args.case+"-first.npz"),actual=actual,
                                            expected=expected,tick=index-START)
                    wrong+=1
                    errors+=diff
            log=port.stderr.read().decode().strip().splitlines()
            if "map sprite sets=5 sequences=25" not in log:
                raise RuntimeError(log)
            if args.case=="character":
                for expected in ("character return state=4 name=DeSmuMa looks=52008442",
                                 "BYSC selected /BSC/CH01_1_1.bysc"):
                    if expected not in log: raise RuntimeError((expected,log))
            if not state or any(line not in log for line in state):
                raise RuntimeError((state,log))
            print(state)
            if port.stdout.read(1) or port.wait():
                raise RuntimeError("native trace failed")
    print(args.case,count,"frames, different",wrong,"pixels top/bottom",errors,
          "reference SHA256",digest.hexdigest())
    return bool(wrong)

if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("rom")
    parser.add_argument("exe")
    parser.add_argument("case",choices=CASES)
    raise SystemExit(compare(parser.parse_args()))
