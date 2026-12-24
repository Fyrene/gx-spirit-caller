"""Compare the two native targets and independent door samples by logical tick."""
import numpy as np
import hashlib

ref=np.load('build/reference/door.npz')
linux=np.load('build/island-door.npz')
wine=np.load('build/island.exe-door.npz')
for name,digest in (
    ('ticks','3088ca5cc38b260a26d8675c4f0aa9f8ab09e235ee87ba82824598348cde76aa'),
    ('frames','45ccff71d555a628e46bf26f2b8c557634cad3cc77e24c5a92d80b9740e6bb15'),
    ('states','ce7212759781357ee54808a4a05649be1513cde1c155972f4f4b28087f3eafb9')):
    if hashlib.sha256(ref[name].tobytes()).hexdigest()!=digest: raise ValueError(name)
for name in ('ticks','frames','local'):
    if not np.array_equal(linux[name],wine[name]): raise ValueError('host disagreement '+name)
if not np.array_equal(ref['ticks'],linux['ticks']): raise ValueError('sample times')
d=(linux['frames']!=ref['frames']).reshape(len(ref['ticks']),2,-1).sum(axis=2)
for tick,row in zip(ref['ticks'],d): print('pixels',tick,*row)
states=ref['states']
actual=linux['local']
expected=states[(states[:,1]==6)&(states[:,2]>=1)][:,[0,5,4]]
if not np.array_equal(actual[:,0],np.arange(actual[0,0],actual[-1,0]+1)):
    raise ValueError('nonconsecutive room ticks')
if actual[0,0]!=19091: raise ValueError('room entry')
actual=actual[actual[:,0]>=expected[0,0]]
count=min(len(actual),len(expected))
if not np.array_equal(actual[:count,0],expected[:count,0]): raise ValueError('state ticks')
delta=actual[:count,1:]!=expected[:count,1:]
print('room internal step and script PC differences',*delta.sum(axis=0),'of',count)
print('room last tick native',actual[-1,0],'reference',expected[-1,0])
raise SystemExit(int(bool(d.any() or delta.any() or len(expected)!=len(actual))))
