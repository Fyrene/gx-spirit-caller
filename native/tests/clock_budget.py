"""Count skipped increments by the previous scene, through seed selection.
This is a diagnostic, not an oracle for the application."""
from collections import Counter,defaultdict
from pathlib import Path
import hashlib,struct,sys

def observe(path,ref):
    tag='opponent' if ref else 'duel-stage'
    clocks={}
    reads=defaultdict(list)
    pending=[]
    stop=None
    initial_rng=None
    reset=None
    events=[]
    prior=None
    for line in Path(path).read_text().splitlines():
        if line.startswith(('read-open ','read-hit ','foreground files=')):
            pending.append(line)
        if line.startswith('clock '):
            _,tick,scene,frame,rng=line.split()
            t=int(tick)
            if t in clocks:raise ValueError((path,t))
            clocks[t]=int(scene),int(frame)
            if scene=='52' and initial_rng is None:initial_rng=int(rng)
            if scene=='52' and reset is None and int(rng)!=initial_rng:
                reset=(t,int(frame),int(rng))
            if scene=='52' and prior is not None and prior!=int(rng):
                events.append((t,int(frame),prior,int(rng)))
            prior=int(rng) if scene=='52' else None
            if pending:reads[t]=pending
            pending=[]
        if stop is None and line.startswith(tag+' ') and line.split()[2]=='2':
            stop=int(line.split()[1])-1
        if ref and line.startswith('shuffle '):digest=line.split()[2]
    if stop is None or any(i not in clocks for i in range(stop+1)):raise ValueError(path)
    seed=clocks[stop][1]&65535
    setup=Path('build/replay/native/build/duel-start.bin').read_bytes()
    if len(setup)!=560:raise ValueError('setup length')
    if ref:
        if hashlib.sha256(struct.pack('<I',seed)+setup[4:556]).hexdigest()!=digest:
            raise ValueError('EUR setup hash')
    elif struct.unpack_from('<I',setup)[0]!=seed:raise ValueError('native counter not used')
    pauses={}
    for i in range(1,stop+1):
        step=clocks[i][1]-clocks[i-1][1]
        if step not in (0,1):raise ValueError((path,i,step))
        if not step:pauses[i]=clocks[i-1][0]
    print("first RNG change in state 52",reset)
    for tick,count,before,after in events[:3]:
        print("scene 52 RNG",tick,"counter",count,"from",before,"to",after)
    if not events or events[0][3]!=seed+1: raise ValueError("unexpected second seed")
    print(path,'seed',seed,'before step 2 at',stop+1,'holds',len(pauses))
    return clocks,stop,pauses,reads

r,t,rp,_=observe(sys.argv[1],True)
for name in sys.argv[2:]:
    h,u,hp,reads=observe(name,False)
    if u!=t or r[0]!=h[0]:raise ValueError('different trace boundaries')
    # End of the last stretch of identical counters before the seed.
    same=max(i for i in range(t+1) if r[i][1]==h[i][1])
    a=Counter(s for i,s in rp.items() if i>same)
    b=Counter(s for i,s in hp.items() if i>same)
    print('last equal tick',same,'then EUR',dict(a),'native',dict(b))
    if sum(a.values())-sum(b.values())!=h[t][1]-r[t][1]:raise ValueError('hold accounting')
    miss=next((i for i in range(same+1,t+1) if i in rp and i not in hp),None)
    if miss is not None:
        print('next EUR-only hold',miss)
        for i in range(miss, max(miss-12,0),-1):
            if i in reads:break
        for i in range(i,miss+1):
            for row in reads[i]:print(i,row)
