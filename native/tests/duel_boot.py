"""Compare boot storage after the first real overlay 2 callback, and the full clock history."""
from pathlib import Path
import sys

def read(path):
    clocks={}
    boot={}
    for line in Path(path).read_text().splitlines():
        if line.startswith(('clock ','boot ')):
            tag,t,*words=line.split()
            dst=clocks if tag=='clock' else boot
            if int(t) in dst: raise ValueError((path,t))
            dst[int(t)]=list(map(int,words))
    t=next(t for t,r in boot.items() if r[2]==1)
    if not all(i in clocks for i in range(t+1)):raise ValueError('clock gap')
    return clocks,t,boot[t],next(((i,r) for i,r in boot.items() if r[2]==2),None)

reference,t,words,board=read(sys.argv[1])
for index,path in enumerate(v for v in sys.argv[2:] if v!='--board'):
    clocks,actual,got,loaded=read(path)
    if got[2:]!=words[2:] or len(words)!=16: raise ValueError((words,got))
    print(path,'step and 13 fields agree, tick',actual,'vs',t)
    for j,tag in enumerate(('scene','frame','random')):
        diffs=[i for i in range(min(t,actual)+1) if reference[i][j]!=clocks[i][j]]
        print(tag,len(diffs),'first',[(i,reference[i][j],clocks[i][j]) for i in diffs[:1]])
    if '--board' in sys.argv:
        lines=Path(path).read_text().splitlines()
        stops=[s for s in lines if s.startswith('Unbound duel step')]
        if stops!=['Unbound duel step 2 at func_ov002_0229a98c'] or lines[-1]!='exit 11':
            raise ValueError((path,stops,lines[-1]))
        last=max(clocks)
        if last<=actual or not any(s.startswith(f'boot {last} ') and s.split()[4]=='2' for s in lines):
            raise ValueError('second step did not advance to index two')
        if board is None or loaded is None or loaded[0]!=last or loaded[1][2:]!=board[1][2:]:
            raise ValueError(('board fields',board,loaded))
        print('index 2 and 13 fields agree, explicit stop',last,'vs',board[0])
    if index==0:first=(clocks,actual,got)
    elif (clocks,actual,got)!=first:raise ValueError('native hosts disagree')
