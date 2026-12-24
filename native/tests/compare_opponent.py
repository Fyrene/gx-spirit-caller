"""Check isolated deck loader outputs against an independent EUR capture."""
from pathlib import Path
from hashlib import sha256
import sys

def digest(payload):
    return sha256(payload).hexdigest()

lines=[line for line in Path(sys.argv[1]).read_text().splitlines() if line.startswith('opponent ')]
if digest(('\n'.join(lines)+'\n').encode())!='2d5ce37ae81faae423168599d004b31a44ab1fb0f4514954e080ef2b2907bc4e':
    raise ValueError('unexpected opponent reference sequence')
_,tick,stage,level,deck,name=lines[2].split()
for host in ('linux','win'):
    buf=Path('build/loaded-deck-123.'+host).read_bytes()
    if len(buf)!=290 or digest(buf[:264])!=deck or digest(buf[264:])!=name:
        raise ValueError(host+' deck or name mismatch')
    print(host,'isolated deck and padded French name agree with EUR at',tick,'stage',stage,'level',level)

if len(sys.argv)>2:
    import struct
    record=struct.Struct('<III264s26s')
    if len(sys.argv)!=4:
        raise ValueError('expected Linux and Wine logs')
    root=Path('build/replay/native/build')
    for path,folder in zip(sys.argv[2:],(root,root/'win64')):
        log=Path(path).read_text().splitlines()
        if log.count('Unbound encounter overlay 2 (func_ov002_0229ad88)')!=1 or log[-1]!='exit 11':
            raise ValueError((path,'unexpected termination'))
        trace=record.iter_unpack((folder/'encounter.bin').read_bytes())
        observed={t:(s,l,digest(d),digest(n)) for t,s,l,d,n in trace}
        if not observed or list(observed)!=list(range(int(lines[0].split()[1]),max(observed)+1)) or max(observed)<int(tick) or observed[max(observed)][0]!=3:
            raise ValueError((path,'scene boundaries',list(observed)))
        expected={}
        for line in lines:
            _,t,s,l,d,n=line.split()
            expected[int(t)]=(int(s),int(l),d,n)
        for t in range(int(lines[0].split()[1]),int(tick)+1):
            row=observed[t]
            if t in expected: current=expected[t]
            if row!=current:
                raise ValueError((path,t,[k for k,x,y in zip(('stage','level','deck','name'),row,current) if x!=y]))
        print(path,int(tick)-int(lines[0].split()[1])+1,'normal encounter frames match stage, level, deck and name through',tick)
