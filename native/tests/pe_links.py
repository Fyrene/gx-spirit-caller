"""Replay the real PE link three times at one private pathname. Never modify the game build."""
from pathlib import Path
import hashlib,json,os,shlex,struct,subprocess,tempfile

zig=Path(os.environ['ZIG']).resolve()
os.chdir('build/replay/native')
env=dict(os.environ,ZIG='python3 -B ../../../hybrid.py '+str(zig))
lines=subprocess.check_output(['make','-sn','-f','../../../replay_island.mk','-W','build/variant/main.c',
    'build/win64/island.exe'],text=True,env=env).splitlines()
cmd,=[shlex.split(line) for line in lines if line.endswith(' -o build/win64/island.exe')]
def sections(data):
    pe=struct.unpack_from('<I',data,60)[0]
    if data[pe:pe+4]!=b'PE\0\0': raise ValueError('not PE')
    n=struct.unpack_from('<H',data,pe+6)[0]
    start=pe+24+struct.unpack_from('<H',data,pe+20)[0]
    yield 'headers',0,start+40*n
    for off in range(start,start+40*n,40):
        name,_,_,length,pos=struct.unpack_from('<8sIIII',data,off)
        yield name.rstrip(b'\0').decode(),pos,pos+length
with tempfile.TemporaryDirectory(dir='build/win64') as tmp:
    out=Path(tmp)/'island.exe'
    cmd[-1]=str(out)
    for run,mode in [('clean1','0'),('clean2','0'),('prime','1'),('warm','1')]:
        if out.exists(): out.unlink()
        subprocess.run(cmd,env=dict(env,GX_CC_CACHE=mode),check=True)
        stats=json.loads((Path(str(out)+'-comparison/cache/timing.json')).read_text())
        if mode=='0' and (stats.get('reused') or not stats.get('compiled')):raise ValueError(stats)
        if run=='warm' and (stats.get('compiled') or not stats.get('reused')):raise ValueError(stats)
        data=out.read_bytes()
        print(run,len(data),hashlib.sha256(data).hexdigest())
        if run=='clean1': baseline=data
        elif data!=baseline:
            for name,a,b in sections(data):
                diff=[i for i in range(a,b) if data[i:i+1]!=baseline[i:i+1]]
                if diff:print(run,name,len(diff),hex(diff[0]),hex(diff[-1]))
        if run=='clean2': clean=data
        if run=='prime': primed=data
    if baseline!=clean or primed!=data or baseline!=data: raise SystemExit('PE comparison failed')
