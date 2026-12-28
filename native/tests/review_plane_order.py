"""Run from native with WINCC and optionally the EUR image for all solo files."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile, sys, struct

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def corpus(path):
    from review_texts import listing
    from prepare import read_file, unpack
    rom=Path(sys.argv[1]).read_bytes()
    with path.open('wb') as out:
        for name in listing(rom):
            if name.startswith(b'WiFi/') or not name.endswith((b'.LZ5bg',b'.5bg',b'.5pl')):
                continue
            data=read_file(rom,name.decode('ascii'))
            if name.endswith(b'.LZ5bg'):
                data=unpack(data)
            out.write(struct.pack('<I',len(data)))
            out.write(data)

def pair(source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        files=Path(tmp)/'corpus.bin'
        if len(sys.argv)>1: corpus(files)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            args=[('Z:' if target=='win64' else '')+str(files)] if files.exists() else []
            sp.run((['wine'] if target=='win64' else [])+[exe]+args,check=True)

import re
units=['graphics']
def get(n):
    return Path('../src/main/GraphicsLoad_'+n+'.c').read_text()
bg=get('LoadBackground')
bg=bg[bg.index('typedef struct'):bg.index('extern void')]+bg[bg.index('int GraphicsLoad_LoadBackground'):]
bg=re.sub(r'(GX[S]?_LoadBG\w+|func_0208\w+)\(\(char \*\)data','tile((char *)data',bg)
writer=get('WriteMap')
writer=writer[writer.index('typedef struct { unsigned int tile'):writer.index('extern int Task_PostLocked')]+writer[writer.index('void GraphicsLoad_WriteMap'):]
writer=writer.replace('(int)src','(uintptr_t)src').replace('((o->palette>>shift)<<12)','((unsigned)(o->palette>>shift)<<12)')
bg=bg.replace('char padA[2]','u8 format; char padB').replace('u16 data[1]','u16 data[]')
writer=writer.replace('d->type','d->format')
bg=bg.replace('rest18:18','rest18a:12, packed:1, rest18b:5')
address=body(next(Path('../src/main').glob('func_0201ddac*.c')),'func_0201ddac')
address=address.replace('o->a','o->stride').replace('o->b','o->rows')
bg=bg.replace('int GraphicsLoad_LoadBackground',address+'\n'+writer+'\nint GraphicsLoad_LoadBackground')
pal=get('LoadPalette')
pal=pal[pal.index('struct F14Bits'):]
pal=pal.replace('(arg0->field18 << 15)', '(int)((unsigned)arg0->field18 << 15)')
pal=re.sub(r'\b(GX[S]?_Load\w+Pltt)\(',r'palette(',pal)
pal=re.sub(r'\b(GX_\w+Pltt|func_0208\w+)\(\);','(void)0;',pal)
spbody=get('LoadSprites')
spbody=spbody[spbody.index('typedef struct'):]
spbody=spbody.replace('char data[1]','char data[]')
spbody=spbody.replace('extern unsigned short _u32_div_f(int a, int b);','')
run=get('Run')
run=run[:run.index('extern int')]+run[run.index('int GraphicsLoad_Run'):]
run=run.replace('GraphicsLoad_Run','original').replace('GraphicsLoad_LoadPalette(ctx,','GraphicsLoad_LoadPalette(&pr,').replace('GraphicsLoad_LoadBackground(ctx, block)','GraphicsLoad_LoadBackground(&br,(Data*)block)').replace('GraphicsLoad_LoadSprites(ctx, block)','GraphicsLoad_LoadSprites(&sr,(Rec*)block)')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* LOAD */',bg+pal+spbody).replace('/* RUN */',run),[])
