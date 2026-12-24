"""Frame-locked comparison of the second room visit and free movement."""
import numpy as np
import hashlib

reference=np.load('build/reference/walk.npz')
linux=np.load('build/island-walk.npz')
wine=np.load('build/island.exe-walk.npz')
for key,digest in [
    ('ticks','3bb1a0c7afb91bb7467edfe75ae96d8f378ec4ee014b22bd81f72688d1c2277a'),
    ('frames','27b169a5ede90b941756e53f6fb2a4442e5ae1c2023e30ef14b53014a116fe0f'),
    ('states','024767e211019bd99973d5dfe080cdf67d0f6fe05a18a92a498b9a3217da5cab')]:
    if hashlib.sha256(reference[key].tobytes()).hexdigest()!=digest:
        raise ValueError(('independent fixture',key))
    if not np.array_equal(linux[key],wine[key]):raise ValueError(('different hosts',key))
if not np.array_equal(linux['ticks'],reference['ticks']):raise ValueError('sample ticks')
if linux['frames'].shape!=reference['frames'].shape:raise ValueError('missing screen')
different=linux['frames']!=reference['frames']
pixels=different.reshape(len(different),2,-1).sum(axis=2)
for t,err in zip(reference['ticks'],pixels):print(t,*err)
r=reference['states']
n=linux['states']
if len(set(n[:,0]))!=len(n):raise ValueError('duplicate native states')
lookup={row[0]:row for row in n}
actual=np.asarray([lookup.get(t,[t,-1,-1,-1,-1]) for t in r[:,0]])
fail=(r!=actual).any(axis=1)
print('states different',fail.sum(),'of',len(r),'first',r[fail,0][:1],'missing',(actual[:,1]<0).sum())
for label,a,b in [('room',41999,42465),('map',42493,42650),('movement',42530,42650)]:
    select=(r[:,0]>=a)&(r[:,0]<=b)
    print(label,fail[select].sum(),'of',select.sum(),'last native',actual[select][-1],'reference',r[select][-1])
raise SystemExit(int(bool(different.any() or fail.any())))
