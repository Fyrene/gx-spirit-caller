"""Use the EUR model command with native resources and local archive views."""
import re

def generate(main,once):
    def fn(name):
        s=(main/f'func_020{name}.c').read_text()
        return s[s.index(f'int func_020{name}('):]
    alloc=''
    for n in ('bca8','bce4','bd20',):
        s=(main/f'func_0200{n}.c').read_text()
        alloc+=once(s[s.index('void *func_'):],'(void *)size,','size,')
    alloc+='extern unsigned char gSharedState[];\n'
    for n,off,count,typ,field,addr,idx in (
        ('0c078','18','24','Dst_0200b250','w18','25c','260'),
        ('0c284','1c','28','DestEntry_0200b2f4','f8','264','268')):
        t=once(fn(n),'void *a,','Context *a,')
        line=next(line for line in t.splitlines() if 'unsigned int v =' in line)
        t=once(t,line,f"""    if((unsigned)idx>=(unsigned)a->model.f{count}) abort();
    unsigned int v=(({typ} *)a->model.f{off})[idx].{field};""")
        for offset,kind,label in ((addr,'unsigned int','addr'),(idx,'int','index'),('7c','unsigned int','flags2')):
            member=label+('2' if count=='28' and label!='flags2' else '')
            t=once(t,f'*({kind} *)((char *)a + 0x{offset})','a->'+member)
        alloc+=t
    for n,off,name in (('0c65c','6c','a'),('0c6ac','70','b'),('0c6fc','74','c'),
                       ('0c74c','78','d'),('26ed8','154','w154'),('26f28','158','w158')):
        if '_pad[0x'+off+']' not in (main/f'func_020{n}.c').read_text():raise ValueError(n)
        t=once(fn(n),'struct Obj020'+n+' *obj',('Obj' if n.startswith('2') else 'Context')+' *obj')
        t=once(t,'if (idx < 0)', 'if (idx>=32) abort();\n    if (idx < 0)')
        alloc+=t.replace('obj->flags','obj->'+name)
    alloc+=fn('2695c').replace('MainObj *o','Obj *o').replace('o->p;', 'o->target;').replace('o->flags','o->animflags')
    close=fn('264f0').replace('Main *o','Obj *o').replace('Resources *p = &o->resources;', '')
    for old,new in [('p->tasks[i]','o->resources[i+1]'),('p->task','o->resources[0]'),
                    ('p->object','o->target'),('p->borrowed','o->loaded'),('o->entries[i].active','AXIS(i)->flag'),
                    ('o->entries[i].id','AXIS(i)->id'),('o->active','o->flags.b0')]:
        close=close.replace(old,new)
    s=fn('25fe4')
    s=once(s,'Saved saved; Archive archive; char path[32];','unsigned char saved[offsetof(Obj,input)]; size_t size;')
    s=once(s,'saved=o->saved;', 'memcpy(saved,o,sizeof saved);')
    s=once(s,'0x16c); o->saved=saved;', 'sizeof *o); memcpy(o,saved,sizeof saved);')
    s=re.sub(r'\*\(int \*\)\(\(char \*\)o\+0x(15[48])\)',r'o->w\1',s)
    s=once(s,'o->alpha=0x1f0; o->d4=0; o->d8=0;', 'o->v3.x=0x1f0; o->v3.y=0; o->v3.z=0;')
    s=re.sub(r'o->(b[0125])=',r'o->flags.\1=',s).replace('o->top=15','o->bits|=0xf000')
    s=once(s,'o->slots[i].id=-1; o->slots[i].on=0;', 'AXIS(i)->id=-1; AXIS(i)->flag=0;')
    a=s.index(' if(id>=0)')
    b=s.index(' data_02186af0=',a)
    s=s[:a]+''' Context *shared=parent>=0?related(parent)->target:NULL;
 if(parent>=0 && !shared) abort();
 if(id>=0) {
  o->resources[0]=related(id)->resources[0];
  o->a8=id; o->loaded=1;
 } else {
 o->resources[0]=duel_file_load(in->file,4,0);
 o->loaded=0; Script_SetSharedValue(28,0);
 }
'''+s[b:]
    s=s.replace('data_02186af0','gObject3dState.f8').replace('data_02186af8','gObject3dState.f10')
    a=s.index(' sprintf(path')
    b=s.index('  *(void **)(o->a4+0xa0)',a)
    s=s[:a]+''' o->resources[3]=member_data(o,in->model,&size);
 model=duel_model_open(o->resources[3],size); if(!model) abort(); }
 if(in->d) {
  anim=animation(o,in->d,open_color); o->animflags|=8;
  o->target=shared?func_0200efe0(model,shared,anim,1):func_0200eef0(model,anim,1);
  if(!o->target) abort();
'''+s[b:]
    s=once(s,next(x for x in s.splitlines() if 'else if(parent' in x),' } else if(shared) o->target=func_0200ef60(model,shared);')
    s=once(s,' Task_InvokeLocked(model);',' if(!o->a4) abort(); Task_InvokeLocked(model);')
    s=once(s,' if(in->e) {', ' if(in->e) { fputs("Unbound fifth animation",stderr); abort(); }')
    s=s[:s.index('  List *p;',s.index(' if(in->e)'))]+' return 1;\n}\n'
    for name,field,reader in [('a','f80','pose'),('b','f90','material'),('c','f88','texture')]:
        line=next(x for x in s.splitlines() if 'sprintf(path' in x)
        expr=f'animation(o,in->{name},open_{reader})'
        s=once(s,line,'  o->target->f80='+expr+'; o->animflags|=1;' if name=='a' else
               f'  p={expr}; o->target->{field}=p;')
    s=s.replace('Result2 *p','List *p').replace('o->flags|=', 'o->animflags|=')
    s=re.sub(r'\*\(void \*\*\)\(o->a4\+0x(\w+)\)',r'o->target->f\1',s)
    s=re.sub(r'\(Obj\w+ \*\)o->a4','o->target',s).replace('o->a4','o->target')
    return '''
extern const unsigned *duel_input_at(const unsigned *,int);
extern void *duel_file_load(const char *,int,int),*duel_model_open(const void *,size_t);
extern size_t duel_block_length(const void *);
extern const void *duel_arc_member(void *,size_t,const char *,size_t *);
extern void *open_pose(char *,size_t),*open_texture(char *,size_t),*open_color(char *,size_t),*open_material(char *,size_t);
extern Context *func_0200ef60(Result *,Context *),*func_0200efe0(Result *,Context *,void *,int);
extern void *Script_GetCurrent(void),*Script_FindObject(void *,int,int);
static Obj *related(int id) {
    Obj *o=Script_FindObject(Script_GetCurrent(),3,id);
    if(!o || !o->resources[0]) abort();
    return o;
}
extern Context *func_0200eea8(Result *),*func_0200eef0(void *,void *,int);
extern int func_0200f01c(Context *),Script_SetSharedValue(unsigned,unsigned);
extern int func_0200f044(Context *,int,unsigned,int),func_0200f13c(Context *,unsigned,unsigned,int);
extern int func_0200f2ac(Context *,unsigned,int,int),func_0200f4b4(Context *,unsigned,int,int);
extern int func_0200f684(Context *,unsigned,int,int);
extern void Task_Invoke(void *);
typedef struct {int count; void *items;} List;
static Input command_input(const unsigned *pc,int n) {
    const unsigned *p=duel_input_at(pc,n);
    if(!p) {fprintf(stderr,"Unbound model input %08x[%d]\\n",*pc,n);abort();}
    Input in={.file=required(p),.model=required(p+1)};
    const char **fields[]={&in.a,&in.b,&in.c,&in.d,&in.e};
    for(int i=0;i<5;i++) if(p[2+i]) *fields[i]=required(p+2+i);
    memcpy(&in.pos,p+7,sizeof in.pos);
    memcpy(&in.extra,p+10,4);
    return in;
}
static void *member_data(Obj *o,const char *name,size_t *size) {
    char path[128];
    int n=snprintf(path,sizeof path,"ARC:/%s",name);
    if(n<0 || (size_t)n>=sizeof path) abort();
    void *file=o->resources[0];
    const void *p=duel_arc_member(file,duel_block_length(file),path,size);
    if(!p) {fprintf(stderr,"Unavailable member %s\\n",path);abort();}
    return (void *)p;
}
static void *animation(Obj *o,const char *name,void *(*reader)(char *,size_t)) {
    size_t n;
    char *p=member_data(o,name,&n);
    void *a=reader(p,n);
    if(!a) abort();
    return a;
}
'''+alloc+close+s

def probe():
    return r"""
int duel_probe_model(void *ptr,int *shared,int *borrowed,int *animated,int *pending) {
    Obj *o=ptr;
    if(!o->target || o->flags.b2) return 0;
    Context *m=o->target;
    if(!m->on || !m->draw || !m->release || m->self!=m ||
       !duel_block_length(o->resources[0]) || !o->resources[3]) abort();
    if(m->f27c) {
        Context *owner=m->f27c;
        if(!owner->on || m->model.f18 || m->model.f1c) abort();
        (*shared)++;
    }
    if(o->loaded) (*borrowed)++;
    if(o->animflags) (*animated)++;
    if(m->active || m->refs) (*pending)++;
    return 1;
}
"""
