"""Run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

units=['Ov000_UpdateBackground','Ov000_WriteBackgroundFilePath']
import sys,struct,re
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),0)
calls={0x21af720:[0x21b03d0],0x21b11d0:[0x21af758],0x21b0f94:[0x21b11c4,0x21b11e8]}
seen={k:[] for k in calls}
aliases=[]
for f in Path('../config/eur/arm9').rglob('relocs.txt'):
    for a,kind,b in re.findall(r'from:0x(\w+) kind:(\w+) to:0x(\w+) module:overlay\(0\)',f.read_text()):
        a,b=int(a,16),int(b,16)
        if b in calls:
            assert f.parent.name=='ov000' and kind=='arm_call'
            word,=struct.unpack_from('<I',data,a-base)
            delta=(word&0xffffff)-((word&0x800000)<<1)
            assert word>>24==0xeb and a+8+4*delta==b
            seen[b].append(a)
        if 0x21c7594<=b<0x21c75c4:
            assert b==0x21c7594
            aliases.append(a)
assert seen==calls and sorted(aliases)==[0x21af4b8,0x21af4d4,0x21af554,0x21afac0,0x21afb0c,0x21afcd8,0x21b06d8,0x21b0ae8,0x21b0e0c,0x21ca038]
for target in ['host','win64']:
    symbols=sp.check_output(['nm','-A',f'build/direct/{target}/libgxpc.a'],text=True,stderr=sp.DEVNULL)
    for name,expected in [('LoadBackgroundPalette',['UpdateBackground']),('WriteBackgroundPalettePath',['LoadBackgroundPalette']),('WriteBackgroundFilePath',['WriteBackgroundPalettePath','WriteBackgroundPath'])]:
        users=re.findall(r':Ov000_(\w+)\.o:\s+U Ov000_'+name+r'$',symbols,re.M)
        assert sorted(users)==expected and symbols.count(' U Ov000_'+name+'\n')==len(expected)
root=Path('../src/overlay000')
for directory in [root,Path('pc')]:
    writers={f.name for f in directory.glob('*.c') if re.search(r'(?:->|\.)change\s*=(?!=)',f.read_text()) and 'Background' in f.read_text()}
    assert writers=={'Ov000_UpdateBackground.c'},writers
pc=Path('pc/Ov000_UpdateBackground.c').read_text()
ref=(root/'Ov000_UpdateBackground.c').read_text()
assert pc==ref.replace('0x04001010','&REG_DB_BG0OFS')
assert (root/'Ov000_WriteBackgroundFilePath.c').read_text().replace('OS_SPrintf(path, gOv000_BlackBackground);','strcpy(path, gOv000_BlackBackground);')==Path('pc/Ov000_WriteBackgroundFilePath.c').read_text()
def frame(text,name):
    return text[text.index('void Ov000_UpdateBackground'):].replace('Ov000_UpdateBackground',name)
pre=pc[pc.index('#define ABOVE_0'):pc.index('void Ov000_UpdateBackground')]
template=Path(__file__).with_suffix('.inc').read_text()
pair(template.replace('/* SOURCE */',pre+frame(ref,'reference')+frame(pc,'native_frame')),[])
