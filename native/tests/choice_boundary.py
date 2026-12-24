"""Normal input through four original scripts. Pending view reload must stop."""
from pathlib import Path
import os
import subprocess
import sys
from compare import CASES

def run(path):
    exe=Path(path).resolve()
    cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),"--trace"]
    keys=dict(CASES["character"][1])
    keys.update({t:1 for t in range(6450,15000,90)})
    stream="".join(f"{keys.get(t,0)} 0 0 0\n" for t in range(15000))
    p=subprocess.run(cmd,cwd=exe.parent,input=stream.encode(),env=dict(os.environ,GX_OWNER="DeSmuME"),
                     stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,timeout=600)
    lines=p.stderr.decode().splitlines()
    scripts=[line for line in lines if line.startswith("BYSC selected")]
    expected=["BYSC selected /BSC/CH01_"+key+".bysc" for key in ("1_0","1_1","2_0","3_0")]
    if (scripts!=expected or p.returncode!=11 or lines[-1]!="Unported trigger branch func_ov011_021ce324"
        or sum(line.startswith("VM started handle=") for line in lines)!=4):
        raise RuntimeError((scripts,p.returncode,lines[-8:]))
    print(exe.name,"four scripts,",lines[-1])

if __name__=="__main__":
    if len(sys.argv)<2: raise SystemExit("program path required")
    for path in sys.argv[1:]: run(path)
