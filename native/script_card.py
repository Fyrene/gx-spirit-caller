"""Bind the original card commands to native owner fields."""
import re,object_command,object_pose

def adapt(types,once):
    types=once(types,'int w6c,w70; void *w74; char pad78[0x2c];',
        'const void *w6c,*w70; const char *w74; int w78,w7c,w80; Vec raw; unsigned w90; void *resources[4];')
    types=once(types,'typedef struct { char pad[0x60]; Busy busy; } Target;',
        '#include "script-model.h"\ntypedef Context Target; typedef struct {const char *file,*model,*a,*b,*c,*d,*e; Vec pos; int extra;} Input;')
    types=once(types,'int pad68;', 'union { Input input; struct { int pad68;')
    types=once(types,'void *resources[4];','}; }; void *resources[4];')
    types=once(types,'int a8;', 'short a8; unsigned char loaded,animflags;')
    return once(types,'Flags flags;', 'union { Flags flags; unsigned short bits; };')

def generate(main,out,once):
    def body(name):
        s=(main/('func_'+name+'.c')).read_text()
        return s[s.index('int func_'+name+'('):]
    submit=body('02025f00')
    submit=once(submit,'Req r;', 'Request r;')
    submit=once(submit,'&r, 0x3c','&r, sizeof r')
    for old,new in [('f0','type'),('f24','a'),('f28','b'),('f30','callback'),('f34','arg')]:
        if submit.count('r.'+old)!=(2 if old in ('f24','f28') else 1):raise ValueError(old)
        submit=submit.replace('r.'+old,'r.'+new)
    submit=once(submit,'strcpy(r.name, o->w74);','if (!memchr(o->w74,0,sizeof r.name)) abort(); strcpy((char *)r.name,o->w74);')
    submit=once(submit,'o->h16a |= 0x400;', 'o->flags.b10=1;')
    finish=(main/'func_02025fd0.c').read_text()
    finish=finish[finish.index('void func_02025fd0('):]
    finish=once(finish,'state_h16a_t *p','void *p')
    finish=once(finish,'p->h_16a &= ~0x400u;', '((Obj *)p)->flags.b10=0;')
    init=body('020258c4')
    init=once(init,'Header saved;', 'unsigned char saved[offsetof(Obj,pad68)];')
    init=once(init,'saved = o->head;', 'memcpy(saved,o,sizeof saved);')
    init=once(init,'0x16c);','sizeof *o);')
    init=once(init,'o->head = saved;', 'memcpy(o,saved,sizeof saved);')
    init=once(init,'Config *c)', 'Config *c,const Config *source)')
    init=once(init,'o->cfg = *c;', '''o->pad68=c->w[0];
    o->w6c=config_ref(source,1); o->w70=config_ref(source,2); o->w74=config_ref(source,3);
    memcpy(&o->w78,&c->w[4],7*sizeof(int));''')
    init=once(init,'o->pos = *(Vec *)((char *)c + 0x1c);','o->pos = o->raw;')
    for i,f in enumerate(('d0','d4','d8')):
        init=once(init,'o->'+f+' =','o->v3.'+'xyz'[i]+' =')
    init=init.replace('o->flags','o->bits')
    close=body('02025a10')
    close=once(close,'o->s[6].ha &= ~1;', 'o->flags.b0=0;')
    for old,new in [('0x103','offsetof(Obj,s0.mode)+1'),('o->slots[i].id','AXIS(i)->id')]:
        init=once(init,old,new)
    close=once(close,'0x103','offsetof(Obj,s0.mode)+1').replace('o->s[i].h0','AXIS(i)->id')
    release=body('020245e8')
    release=once(release,'void *p','Obj *p')
    release=once(release,'*(int *)p == 0','!p->pc')
    release=once(release,'*(unsigned short *)((char *)p + 0x16a)','p->bits')
    release=once(release,'(unsigned)(h << 29)','((unsigned)h << 29)')
    release=once(release,'*(int *)p = 0;', 'p->pc=NULL;')
    runner=(main/'func_02024630.c').read_text()
    runner=runner[runner.index('#define EVAL'):]
    runner=once(runner,'    Settings *settings = &data_0219a8ec;', '')
    # Keep complete cases from the original switch. Trap before any unsupported
    # command, including borrowed resources.
    enabled={0x40,0x41,0x42,0x43,0x44,0x45,*range(0x46,0x57),*range(0x58,0x5d),0x5f,0x65,0x66,0x67,0x68,0x69,0x6a}
    a=runner.index('        case 0x40:')
    b=runner.index('        }\n        if(o->pc!=start)',a)
    cases=re.split(r'(?m)(?=^        case 0x)',runner[a:b])
    kept={int(c[13:17],16):c for c in cases if c}
    runner=runner[:a]+''.join(kept[k] for k in sorted(enabled))+'''        default: fprintf(stderr,"Unbound card command %08x\\n",word); abort();
'''+runner[b:]
    runner=once(runner,'func_020258c4(o,&((Config *)o->pc[1])[n]);',
        'const Config *src=config(o->pc+1,n); Config c=*src; func_020258c4(o,&c,src);')
    runner=once(runner,'Config c=((Config *)o->pc[1])[n];','const Config *src=config(o->pc+1,n); Config c=*src;')
    runner=once(runner,'func_020258c4(o,&c);','func_020258c4(o,&c,src);')
    runner=runner.replace('Config *c=(Config *)o->pc[1];','Input c=command_input(o->pc+1,n);')
    runner=runner.replace('func_02025fe4(o,&c[n],','func_02025fe4(o,&c,')
    runner=once(runner,'o->target->busy.b1','o->target->active')
    runner=re.sub(r'\(struct Obj020\w+ \*\)o','o',runner)
    runner=once(runner,'(state_0200c558_t *)o->target','o->target')
    runner=once(runner,'q.id=(int)o','q.id=o')
    runner=runner.replace('<<4;', '*16;').replace('(Entry **)o','(void *)o')
    runner=once(runner,'(void *)o->pc[1]', 'required(o->pc+1)')
    runner=once(runner,'((void **)o->pc[1])[n]', 'required((const unsigned *)required(o->pc+1)+n)')
    for n in (1,2):
        runner=once(runner,f'((Config *)o->pc[1])[n].w[{n}]',f'config_ref(config(o->pc+1,n),{n})')
    return '''
#include <stdio.h>
#include <stdlib.h>
#include "script-request.h"
extern int ScriptObject_ReadOperand(void *,int,int), ScriptObject_RunCommand(void *);
extern int func_02022580(int),func_02022644(void *,State *,Vec *),func_0202290c(void *,State *,Vec *);
extern void *func_02022290(int);
extern const void *duel_command_ref(const void *);
extern const void *duel_config_at(const unsigned *,int);
_Static_assert(offsetof(Obj,w90)==offsetof(Obj,w78)+24 && sizeof(State)==16,"card fields");
#define AXIS(i) (((State *[]){&o->s0,&o->s1,&o->s2,&o->s3,&o->s4,&o->s5})[i])
static const void *required(const void *p) {
    const void *value=duel_command_ref(p);
    if (!value) abort();
    return value;
}
static const Config *config(const unsigned *pc,int n) {
    const Config *p=duel_config_at(pc,n);
    if (!p) abort();
    return p;
}
static const void *config_ref(const Config *c,int i) {
    return c->w[i]?required(c->w+i):NULL;
}
'''+finish+submit+init+close+object_command.generate(main,once)+object_pose.generate(main,once)+release+runner+object_command.probe()
