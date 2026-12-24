import sys,hashlib
def trace(path,kind):
    result={}
    for line in open(path):
        parts=line.split()
        if not parts or parts[0]!=kind:continue
        t=int(parts[1])
        if 25499<=t<=37999:
            if kind=='reference' and parts[2:4]!=['4','2']: raise ValueError((t,parts))
            result[t]=int(parts[5 if kind=='reference' else 2])
    if kind=='reference':
        if not {25499,37999}<=result.keys(): raise ValueError('reference range')
    else:
        raw=open(path).read()
        if not raw.endswith('exit 0\n') or 'BYSC selected /BSC/CH02_9_0.bysc' not in raw or 'map-state 37999 306 ' not in raw:
            raise ValueError('native endpoint')
        if 'map-state 25499 45 ' not in raw:
            raise ValueError('missing native initial state')
    values=[]
    for t in range(25499,38000):
        if t in result: v=result[t]
        elif t==25499: v=int(open(path).read().split('map-state 25499 ')[1].split()[0])
        values.append(v)
    return values
ref=trace(sys.argv[1],'reference')
if hashlib.sha256(repr(ref).encode()).hexdigest()!='854c8f92557c60fed61b8f63d0fd093b536f3b795480f4270e915d414043877a':
    raise ValueError('unexpected independent counter trace')
linux,wine=(trace(p,'state') for p in sys.argv[2:])
if linux!=wine:raise ValueError('host mismatch')
diff=[25499+i for i,(a,b) in enumerate(zip(ref,linux)) if a!=b]
print('PC',len(diff),'/',len(ref),'first',diff[:1],'final',linux[-1],ref[-1])
raise SystemExit(int(bool(diff)))
