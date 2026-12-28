"""Check solo event payloads, record offsets and context forwarding against EUR."""
from pathlib import Path
import sys
from review_ai_choice import compare_batch

eur=Path('../src/overlay002')
def source(key):
    return (eur/('func_ov002_'+key+'.c')).read_text()

for key in ('021ff3bc','021ff500','0220b7ac'):
    assert source(key).count('unused1')==1
    pc=Path('pc/'+('links' if key=='0220b7ac' else 'activate')+'/func_ov002_'+key+'.c').read_text()
    assert pc.count('unused1')==(0 if key=='0220b7ac' else 2)
    if key!='0220b7ac':
        assert '(void)unused1;' in pc
for key,arg in [('0220bcdc','arg1'),('0220ae74','arg')]:
    body=source(key).split('int func_ov002_'+key+'(')[1]
    assert body.count(arg)==2 and 'return func_ov002_021ff3bc(self, '+arg+');' in body
assert 'int func_ov002_0220cdd4(struct Self0220 *self)' in source('0220cdd4')
assert 'int func_ov002_0229cd54(void) { return 1; }' in (eur/'ov002_0229cd54.c').read_text()
assert 'int Ov002_GetGravePositionByWord(int player, const void *id)' in Path('pc/links/Ov002_GetGravePositionByWord.c').read_text()

def project(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(x,s.count(x))
        s=s.replace(x,y)
    if key=='021facbc':
        edit('(int)arg','arg != 0',2)
        edit('S021ff500 *)self, arg','S021ff500 *)self, arg != 0')
        for tag in ['Self0220','Ov002Self']:
            edit(tag+' *)self, arg',tag+' *)self')
    if key=='021d7d0c':
        edit('(int)card','card')
        edit('struct Event event;','struct Event event = {0};')
    if key=='021d1b70':
        edit('*(u16 *)(data_ov002_022ce950 + 2)','data_ov002_022ce950.current.kind')
        edit('*(int *)(data_ov002_022ce950 + 0x80c)','data_ov002_022ce950.active',2)
        edit('u16 *p;', 'struct Rec4x16 *p;')
        for i in '01':
            edit('p['+i+']','p->f'+i)
        assert s.startswith('{')
        s='''{
#include <stddef.h>
_Static_assert(offsetof(PcCommandQueue,current.kind)==2 && sizeof(u16)==2,"kind");
_Static_assert(offsetof(PcCommandQueue,active)==0x80c && sizeof(int)==4,"active");
_Static_assert(sizeof(struct Rec4x16)==8 && offsetof(struct Rec4x16,f0)==0 &&
               offsetof(struct Rec4x16,f1)==2,"record");
''' +s[1:]
    return s
negative={'021d1b70':('current.kind;', 'current.id;'),
          '021d7d0c':('event.active = 1','event.active = 0'),
          '021facbc':('021f4a84(self,arg)','021f4a84(self,0)')}
compare_batch(Path(sys.argv[1]),'packed-calls',negative.keys(),project,negative)
