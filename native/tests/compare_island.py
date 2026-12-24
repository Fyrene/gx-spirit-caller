"""Report, never mask, deviations in the same logical frame on each screen."""
from pathlib import Path
import hashlib,sys
import numpy as np

def load(path,digest):
    data=np.load(path)
    if hashlib.sha256(data.tobytes()).hexdigest()!=digest:
        raise ValueError(path)
    return data

def pair(name):
    a,b=[np.load('build/'+e+'-'+name+'.npy') for e in ('island','island.exe')]
    if not np.array_equal(a,b): raise ValueError('Wine and Linux disagree on '+name)
    return a

def compare(state):
    start=12613
    frames=pair('frames')
    rows=pair('state')
    oracle=load(state,'bf6ece54f9c05bb4a1cc43d89f89dc285af6c89fe6ede054b13e4040bc34b4f9')
    centre=load('build/reference/centre-state.npy','f6cdf46b8496d89d3aab4c6b2a9cf9508e34485f461738b505ca96c05961aa88')
    if not np.array_equal(oracle[-101:],centre[:101]): raise ValueError('state overlap')
    oracle=np.concatenate([oracle,centre[101:]])
    ref=np.concatenate([load(Path('build/reference')/p,d) for p,d in [
        ('island.npy','8d331274fc11f9ebfd45624f3048f9bb8e7cedeaafcb09cb943a4c8121a8229b'),
        ('zoom.npy','5906b42b10583712a682338ef582d0ea2196632eaf55603235d385c922cfeaa6'),
        ('centre.npy','6a7717e8c2b971004498a0e45a48c9725879db394ad44209d658fd05b047eb58')]])
    diff=(frames!=ref[:len(frames)]).reshape(len(frames),2,-1).sum(2)
    times=np.arange(start,start+len(diff))
    native=rows[np.searchsorted(rows[:,0],times)]
    expected=oracle[times-11672]
    if not np.array_equal(native[:,0],times) or not np.array_equal(expected[:,0],times):
        raise ValueError('missing state sample')
    fields='pc scrollX scrollY targetX targetY view region flags270 phase highlight goal timer'.split()
    changed=native[:,1:]!=expected[:,1:]
    np.savetxt('build/island-compare.tsv',np.column_stack((times,diff,changed)),fmt='%d',
               header='frame top bottom '+' '.join(fields),comments='',delimiter='\t')
    for name,values in zip(['top','bottom']+fields,np.column_stack((diff,changed)).T):
        fail=times[values!=0]
        print(name,'different frames',len(fail),'first',fail[0] if len(fail) else '-','total',values.sum())
    for lo,hi in [(0,112),(116,len(diff))]:
        print(start+lo,start+hi-1,'pixels',diff[lo:hi].sum(0),'pc disagreements',changed[lo:hi,0].sum())
    print('first 41 pairs',diff[:41].sum(0))
    return int(changed.any() or diff.any())

if __name__=='__main__':
    raise SystemExit(compare(sys.argv[1]))
