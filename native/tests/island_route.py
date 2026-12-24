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
    limit=15000 if second or delay else 25000
    keys.update({i:1 for i in range(15000,limit,90)})
    cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
    with tempfile.TemporaryFile() as stream, tempfile.TemporaryFile() as log:
        stream.write(''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(limit)).encode())
        stream.seek(0)
        n=0
        frames=[]
        hashes=[]
        with subprocess.Popen(cmd,cwd=exe.parent,stdin=stream,stdout=subprocess.PIPE,
                stderr=log,env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_STATE='1',GX_TRACE_MAP='1')) as p:
            while True:
                data=p.stdout.read(256*384*2)
                if not data: break
                if len(data)!=256*384*2: raise ValueError('short frame')
                if 12613<=n<=13000:
                    frames.append(np.frombuffer(data,"<u2").reshape(384,256))
                if n>13000 and not second and not delay:
                    half=len(data)//2
                    hashes.append([hashlib.sha256(data[:half]).digest(),hashlib.sha256(data[half:]).digest()])
                n+=1
            code=p.wait()
        log.seek(0)
        lines=log.read().decode(errors='replace').splitlines()
    for s in lines:
        if s.startswith(('room-local ','room-state ','Unbound state ','area opened ','map-random ','placement ','Unported','Unsupported','Invalid BGDT','island opened','BYSC selected','navigation ','island clock ','state 11806 ','state 12615 ','map mask=')): print(s)
    for s in lines[-3:]: print(s)
    if not second and not delay and frames:
        ref=np.load('build/reference/island.npy')
        if hashlib.sha256(ref.tobytes()).hexdigest()!='8d331274fc11f9ebfd45624f3048f9bb8e7cedeaafcb09cb943a4c8121a8229b':
            raise ValueError('unexpected independent reference')
        data=np.asarray(frames)
        zoom=np.load('build/reference/zoom.npy')
        if hashlib.sha256(zoom.tobytes()).hexdigest()!='5906b42b10583712a682338ef582d0ea2196632eaf55603235d385c922cfeaa6':
            raise ValueError('unexpected independent zoom')
        centre=np.load('build/reference/centre.npy')
        if hashlib.sha256(centre.tobytes()).hexdigest()!='6a7717e8c2b971004498a0e45a48c9725879db394ad44209d658fd05b047eb58':
            raise ValueError('unexpected independent centre reference')
        ref=np.concatenate((ref,zoom,centre))
        rows=[list(map(int,s.split()[1:])) for s in lines if s.startswith("map-state ")]
        np.save('build/'+exe.name+'-state.npy',np.asarray(rows,dtype='<u4'))
        diff=(data!=ref[:len(data)]).reshape(len(data),2,-1).sum(axis=2)
        for i,row in enumerate(diff):
            print(i+12613,*row,*(len(np.unique(x)) for x in data[i].reshape(2,-1)))
        np.save('build/'+exe.name+'-frames.npy',data)
        np.save('build/'+exe.name+'-dorm-hash.npy',np.asarray(hashes,dtype='V32'))
    print(exe.name,second,delay,'completed frames',n,'exit',code)
    if second and not delay:
        assert 'state 11806 105 8 2' in lines
    if not second and delay==17:
        assert "state 11806 71 5 1" in lines and "state 11823 79 8 1" in lines
    if not second and not delay:
        assert len(frames)>=112 and n>=12725
        assert not diff[:33,0].any()
        assert 'state 11806 79 8 1' in lines and 'state 12615 146 8 1' in lines
        assert 'island opened area=2 player=53,149 scroll=0,53 mask=2' in lines
        assert 'navigation area=1 from=2 spot=1 goal=4 length=408730 time=0' in lines
        assert 'navigation area=1 from=1 spot=1 goal=5 length=408730 time=4096' in lines
        assert 'island clock start=0 cost=8 end=8' in lines
        assert n>=12863 and 'area opened area=1 player=57,342 spot=2 buildings=3 rng=6b26298a21f2ca25' in lines
        assert 'navigation area=1 from=1 spot=1 goal=7 length=871957 time=4096' in lines
        assert 'island clock start=8 cost=26 end=34' in lines
        assert 'state 12861 147 8 1' in lines
        assert n>=15000 and 'BYSC selected /BSC/CH02_2_0.bysc' in lines
        assert 'BYSC selected /BSC/CH02_4_0.bysc' in lines
        assert 'area opened area=2 player=345,344 spot=1 buildings=5 rng=94f11bc7ac04f1fa' in lines
        assert n==limit and code==0
        assert 'room-state 19091 0 1' in lines and 'room-state 19095 1 1' in lines
        assert 'BYSC selected /BSC/CH02_5_0.bysc' in lines
        local=[list(map(int,s.split()[1:])) for s in lines if s.startswith('room-local ')]
        assert any(step==8 and pc>0 for tick,step,pc in local)
        assert [limit-1,1,0] in local
        assert not any(s.startswith(('Unsupported','Unported','Unbound')) for s in lines)

if __name__=='__main__':
    run(Path(sys.argv[1]).resolve(),int(sys.argv[2]),int(sys.argv[3]) if len(sys.argv)>3 else 0)
