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

units=['sound']
main=Path('../src/main')
def get(n):return body(main/(n+'.c'),n)
play=(main/'func_02037414.c').read_text()
play=play[play.index('u8 *func_02037414('):]
sel=get('func_0203724c').replace('Entry *entry = data_0219b344[i]','Entry *entry = (Entry*)data_0219b344[i]').replace('gSound[2]','gSound.current')
link=(main/'func_02037780.c').read_text()
link=link[link.index('Node *func_02037780('):].replace('Node *','u8 *')
link=link.replace('q->flags','H(q,0x68)').replace('p->flags','H(p,0x68)').replace('q->f5c','partners[slotof(q)]').replace('p->f5c','partners[slotof(p)]')
partner=get('func_02037378').replace('gSound.array','((u8 *)records)')
music=get('Sound_PlayMusic').replace('int Sound_PlayMusic','u8 *original')
effect=get('Sound_PlayEffect').replace('int Sound_PlayEffect','u8 *effect').replace('gSound[0x12/2]','gSound.flags')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',sel+play+link+partner+music+effect),[])
