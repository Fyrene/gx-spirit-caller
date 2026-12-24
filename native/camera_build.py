"""Adapt only the divider and matrix output ports of the EUR projection units."""
from pathlib import Path
import re
for name in ('OrthoW','PerspectiveW','LookAt'):
    unit='G3i_'+name+'_'
    src=Path('../src/main/'+unit+'.legacy.c').read_text()
    size=12 if name=='LookAt' else 16
    mode=2 if size==12 else 0
    src,n=re.subn(r'\*\(u64 \*\)0x04000290 = 0x100000000000ULL;\s*'
                  r'\*\(u64 \*\)0x04000298 = \(unsigned int\)\(([^;]+)\);',
                  r'FX_InvAsync((unsigned)(\1));',src)
    if n!={'OrthoW':2,'PerspectiveW':1,'LookAt':0}[name]: raise ValueError(unit)
    if name=='PerspectiveW':
        src,n=re.subn(r'\*\(u64 \*\)0x04000290 = \(u64\)\(unsigned int\)cot << 32;\s*'
                      r'\*\(u64 \*\)0x04000298 = \(unsigned int\)aspect;',
                      'FX_DivAsync(cot,aspect);',src)
        if n!=1: raise ValueError(unit)
    if name=='OrthoW':
        # Avoid shifting a negative signed reciprocal.
        src=re.sub(r'\(([xyz]) << 13\)',r'(\1 * 8192LL)',src)
    src,n=re.subn(r'    (volatile )?int \*port;',f'    int words[{size}], *port;',src)
    if n!=1: raise ValueError(unit)
    src,n=re.subn(r'\*\((?:volatile )?int \*\)0x04000440 = '+str(mode)+r';\s*'
                  r'port = \((?:volatile )?int \*\)0x0400045[8c];','port = words;',src)
    if n!=1 or '0x0400' in src: raise ValueError(unit)
    src,n=re.subn(r'\*port\s*=',r'*port++ =',src)
    if n!=size: raise ValueError((unit,n))
    src=src.rstrip()
    if not src.endswith('}'): raise ValueError(unit)
    src=src[:-1]+f'    if (load) camera_load({mode},words,port-words);\n}}\n'
    Path('build/'+unit+'.c').write_text('#include "camera_ports.h"\n'+src)

# The scene camera sets a projection identity before projection, then
# switches to texture mode and loads its identity. Keep both loads.
src=Path('../src/main/func_02023a68.c').read_text()
src,n=re.subn(r'\*\(volatile int \*\)0x04000440 = ([03]);\s*\*\(volatile int \*\)0x04000454 = 0;',
              r'camera_identity(\1);',src)
if n!=2 or '0x0400' in src: raise ValueError('camera ports')
src,n=re.subn(r'(p->(?:eye|target|offset)\.[xyz]) <<= 4;',r'\1 = (int)((unsigned)\1 << 4);',src)
if n!=9: raise ValueError('camera shifts')
Path('build/camera_scene.c').write_text('#include "camera_ports.h"\n'+src)

# Replace only register operands in the two command producers and reader.
out=['#include "camera_ports.h"']
for shape in ('33','43'):
    src=Path('../src/main/G3_MultMtx'+shape+'.c').read_text()
    if src.count('#define GX_FIFO 0x04000400')!=1: raise ValueError(shape)
    out.append(src.replace('#define GX_FIFO 0x04000400','#define GX_FIFO camera_command_port()'))
    out.append('#undef GX_FIFO')
src=Path('../src/main/G3X_GetVectorMtx.legacy.c').read_text()
src=src[src.index('#include'):]
for addr,port in [('(vu32 *)0x04000600','camera_status_port()'),('(const int *)0x04000680','camera_vectors()')]:
    if src.count(addr)!=1: raise ValueError(addr)
    src=src.replace(addr,port)
out.append(src.replace('vu32 *gxstat','volatile unsigned *gxstat'))
Path('build/matrix_commands.c').write_text('\n'.join(out))
