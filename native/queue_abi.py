"""Native copy boundary shared by offline, link and battle-slot code."""
from pathlib import Path
import re

def copy_view(s):
    fn='func_ov002_0229cd70'
    if fn+'(' not in s:return s
    if 'void '+fn+'(int a, int b, int c)\n{' in s:
        s=s.replace('func_02094688(int src, int dst, int size)','func_02094688(const void *src, void *dst, unsigned size)')
        s=s.replace(fn+'(int a, int b, int c)',fn+'(void *a, const void *b, int c)')
        if 'func_02094688(b, a, c);' not in s:raise ValueError('copy order')
        return s
    s,n=re.subn(r'extern void '+fn+r'\([^;]+\);','extern void '+fn+'(void *,const void *,int);',s)
    if n!=1:raise ValueError('copy declaration')
    return ''.join(line.replace('(int)','') if fn+'(' in line else line for line in s.splitlines(True))

if __name__=='__main__':
    root=Path('../src/overlay002')
    out=Path('build')
    def once(s,k,v):
        if s.count(k)!=1:raise ValueError(k)
        return s.replace(k,v)
    def source(name):return (root/(name+'.c')).read_text()
    (out/'queue-copy.c').write_text(copy_view(source('func_ov002_0229cd70')))
    s=copy_view(source('Ov002_RunCommandQueue'))
    # Link exchange has no host transport yet. Fail at either real
    # branch, without changing any condition or linking a dummy sender.
    s=once(s,'return Ov002_RunReceivedCommand();','abort();')
    s=once(s,'            func_ov002_021b1570(7, -1, &data_ov002_022ce950, 8);','            abort();')
    (out/'queue-run.c').write_text('#include <stdlib.h>\n'+s)
    s=source('Ov002_DispatchCommand')
    switch='    switch (data_ov002_022ce950.state & 0xfff) {'
    s=once(s,switch,'''    if ((data_ov002_022ce950.state & 0xfff)!=1) {
        fprintf(stderr,"Unbound command %u\\n",data_ov002_022ce950.state & 0xfff);
        abort();
    }
'''+switch)
    (out/'queue-dispatch.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n'+s)
    s=(out/'busy-inline.c').read_text()
    if 'data_ov002_022d1b7c + 0xc54' not in s:raise ValueError('display offsets')
    (out/'queue-busy.c').write_text(s.replace('data_ov002_022d1b7c + 0xc54','data_ov002_022d1b7c + 0xc54 + 2*(sizeof(void *)-4)'))
