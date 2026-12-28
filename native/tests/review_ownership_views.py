"""Private lifecycle checks for extra platform ownership in two destructors."""
import sys
from pathlib import Path
from review_ai_choice import compare_batch
s=Path('pc/card_model.c').read_text()
assert 'duel_retain(o->resources[0]);\n    t->archive = o->resources[0];' in s
for member in ('pose_archive','texture_archive'):
    assert 't->'+member+' = *slot;\n            duel_retain(*slot);' in s
def project(key,s):
    if key=='Ov000_FreePortrait':
        assert s.count('return (int)portrait->loaded[0];')==1
        assert 'if (portrait->loaded[0] == 0)' in s
        return '''{
    if (portrait->coloursFile) {
        Task_InvokeLocked(portrait->coloursFile);
        portrait->coloursFile=0;
        portrait->coloursWaiting=0;
    }
    portrait->colours=0;
''' + s[1:].replace('return (int)portrait->loaded[0];','return 0;')
    checks='#include <stddef.h>\n_Static_assert(offsetof(Context,model)==0,"model prefix");\n'
    for old,new in [('f90','tiledata'),('f88','animdata'),('f98','trackdataA'),('fa4','trackdataB')]:
        assert s.count('p->'+old)==1
        checks+=f'_Static_assert(offsetof(Context,{old})==offsetof(Context,{new}),"owner");\n'
        s=s.replace('p->'+old,'p->'+new)
    assert 'func_0200ae70(p);' in s and s.count('return 1;')==1
    s=s.replace('func_0200ae70(p);','func_0200ae70(&p->model);')
    release=''.join('if(p->'+field+') Task_InvokeLocked(p->'+field+');\n    '
                    for field in ('pose_archive','texture_archive','archive'))
    return '{\n'+checks+s[1:].replace('return 1;',release+'return 1;')
neg={'Ov000_FreePortrait':('portrait->coloursWaiting=0','portrait->coloursWaiting=1'),
     'func_0200ade8':('Task_InvokeLocked(p->pose_archive)','Task_InvokeLocked(p->texture_archive)')}
compare_batch(Path(sys.argv[1]),'owner-release',neg.keys(),project,neg)
