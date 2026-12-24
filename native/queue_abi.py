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
    s=once(s,'void Ov002_DispatchCommand(void) {',
           'static inline __attribute__((always_inline)) void dispatch(unsigned number) {')
    s=once(s,switch,'    switch (number) {')
    s+=r'''
void Ov002_DispatchCommand(void) {
    unsigned number=data_ov002_022ce950.state & 0xfff;
    if (number==1) dispatch(1);
    else if (number==2) dispatch(2);
    else if (number==12) dispatch(12);
    else if (number==40) dispatch(40);
    else if (number==85) dispatch(85);
    else { fprintf(stderr,"Unbound command %u\n",number); abort(); }
}
'''
    (out/'queue-dispatch.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n'+s)
    s=(out/'busy-inline.c').read_text()
    if 'data_ov002_022d1b7c + 0xc54' not in s:raise ValueError('display offsets')
    (out/'queue-busy.c').write_text(s.replace('data_ov002_022d1b7c + 0xc54','data_ov002_022d1b7c + 0xc54 + 2*(sizeof(void *)-4)'))

    s=source('Ov002_CommandDrawCards')
    s=once(s,'int cmd,...','int cmd,int x,int y,int z')
    (out/'queue-draw.c').write_text(s)
    s=source('Ov002_AddToHand').replace('int arg0, int arg1','int arg0, const int *arg1').replace('(int)arg1','(const int *)arg1')
    s=once(s,'#include "ov002_core.h"','#include "../src/overlay002/ov002_core.h"')
    # No return value in the extra-deck branch. This caller only tests
    # the actual hand path. Reject the other path instead of inventing one.
    s=once(s,'        Ov002_AddToExtraDeck(arg1->flag13, (const int *)arg1);','        abort(); /* unsupported extra deck transfer */')
    (out/'queue-hand.c').write_text('#include <stdlib.h>\n'+s)
    s=source('func_ov002_022b867c')
    # EUR +c2 from 022ccbdc aliases slot 11 in the original xyz table.
    for axis,addr in zip('xyz',('5c','5e','60')):
        if 0x22ccbdc+0xc2+'xyz'.index(axis)*2!=int('022ccc'+addr,16)+11*6:
            raise ValueError('position array')
        s=once(s,'data_ov002_022ccbdc.'+axis,'data_ov002_022ccc'+addr+'[11][0]')
    (out/'queue-position.c').write_text(s)
    s=source('func_ov002_022b8424')
    s=once(s,'p + 0xc5c','p + 0xc5c + 2*(sizeof(void *)-4)')
    (out/'queue-id.c').write_text(s)
    s=(root/'func_ov002_022b8430.cpp').read_text()
    s=once(s,'    message->first = first;', '    message=reinterpret_cast<Message *>(reinterpret_cast<char *>(message)+2*(sizeof(void *)-4));\n    message->first = first;')
    (out/'queue-pair.cpp').write_text(s+'\nstatic_assert(sizeof(Card)==2 && __builtin_offsetof(Message, firstPosition)==0xc8c, "card pair");\n')
