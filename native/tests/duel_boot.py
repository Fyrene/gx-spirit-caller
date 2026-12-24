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
    return clocks,t,boot[t]

reference,t,words=read(sys.argv[1])
for path in sys.argv[2:]:
    clocks,actual,got=read(path)
    if got[2:]!=words[2:] or len(words)!=16: raise ValueError((words,got))
    print(path,'step and 13 fields agree, tick',actual,'vs',t)
    for j,tag in enumerate(('scene','frame','random')):
        diffs=[i for i in range(min(t,actual)+1) if reference[i][j]!=clocks[i][j]]
        print(tag,len(diffs),'first',[(i,reference[i][j],clocks[i][j]) for i in diffs[:1]])
    if path==sys.argv[2]:first=(clocks,actual,got)
    elif (clocks,actual,got)!=first:raise ValueError('native hosts disagree')
