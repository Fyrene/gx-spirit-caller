"""Check the state 52 boundary. No claim about Janken or duel rendering."""
from pathlib import Path
import hashlib,sys

def records(path):
    return Path(path).read_text().splitlines()
oracle=[s for s in records(sys.argv[1]) if s.startswith(('reference ','duel-setup '))]
if hashlib.sha256(('\n'.join(oracle)+'\n').encode()).hexdigest()!='520148eec62ab51c217c5af3546f735e3ef0cb1a44f18b2ac6ab515a319d3db2':
    raise ValueError('different independent scene trace')
setup,=[s for s in oracle if s.startswith('duel-setup ')]
ref={int(s.split()[1]):tuple(map(int,s.split()[2:])) for s in oracle if s.startswith('reference ')}
def check(path):
    log=records(path)
    if [s for s in log if s.startswith('duel-setup ')]!=[setup]:
        raise ValueError((path,'duel request differs'))
    if not any('U69_S0000_FASTINP.bysc' in s for s in log):
        raise ValueError('missing encounter')
    positions={}
    for line in log:
        if line.startswith('map-state '):
            r=list(map(int,line.split()[1:]))
            positions[r[0]]=(r[4],r[5],r[9]&8191,r[1])
    mismatches=[[],[]]
    for t in range(42650,43407):
        if t in ref: expected=ref[t]
        if t not in positions:raise ValueError(('missing map tick',t))
        x,y,phase,pc=positions[t]
        if (x,y,phase)!=expected[2:5]:mismatches[0].append(t)
        if pc!=expected[-1]:mismatches[1].append(t)
    print(path,setup,'position/phase, PC differences',[(len(a),a[:1]) for a in mismatches])
    return positions
if len(sys.argv)!=4 or check(sys.argv[2])!=check(sys.argv[3]):raise ValueError('host disagreement')
