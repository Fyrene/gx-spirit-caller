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

import re
units=['graphics']
def get(n):
    return Path('../src/main/GraphicsLoad_'+n+'.c').read_text()
bg=get('LoadBackground')
bg=bg[bg.index('typedef struct'):bg.index('extern void')]+bg[bg.index('int GraphicsLoad_LoadBackground'):]
bg=re.sub(r'(GX[S]?_LoadBG\w+|func_0208\w+)\(\(char \*\)data','tile((char *)data',bg)
pal=get('LoadPalette')
pal=pal[pal.index('struct F14Bits'):]
pal=pal.replace('(arg0->field18 << 15)', '(int)((unsigned)arg0->field18 << 15)')
pal=re.sub(r'\b(GX[S]?_Load\w+Pltt)\(',r'palette(',pal)
pal=re.sub(r'\b(GX_\w+Pltt|func_0208\w+)\(\);','(void)0;',pal)
spbody=get('LoadSprites')
spbody=spbody[spbody.index('typedef struct'):]
spbody=spbody.replace('char data[1]','char data[]')
spbody=spbody.replace('extern unsigned short _u32_div_f(int a, int b);','#define _u32_div_f(a,b) ((a)/(b))')
run=get('Run')
run=run[:run.index('extern int')]+run[run.index('int GraphicsLoad_Run'):]
run=run.replace('GraphicsLoad_Run','original').replace('GraphicsLoad_LoadPalette(ctx,','GraphicsLoad_LoadPalette(&pr,').replace('GraphicsLoad_LoadBackground(ctx, block)','GraphicsLoad_LoadBackground(&br,(Data*)block)').replace('GraphicsLoad_LoadSprites(ctx, block)','GraphicsLoad_LoadSprites(&sr,(Rec*)block)')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* LOAD */',bg+pal+spbody).replace('/* RUN */',run),[])
