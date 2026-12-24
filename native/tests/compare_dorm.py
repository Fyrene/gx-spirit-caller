"""Compare both screens at fixed ticks. Missing frames are not counted as matches."""
from compare_island import load,pair
import numpy as np

ref=load('build/reference/dorm-hash.npy','78b8d7a64254f7a8825002dc5977111d8e581d950568266c7c4ced85ef320cc9')
state=load('build/reference/dorm-state.npy','b26507552de0752c30b05dc77a81a955d944d8a62446125dfe864e29a3b61fdf')
native=pair('dorm-hash')
rows=pair('state')
if not len(native): raise ValueError('invalid sample range')
if len(native)>len(ref):
    print('outside independent coverage',len(native)-len(ref),'later pairs')
    native=native[:len(ref)]
times=np.arange(13001,13001+len(native))
maprows=rows[(rows[:,0]>=13001)&(rows[:,0]<=19090)]
if not np.array_equal(maprows[:,0],times[times<=19090]) or not np.array_equal(state[:len(times),0],times):
    raise ValueError('missing samples')
room_errors=False
for host in ('linux','wine'):
    actual=[]
    with open(f'build/route-{host}.log') as log:
        for line in log:
            if line.startswith('Unsupported '): break
            if line.startswith('room-state '):
                actual.append(list(map(int,line.split()[1:])))
    actual=[r for r in actual if r[0]<=times[-1]]
    expected=state[:len(times)]
    expected=expected[expected[:,1]==6][:,[0,2,3]]
    if len(expected)<5 or not np.array_equal(actual[:5],expected[:5]) or len(actual)!=len(expected):
        raise ValueError(f'{host} room step/result mismatch at entry')
    if host=='linux': baseline=actual
    if actual!=baseline: raise ValueError('native room state divergence')
    for i,name in enumerate(('tick','step','result')):
        failed=expected[np.asarray(actual)[:,i]!=expected[:,i],0]
        room_errors |= bool(len(failed))
        print(host,name,'different',len(failed),'of',len(expected),'first',failed[0] if len(failed) else '-')
diff=native!=ref[:len(native)]
pc=maprows[:,1]!=state[:len(maprows),5]
for key,errors in [('top',diff[:,0]),('bottom',diff[:,1]),('pair',diff.any(axis=1)),('pc',pc)]:
    failed=times[:len(errors)][errors]
    print(key,'different',len(failed),'of',len(errors),'first',failed[0] if len(failed) else '-')
print('reference room entry',state[state[:,1]==6][0,0],'last compared pair',times[-1])
raise SystemExit(int(bool(room_errors or diff.any() or pc.any() or len(native)!=len(ref))))
