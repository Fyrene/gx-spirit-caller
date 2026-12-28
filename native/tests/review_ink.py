"""Private source comparator for the EUR monochrome font paths only."""
from pathlib import Path
import tempfile
import re
import sys
import struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards
import os
import shlex
import subprocess as sp

# Check both word-count thresholds and separate shadow/foreground
# loads against the private ARM9, independent of the C translation.
raw=Path(sys.argv[1]).read_bytes()
pos,_,base,n=struct.unpack_from('<4I',raw,32)
arm=raw[pos:pos+n]
image=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
for address,word in [(0x02002c68,0x15954004),(0x02002c70,0x05954008),
                     (0x02002c80,0xe3540010),(0x02002c8c,0xda000071),
                     (0x0200301c,0x1595a004),(0x02003028,0x0595a008),
                     (0x02003038,0xe3540010),(0x02003044,0xba00007c)]:
    assert struct.unpack_from('<I',image,address-base)[0]==word
src=Path('../src/main')
out=Path(tempfile.mkdtemp(dir='build',prefix='review-ink-')).resolve()
print(out,flush=True)
common='''#include "font.h"
#include <string.h>
#include <stdint.h>
extern unsigned shadow_pass;
extern const u16 data_020b4680[16];
'''
sources=[]
for glyph,blit in [('02003400','02002c3c'),('020035e8','02002ffc')]:
    raw=(src/f'func_{blit}.c').read_text()
    # Read the one or two source bytes selected by the EUR mask without
    # pointer truncation, word overread or an undefined shift by 32.
    s=raw[raw.index('static inline u32 expand'):]
    s=s.replace('u32 src','const u8 *src')
    s=re.sub(r'read[wW]ord\(src\)',r'(src[0] | (step==2 ? (src[1]<<8) : 0))',s)
    s=s.replace('data_020b4680[low] << 16','(u32)data_020b4680[low] << 16')
    s=re.sub(r'([ab]) >> \(32 - shift\)',r'(u32)((uint64_t)\1 >> (32 - shift))',s)
    s=s.replace('gTextSettings.mode','shadow_pass').replace('gTextSettings.color1','gTextSettings.shadow').replace('gTextSettings.color2','gTextSettings.colour')
    for n,key in [(4,'shadow_pass'),(1,'gTextSettings.shadow'),(2,'gTextSettings.colour')]:
        s=s.replace(f'gTextSettings[{n}]',key)
    g=(src/f'func_{glyph}.sp1p2.c').read_text()
    g=g[g.index('typedef void (*BlitGlyph)'):]
    g=g.replace('u32 src','const u8 *src').replace('gTextSettings[0]','gTextSettings.language')
    for i,address in enumerate(('2c','34','3c','44')):
        g=g.replace('data_02102d'+address,f'gTextSettings.mono[{i}]')
    g=g.replace('int dst,','char *dst,').replace(f'func_{glyph}(int *stride',f'func_{glyph}(TextState *owner')
    g=g.replace('drawGlyph(stride,','int stride=owner->width; drawGlyph(&stride,')
    path=out/(glyph+'.c')
    path.write_text(common+'typedef struct { u32 rows[8]; } Tile;\n'+s+g)
    sources.append(str(path))

wrappers=common+'''unsigned shadow_pass;
void func_02003400(TextState *,int,char *,int,int,int);
void func_020035e8(TextState *,int,char *,int,int,int);
'''
for name in ['Text_DrawOwn','Text_DrawOwnWithDropShadow','Text_DrawOwnWithOutline']:
    text=(src/(name+'.c')).read_text()
    body=text[text.index('{',text.index('void '+name+'(')):]
    body=body.replace('a0->f24','a0->unk24').replace('a->f_24.raw','a->unk24')
    body=body.replace('*(unsigned int *)((char *)a + 0x24)','a->unk24').replace('(int)a,','a,')
    body=body.replace('(a0->unk24 <<','((u32)a0->unk24 <<')
    for n,key in [(4,'shadow_pass'),(1,'gTextSettings.shadow'),(2,'gTextSettings.colour')]:
        body=body.replace(f'gTextSettings[{n}]',key).replace(f'*(int *)(gTextSettings + {hex(n*4)})',key)
    args='TextState *a0,char *a1,char *a2,int a3,int a4,int a5' if name=='Text_DrawOwn' else 'TextState *a,char *b,char *c,int d,int e,int f'
    wrappers+=f'void eur_{name}({args})'+body
ruby=(src/'Text_DrawWithRuby.c').read_text()
ruby=ruby[ruby.index('void Text_DrawWithRuby('):]
ruby=ruby.replace('Text_DrawWithRuby(signed char *p, int a','eur_ruby(signed char *p, char *a')
ruby=ruby.replace('(int)&gTextState, base','&gTextState, (char *)base')
ruby=ruby.replace('Text_DrawOwn(&gTextState, (int)ruby','eur_Text_DrawOwn(&gTextState, (char *)ruby')
(out/'wrappers.c').write_text(wrappers+ruby)
sources.append(str(out/'wrappers.c'))
flags='-std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include'.split()
rom=str(Path(sys.argv[1]).resolve())
results=[]
for target in ['host','win64']:
    win=target=='win64'
    exe=str(out/('check.exe' if win else 'check'))
    compiler=shlex.split(os.environ['WINCC']) if win else ['cc']
    sp.run(compiler+flags+sources+['tests/review_ink.c',f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
    results.append(sp.run(['wine',exe,'Z:'+rom] if win else [exe,rom],cwd='build/solo').returncode)
sys.exit(any(results))
