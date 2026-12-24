"""One x64 owner for the sixteen message slots and their lifetime callbacks."""
def generate(main,ov,out,once):
    def source(name):return (ov/(name+'.c')).read_text()
    s=source('func_ov002_022bdb18')
    s=once(s,'    int a;', '    void *a;')
    s+='''
_Static_assert(sizeof(Pair_ov002_022bdb18)==16 && sizeof(T_ov002_022bdb18)==264,"effect slots");
'''
    close=source('ov002_022bdd44')
    close=once(close,'int *obj','void *opaque')
    close=once(close,'    obj[0] = 0;','    Pair_ov002_022bdb18 *obj=opaque; obj->a = 0;')
    close=once(close,'    obj[1] = 0;', '    obj->b = 0;')
    s+=close
    run=source('func_ov002_022bdb88')
    run=run[run.index('typedef struct {\n    void *res;'):]
    run=run.replace('Slot_ov002_022bdb88','Pair_ov002_022bdb18').replace('->obj','->a').replace('].obj','].a').replace('->idx','->b')
    for a,b in [
        ('extern int Script_Open(void *);','extern void *Script_Open(unsigned *);'),
        ('Script_Start(int);','Script_Start(void *);'),
        ('Script_SetCloseCallback(int, void *, void *);','Script_SetCloseCallback(void *, void (*)(void *), void *);'),
        ('int Script_FindObject(int,','void *Script_FindObject(void *,'),
        ('ScriptObject_SetValue(int,','ScriptObject_SetValue(void *,'),
        ('extern void func_ov002_022bdd44(int *obj);',''),
        ('int func_ov002_022bdb88(', 'void *func_ov002_022bdb88('),
        ('    Def_ov002_022bdb88 *def', '    if ((unsigned)idx>=78) abort();\n    Def_ov002_022bdb88 *def'),
        ('    int h;', '    void *h;'),
        ('    slot->b = idx;', '    if (!slot->a) { fprintf(stderr,"Unbound effect %d\\n",idx); abort(); }\n    slot->b = idx;'),
        ('    Script_Start(slots[n].a);','    if (!Script_Start(slots[n].a)) abort();'),
        ('h = Script_FindObject(slot->a, 3, i);','h = Script_FindObject(slot->a, 3, i); if (!h) abort();')]:
        run=once(run,a,b)
    s+=run
    draw=source('func_ov002_022bbcb4')
    draw=once(draw,'#include <runtime/stdio.h>','')
    draw=once(draw,'typedef struct { int active; int id; } Pair;', 'typedef Pair_ov002_022bdb18 Pair;')
    draw=once(draw,'extern int func_ov002_022bdb88(Pair *array, int id, int flags, void *position, void *arg);','')
    draw=once(draw,'flags, self + 0xc8c, self + 0xc98);','flags, (int *)(self + 0xc8c), (int *)(self + 0xc98));')
    draw=once(draw,'sprintf(self + 0xa8c, data_ov002_022cd000, *(int *)(self + 0xc5c));','if ((unsigned)snprintf(self+0xa8c,40,data_ov002_022cd000,*(int *)(self+0xc5c))>=40) abort();')
    draw=once(draw,'sprintf(self + 0xab4, data_ov002_022cd07c);','if ((unsigned)snprintf(self+0xab4,40,"%s",data_ov002_022cd07c)>=40) abort();')
    (out/'effect-slots.c').write_text('#include <stdlib.h>\n#include <stdio.h>\n'+s+draw)
    # In Obj, the command pointer widens by four bytes. The 16-bit
    # variable store starts after that pointer and the four-byte timer.
    s=(main/'func_02022260.c').read_text()
    s=once(s,'idx * 2))[4]', 'idx * 2))[(sizeof(void *)+4)/2]')
    s=once(s,'    ((unsigned short *)','    if ((unsigned)idx>=32) abort();\n    ((unsigned short *)')
    (out/'effect-value.c').write_text('#include <stdlib.h>\n'+s)
