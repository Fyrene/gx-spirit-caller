"""Retain only new frames after the independent island sample."""
from choice_reference import reference, START, choice_keys
from pathlib import Path
import hashlib, sys
import numpy as np

def capture(rom):
    events={START+t:(pad,0,0,0) for t,pad in choice_keys(0).items()}
    frames=[]
    anchor=hashlib.sha256()
    for tick,img,_ in reference.run(rom,START+12729,events):
        t=tick-START
        if 12613<=t<=12653: anchor.update(img.tobytes())
        if t>=12654: frames.append(img.copy())
    if anchor.hexdigest()!='8d331274fc11f9ebfd45624f3048f9bb8e7cedeaafcb09cb943a4c8121a8229b' or len(frames)!=75:
        raise ValueError('independent island reference diverged')
    a=np.asarray(frames)
    print(a.shape,hashlib.sha256(a.tobytes()).hexdigest())
    path=Path('build/reference/zoom.npy')
    with path.open('xb') as f: np.save(f,a)
if __name__=='__main__':
    capture(sys.argv[1])
