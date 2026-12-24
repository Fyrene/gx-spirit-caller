"""Native matrix destinations for the EUR overlay 2 users of Nitro 2x2."""
import re

def adapt(s):
    if not any('extern void '+fn+'(' in s for fn in ('func_0208b0f0','MTX_Rot22_','G2x_SetBGyAffine_')):
        return s
    if 'extern void G2x_SetBGyAffine_(' in s:
        s,n=re.subn(r'G2x_SetBGyAffine_\(u32,','G2x_SetBGyAffine_(uintptr_t,',s)
        if n!=1:raise ValueError('unexpected affine declaration')
        s='#include <stdint.h>\n'+s.replace('G2x_SetBGyAffine_((u32)','G2x_SetBGyAffine_((uintptr_t)')
    if 'struct Mtx22 {' not in s:
        s='struct Mtx22;\n'+s
    for fn in ('func_0208b0f0','MTX_Rot22_'):
        s=re.sub(r'extern void '+fn+r'\(int(?: matrix)?,', 'extern void '+fn+'(struct Mtx22 *,',s)
        s=re.sub(fn+r'\((?:\(int\)|\(u32\))(&m[12]?),',fn+r'(\1,',s)
        s=re.sub(fn+r'\((?:\(int\)|\(u32\))(m|matrix|mat|temp),',fn+r'((struct Mtx22 *)\1,',s)
        if re.search(fn+r'\(\((int|u32)\)',s):raise ValueError(fn)
    return s
