"""Only retain the missing portion of the private independent reference."""
import hashlib
import sys
from pathlib import Path
import numpy as np
from choice_reference import reference, START, HASHES, choice_keys

def capture(rom):
    early=hashlib.sha256()
    frames=[]
    events={START+t:(pad,0,0,0) for t,pad in choice_keys(0).items()}
    for tick,image,_ in reference.run(rom,START+12654,events):
        t=tick-START
        if 11672<=t<=11804: early.update(image.tobytes())
        if t>=12613: frames.append(image.copy())
    if early.hexdigest()!=HASHES[0] or len(frames)!=41:
        raise ValueError('independent run diverged before island')
    path=Path('build/reference')
    path.mkdir(exist_ok=True,parents=True)
    a=np.asarray(frames)
    print(a.shape, a.dtype, hashlib.sha256(a.tobytes()).hexdigest())
    np.save(path/'island.npy',a)
if __name__=='__main__':
    capture(sys.argv[1])
