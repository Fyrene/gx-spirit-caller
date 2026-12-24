"""Drive the game entry point and compare BYSC state separately from scanout."""
from pathlib import Path
import hashlib
import os
import subprocess
import sys
import tempfile
import numpy as np
from choice_reference import HASHES, choice_keys


def replay(path, second, delay=0):
    exe=Path(path).resolve()
    keys=choice_keys(second,delay)
    cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),"--trace"]
    frames=[]
    with tempfile.TemporaryFile() as inputs, tempfile.TemporaryFile() as log:
        inputs.write("".join(f"{keys.get(t,0)} 0 0 0\n" for t in range(15000)).encode())
        inputs.seek(0)
        with subprocess.Popen(cmd,cwd=exe.parent,stdin=inputs,stdout=subprocess.PIPE,stderr=log,
                              env=dict(os.environ,GX_OWNER="DeSmuME",GX_TRACE_STATE="1")) as proc:
            for tick in range(15000):
                buf=proc.stdout.read(256*384*2)
                if not buf: break
                if 11672<=tick<=11804:
                    frames.append(np.frombuffer(buf,"<u2").reshape(384,256))
            code=proc.wait()
        log.seek(0)
        lines=log.read().decode().splitlines()
    states={}
    for line in lines:
        if line.startswith("state "):
            t,pc,phase,value=map(int,line.split()[1:])
            states[t]=(pc,phase,value)
    scripts=[s.split("/")[-1] for s in lines if s.startswith("BYSC selected")]
    stop=[s for s in lines if s.startswith(("Unsupported","Unported"))]
    print(exe.name,second,delay,scripts,code,stop,flush=True)
    if scripts[:4]!=["CH01_"+key+".bysc" for key in ("1_0","1_1","2_0","3_0")]:
        raise ValueError(scripts)
    for t,expected in [(11672,71),(11804+delay,71),(11805+delay,72),(11806+delay,105 if second else 79)]:
        if states.get(t,(None,))[0]!=expected:
            raise ValueError((t,expected,states.get(t),lines[-5:]))
    if code!=11 or stop!=["Unported trigger branch func_ov011_021ce324"] or not any(pc==146 for pc,_,_ in states.values()) or any("runtime error:" in x for x in lines):
        raise RuntimeError(lines[-5:])
    if delay: return
    target=Path("build/reference")
    with np.load(target/f"choice-{second}.npz") as oracle:
        ref=oracle["frames"]
        if hashlib.sha256(ref.tobytes()).hexdigest()!=HASHES[second]:
            raise ValueError("reference digest mismatch")
        actual=np.stack(frames)
        delta=(actual!=ref).reshape(133,2,-1).sum(axis=2)
        wrong=np.flatnonzero(delta.any(axis=1))
        changes=[(11672+i,states.get(11672+i),tuple(map(int,row))) for i,row in enumerate(oracle["states"])
                 if states.get(11672+i)!=tuple(row)]
    print("first state mismatch (native, DS)",changes[:1],"first pixel mismatch",
          (11672+int(wrong[0]),delta[wrong[0]].tolist()) if len(wrong) else None,
          "different frames",len(wrong),"top/bottom",delta.sum(axis=0).tolist())
    np.savez_compressed(target/f"native-{exe.name}-{second}.npz",frames=actual,delta=delta)
    return not changes and not len(wrong)


if __name__=="__main__":
    exact=replay(sys.argv[1],int(sys.argv[2]),int(sys.argv[3]))

    if exact is False and "--report" not in sys.argv: raise SystemExit(1)
