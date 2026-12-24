"""Emit only the fixed-width members of the shared EUR G3D state block."""
from pathlib import Path
import re
root=Path('../src/main')
config=Path('../config/eur/arm9')
labels={n:int(a,16) for n,a in re.findall(r'^(\w+) kind:bss addr:(0x\w+)',(config/'symbols.txt').read_text(),re.M)}
sizes={}
for name in ('5_4','5_5','5_5_2'):
    raw=(root/'bss'/f'data_main_bss_{name}.s').read_text()
    for key,n in re.findall(r'^\s*\.global (\w+)\n\1:\n\s*\.space (0x\w+)',raw,re.M):
        sizes[key]=int(n,16)
for suffix,kind,size in [('1974','MtxFx33',36),('1998','triple_020822c8_t',12),('19b8','MtxFx43',48),('19e8','MtxFx43',48)]:
    key='data_021a'+suffix
    source=(root/'data'/(key+'.c')).read_text()
    if kind+' '+key+';' not in source: raise ValueError(key)
    sizes[key]=size
start=labels['gG3dGlobal']
end=labels['data_021a1b1c']
if end-start!=0x264: raise ValueError('unexpected G3D state size')
rows=['.bss','.balign 16']
cursor=start
for address,name in sorted((v,k) for k,v in labels.items() if start<=v<end):
    if cursor!=address: raise ValueError(name)
    rows.extend(['.globl '+name,name+':','.zero '+str(sizes[name])])
    cursor+=sizes[name]
if cursor!=end: raise ValueError('incomplete global')
rows.extend(['#ifndef _WIN32','.section .note.GNU-stack,"",@progbits','#endif'])
Path('build/g3_storage.S').write_text('\n'.join(rows)+'\n')

# In LLVM, separately declared external objects are assumed disjoint even
# when the linker places names inside the same section. Compile each client
# against the same owner. Keep the EUR offsets and method bodies.
units=['Init.legacy_sp3','LightVector.legacy_sp3','LightColor','MaterialColorDiffAmb',
       'MaterialColorSpecEmi','GetInvV.legacy_sp3']
for unit in units:
    name='NNS_G3dGlb'+unit+'.c'
    source=(root/name).read_text()
    fields=set(re.findall(r'\bdata_021a[0-9a-f]+\b',source))
    decls=['extern unsigned int gG3dGlobal[0x264/4];']
    for key in sorted(fields):
        offset=labels[key]-start
        if not 0<=offset<end-start or offset%4: raise ValueError(key)
        m=re.search(r'^extern ([\w ]+) '+key+r'(\[\])?;',source,re.M)
        if not m: raise ValueError((unit,key))
        source=source.replace(m[0],'')
        pointer=f'(({m[1]} *)(gG3dGlobal+{offset//4}))'
        decls.append('#define '+key+' '+(pointer if m[2] else '(*'+pointer+')'))
    source=re.sub(r'^extern [\w ]+ gG3dGlobal(?:\[\])?;', '',source,flags=re.M)
    if unit.startswith('Material'):
        source=source.replace('(gG3dGlobal + ','((char *)gG3dGlobal + ')
    if unit.startswith('GetInvV'):
        source=source.replace('gG3dGlobal.flags','gG3dGlobal[0xfc/4]')
    Path('build/'+name).write_text('\n'.join(decls)+'\n'+source)
