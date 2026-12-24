"""Negative test for the first unlinked scene. Never accept silent progress."""
import subprocess
import sys
from pathlib import Path
from compare import CASES

exe=Path(sys.argv[1]).resolve()
frames,buttons=CASES["chapter"]
stream="".join(f"{buttons.get(t,0)} 0 0 0\n" for t in range(frames+10))
cmd=(["wine"] if exe.suffix==".exe" else [])+[str(exe),"--trace"]
result=subprocess.run(cmd,cwd=exe.parent,input=stream.encode(),stdout=subprocess.DEVNULL,
                      stderr=subprocess.PIPE,timeout=240)
last=result.stderr.decode().splitlines()[-1]
if result.returncode!=11 or last!="Unbound state 42 (Ov014_RunCharaMakeScene), banks 5/14":
    raise SystemExit(f"unexpected stop {result.returncode} {last}")
print(exe.name,last)
