"""Verify full RGB555 frame pairs against pinned independent EUR replay hashes."""
from pathlib import Path
import hashlib
import subprocess
import sys
import tempfile
from compare import CASES

def verify(exe,case,digest):
    count,keys=CASES[case]
    events={t:(v,0,0,0) for t,v in keys.items()}
    if case=='touch':
        events={40:(0,1,5,5),110:(0,1,128,88)}
    cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
    sha=hashlib.sha256()
    with tempfile.TemporaryFile() as stream, tempfile.TemporaryFile() as log:
        for t in range(count):
            stream.write(('%d %d %d %d\n'%events.get(t,(0,0,0,0))).encode())
        stream.seek(0)
        with subprocess.Popen(cmd,cwd=exe.parent,stdin=stream,stdout=subprocess.PIPE,stderr=log) as p:
            for t in range(count):
                data=p.stdout.read(256*384*2)
                if len(data)!=256*384*2: raise ValueError((case,t,len(data)))
                sha.update(data)
            if p.stdout.read(1) or p.wait(): raise RuntimeError(case)
    print(exe.name,case,count,sha.hexdigest(),sha.hexdigest()==digest,flush=True)
    return sha.hexdigest()==digest

if __name__=='__main__':
    exe=Path(sys.argv[1]).resolve()
    checks=[verify(exe,case,digest) for digest,case in
            (line.split() for line in Path('baseline.sha256').read_text().splitlines())]
    raise SystemExit(0 if len(checks)==7 and all(checks) else 1)
