"""Compare the four pending affine writes before and after VBlank.
A logical count may be visible at more than one reference sample."""
from collections import Counter
from pathlib import Path
import hashlib,sys

def records(path,tag):
    return [s for s in Path(path).read_text().splitlines() if s.startswith(tag+' ')]

ref=records(sys.argv[1],'banner')
if hashlib.sha256(('\n'.join(ref)+'\n').encode()).hexdigest()!='827788a88e61b8c6ad411358c8ae641cf4e74e3011baa76a13eca7257510b07f':
    raise ValueError('unexpected EUR banner trace')
def parse(lines):
    for row in lines:
        _,n,*words=row.split()
        if len(words)!=16:raise ValueError(row)
        yield int(n),tuple(map(int,words))

states={}
for tag in ('banner','latched'):
    rows=list(parse(records(sys.argv[2],tag)))
    if [n for n,v in rows]!=list(range(1,105))*2 or rows[:104]!=rows[104:]:
        raise ValueError('missing or inconsistent host sequence: '+tag)
    states[tag]=dict(rows[:104])
counts=Counter()
for n,words in parse(ref):
    before=states['banner'][n]
    after=states['latched'][n]
    if words==before:
        counts['either' if after==before else 'before']+=1
    elif words==after:
        counts['after']+=1
    else:
        raise ValueError((n,words,before,after))
print(len(ref),'independent samples match a complete 16-word snapshot on both hosts',dict(counts))
print('No EUR sample for updates',sorted(set(states['banner'])-{n for n,v in parse(ref)}))
