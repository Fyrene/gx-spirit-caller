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

# Only widen native owners. Disk records and their relative offsets stay
# fixed in the EUR buffer. Each substitution must match the inspected body.
def allocator(code,edits):
    filename='func_0200'+code+'.c'
    s=(Path('../src/main')/filename).read_text()
    old='Task_PostLocked(void *arg0, int arg1, int arg2);'
    decl=next(x for x in s.splitlines() if x.endswith(old))
    if decl.split()[:2]!=['extern','int']:raise ValueError(filename)
    s=s.replace(decl,'extern void *Task_PostLocked(int,int,int);')
    for a,b,n in edits:
        if s.count(a)!=n: raise ValueError((filename,a))
        s=s.replace(a,b)
    if 'Task_PostLocked((void *)' in s: raise ValueError(filename)
    (out/filename).write_text(s)

for code in ('bca8','bce4','bd20','bd58'):
    allocator(code,[('Task_PostLocked((void *)size','Task_PostLocked(size',1)])
for code,stride,fields in [('ba00','0x14',3),('bb5c','0x10',2),('b614','12',0)]:
    changes=[('Task_PostLocked((void *)8','Task_PostLocked(sizeof *out',1),
             ('Fill32(0, out, 8)','Fill32(0, out, sizeof *out)',1),
             ('Task_PostLocked((void *)(count * 4)','Task_PostLocked(count * sizeof(Entry *)',1),
             ('Task_PostLocked((void *)'+stride,'Task_PostLocked(sizeof(Entry)',1)]
    if fields:
        changes.extend([('Fill32(0, out->items[i], '+stride+')','Fill32(0, out->items[i], sizeof(Entry))',1),
                        ('+ (unsigned int)base','+ (char *)base',fields)])
        changes.append(('List *func_', '_Static_assert(sizeof(Record)=='+str(24 if fields==3 else 16)+',"disk stride");\nList *func_',1))
    else:
        changes.extend([('Task_PostLocked((void *)20','Task_PostLocked(5*sizeof(Item *)',1),
                        ('Task_PostLocked((void *)16','Task_PostLocked(sizeof(Item)',1),
                        ('Result *func_', '_Static_assert(sizeof(DiskEntry)==12 && sizeof(DiskItem)==16,"disk strides");\nResult *func_',1)])
    allocator(code,changes)
