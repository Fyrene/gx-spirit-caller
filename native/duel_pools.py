"""Keep the DS node stride but allow an eight-byte final OAM callback."""
from pathlib import Path
out=Path('build/duel-pools')
out.mkdir(exist_ok=True)
def adapt(name,edits):
    path='SpriteList_'+name+'.c'
    source=(Path('../src/main')/path).read_text()
    for old,new,n in edits:
        if source.count(old)!=n: raise ValueError((path,old))
        source=source.replace(old,new)
    (out/path).write_text(source)
adapt('Create',[('0xa4c, 4','0xa48 + sizeof(void *), 4',2)])
adapt('Free',[('int f_', 'void *f_',2),('int arg;', 'void *arg;',1),
              ('Task_InvokeLocked(int x)','Task_InvokeLocked(void *x)',1)])
adapt('Init',[('void *fn;', 'void (*fn)(void *, int, unsigned);',1),
              ('p, 0xa4c','p, sizeof *p',1),
              ('extern Pool_02005b74', '''_Static_assert(sizeof(Pool_02005b74)==0xa50 &&
    __builtin_offsetof(Pool_02005b74,fn)==0xa48,"native pool");
extern Pool_02005b74''',1)])
adapt('Send',[('(*fn)(Pool_02005e20 *, int, int)', '(*fn)(void *, int, unsigned)',1)])
