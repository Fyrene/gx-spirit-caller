"""Run a private native input first, then a separate equal-starting-state control."""
from pathlib import Path
import hashlib,struct,subprocess,sys

def sha(b):return hashlib.sha256(b).hexdigest()
root=Path('build')
lines=Path(sys.argv[1]).read_text().splitlines()
row,=[s.split() for s in lines if s.startswith('shuffle ')]
setup=root/'replay/native/build/duel-start.bin'
commands = [('linux',['build/shuffle']),('wine',['wine','build/shuffle.exe'])]
if '--direct' in sys.argv:
    if len(sys.argv) != 5 or sys.argv[2] != '--direct':
        raise ValueError("expected --direct OUT SETUP")
    root, setup = map(Path, sys.argv[3:])
    commands = [('linux', [str(root/'host/first-shuffle')]),
                ('wine', ['wine',str(root/'win64/first-shuffle.exe')])]
    if setup.resolve() == (root/'matched-counter.bin').resolve(): raise ValueError("expected natural input")
raw=setup.read_bytes()
if len(raw)!=560:raise ValueError('bad fixture size')
def run(path):
    outputs=[]
    for platform,cmd in commands:
        dest=root/f'{path.stem}-{platform}.bin'
        subprocess.run([*cmd,str(path),str(dest)],check=True)
        outputs.append(dest.read_bytes())
    data=outputs[0]
    if len(data)!=0x1dc0+0x81c or data!=outputs[1]:raise ValueError('host mismatch')
    def value(o):return str(struct.unpack_from('<I',data,o)[0])
    fields={'rng':value(0x1ce4),'first':value(0x1cec)}
    for i in range(2):
        base=i*0x868
        fields[f'life{i}']=value(base)
        fields[f'count{i}']=value(base+16)
        fields[f'deck{i}']=sha(data[base+0x260:base+0x3a0])
        fields[f'extra{i}']=sha(data[base+0x3a0:base+0x418])
    fields['queue']=sha(data[0x1dc8:0x1dc8+24])
    if value(0x1dc0+0x808)!='3':raise ValueError('initial queue count')
    return [field for field,want in zip(fields,row[3:],strict=True) if fields[field]!=want]
diff=run(setup)
if '--live' in sys.argv:
    expected=(root/'duel-start-linux.bin').read_bytes()
    for folder in (setup.parent,setup.parent/'win64'):
        if (folder/setup.name).read_bytes()!=raw:raise ValueError('different live setup')
        actual=(folder/'duel-shuffled.bin').read_bytes()
        if actual!=expected:
            errors=[i for i,(a,b) in enumerate(zip(actual,expected,strict=True)) if a!=b]
            raise ValueError((folder,len(errors),errors[:10]))
    print('Both live buffers match isolated replay',len(expected))
print('Natural input differences',diff,flush=True)
# Duel_RunScene assigns the low half of the frame counter before advancing to step 2.
# Use the last observed step-0 clock only in the isolated positive control.
start=next(int(s.split()[1]) for s in lines if s.startswith('opponent ') and s.split()[2]=='2')
clock,=[int(s.split()[3]) for s in lines if s.startswith(f'clock {start-1} ')]
matched=struct.pack('<I',clock&65535)+raw[4:]
if sha(matched[:556])!=row[2]:raise ValueError('other starting data differ')
control=root/'matched-counter.bin'
control.write_bytes(matched)
control_diff=run(control)
print('Isolated counter',clock,'differences',control_diff)
if control_diff:raise ValueError('equal-start control failed')
sys.exit(bool(diff))
