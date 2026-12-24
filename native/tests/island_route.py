"""Actual input trace, with frame numbers derived from complete output pairs."""
from pathlib import Path
import os
import hashlib
import numpy as np
import subprocess
import sys
import tempfile
from choice_reference import choice_keys

def run(exe,second,delay):
    keys=choice_keys(second,delay)
    cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
    with tempfile.TemporaryFile() as stream, tempfile.TemporaryFile() as log:
        stream.write(''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(15000)).encode())
        stream.seek(0)
        n=0
        frames=[]
        with subprocess.Popen(cmd,cwd=exe.parent,stdin=stream,stdout=subprocess.PIPE,
                stderr=log,env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_STATE='1')) as p:
            while True:
                data=p.stdout.read(256*384*2)
                if not data: break
                if len(data)!=256*384*2: raise ValueError('short frame')
                if 12613<=n<=12653:
                    frames.append(np.frombuffer(data,"<u2").reshape(384,256))
                n+=1
            code=p.wait()
        log.seek(0)
        lines=log.read().decode(errors='replace').splitlines()
    for s in lines:
        if s.startswith(('Unported','Unsupported','island opened','BYSC selected')): print(s)
    for s in lines[-3:]: print(s)
    if not second and not delay and frames:
        ref=np.load('build/reference/island.npy')
        if hashlib.sha256(ref.tobytes()).hexdigest()!='8d331274fc11f9ebfd45624f3048f9bb8e7cedeaafcb09cb943a4c8121a8229b':
            raise ValueError('unexpected independent reference')
        data=np.asarray(frames)
        diff=(data!=ref[:len(data)]).reshape(len(data),2,-1).sum(axis=2)
        for i,row in enumerate(diff):
            print(i+12613,*row,*(len(np.unique(x)) for x in data[i].reshape(2,-1)))
        np.save('build/'+exe.name+'-frames.npy',data)
    print(exe.name,second,delay,'completed frames',n,'exit',code)

if __name__=='__main__':
    run(Path(sys.argv[1]).resolve(),int(sys.argv[2]),int(sys.argv[3]) if len(sys.argv)>3 else 0)
