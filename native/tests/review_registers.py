"""Offline cross-check of all legacy scene2d register views against the linked PC bank."""
from pathlib import Path
import os, re, shlex, subprocess as sp, sys

out=Path(sys.argv[1]).resolve()
out.mkdir(parents=True,exist_ok=True)
hdr=Path('../include/game/scene2d.h').read_text()
regs=re.findall(r'^#define (REG_\w+) (.+)$',hdr,re.M)
assert len(regs)==35 and len(dict(regs))==35
code=['#include "game/scene2d.h"', '#include <stdint.h>', '#include <string.h>', '#include <stdio.h>']
checks=[]
for i,(name,definition) in enumerate(regs):
    assert re.fullmatch(r'\(\*?\((?:volatile )?u(?:8|16|32) \*\)0x0400[\da-f]{4}\)',definition)
    expr=('&' if definition.startswith('(*') else '')+name
    code.append(f'typedef __typeof__({expr}) ds{i};')
    code.append(f'static uintptr_t offset{i}(void){{return (uintptr_t)({expr})-0x04000000;}}')
    checks.append(f'''
    {{
        _Static_assert(__builtin_types_compatible_p(ds{i}, __typeof__({expr})), "{name}");
        size_t pos=offset{i}(), n=sizeof(*({expr}));
        if(pos>sizeof host_io-n || (uintptr_t)({expr})%n ||
           (void *)({expr})!=host_io+pos) return 1;
        memset(host_io,0x93,sizeof host_io);
        memset(expected,0x93,sizeof expected);
        memset(expected+pos,0x56,n);
        *({expr})=(__typeof__(*({expr})))0x56565656u;
        if(memcmp(expected,host_io,sizeof host_io))return 2;
    }}''')
code+=['#include "display_regs.h"', 'int main(void){ unsigned char expected[sizeof host_io];',*checks,
       'puts("35 typed register bindings and bank writes"); return 0;}']
source='\n'.join(code)
for t,cc in [('host','cc'),('win64',os.environ['WINCC'])]:
    args=shlex.split(cc)+['-DGX_DIRECT','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include']
    unit=out/'registers.c'
    exe=out/(t+'.exe')
    unit.write_text(source)
    sp.run(args+[unit,'build/direct/'+t+'/libgxpc.a','-lm','-o',exe],check=True)
    sp.run((['wine'] if t=='win64' else [])+[exe],check=True)
    bad=out/'width.c'
    bad.write_text(source.replace('ds0, __typeof__','ds1, __typeof__',1))
    result=sp.run(args+['-fsyntax-only',bad],capture_output=True,text=True)
    assert result.returncode and 'REG_DISPCNT' in result.stderr and 'static assertion' in result.stderr
    bad=out/'bank.c'
    bad.write_text(source.replace('pos=offset0()', 'pos=offset0()+4096',1))
    sp.run(args+[bad,'build/direct/'+t+'/libgxpc.a','-lm','-o',exe],check=True)
    assert sp.run((['wine'] if t=='win64' else [])+[exe]).returncode==1
