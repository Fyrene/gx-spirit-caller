#undef NDEBUG
#include <assert.h>
#include "card_update.c"
typedef struct {unsigned short low:12,bits:4;} Top;
PcCardPool data_0219a8ec;
SharedState gSharedState;
const PcScriptPools pc_script_pools={0};
unsigned data_020c68cc[8]={8,16,32,64,128,256,512,1024};
static PcCardObject obj;
static PcCardShape shapes[4];
static PcCardInput inputs[4];
static Dst_0200b250 textures[4];
static DestEntry_0200b2f4 palettes[4];
static Context ctx;
_Alignas(4) static char paths[4][8];
static unsigned words[12],end,seed;
typedef struct {int n;unsigned calls[80][4];} Log;
static Log logbook;
static int note(unsigned op,unsigned a,unsigned b,unsigned c){
    assert(logbook.n<80);
    memcpy(logbook.calls[logbook.n++],(unsigned[]){op,a,b,c},16);
    return 1;
}
static int ScriptObject_RunCommand(PcCardObject *o){
    assert(o==&obj && o->state.pc>=words && o->state.pc<=words+end);
    note(1,o->state.pc-words,o->state.timer,o->flags);
    return o->state.pc==words+end;
}
int pc_run_command(PcScriptState *s,const PcScriptPools *p){
    assert(p==&pc_script_pools && s==&obj.state);
    return ScriptObject_RunCommand(&obj);
}
int ScriptObject_ReadOperand(void *s,int mode,int v){
    assert(s==&obj);
    note(2,mode,v,0);
    unsigned op=*obj.state.pc>>24;
    if(op==0x57 || op==0x65 || op==0x66 || op==0x4d)
        return (seed&8)?-1:(int)(seed%4);
    if(op==0x46 || op==0x69 || op==0x6a) return v;
    return (v+seed)&3;
}
int func_02022644(PcScriptState *s,PcMotionState *a,PcMotionVector *v){
    note(3,a-obj.axes,a->mode,v->x);
    if(seed&1)return 1;
    s->pc+=3;return 0;
}
int func_0202290c(PcScriptState *s,PcMotionState *a,PcMotionVector *v){
    return note(4,a-obj.axes,s->timer,v->y);
}
int pc_decode_card_shape(const unsigned *p,int n,PcCardShape *out){
    assert(p==obj.state.pc+1);*out=shapes[n];return 1;
}
int pc_decode_card_input(const unsigned *p,int n,PcCardInput *out){
    assert(p==obj.state.pc+1);*out=inputs[n];return 1;
}
int pc_decode_card_track(const unsigned *p,int n,PcCardInput *out){
    assert(p==obj.state.pc+2);*out=inputs[n];return 1;
}
int func_020258c4(PcCardObject *o,const PcCardShape *s){
    o->shape=*s;return note(5,s->mode,s->texture_address,s->palette);
}
int func_02025fe4(PcCardObject *o,const PcCardInput *s,int id,int parent){
    note(6,s->extra,id,parent);
    if((seed&32) && id<0){o->flags&=~1u;return 0;}
    return 1;
}
int func_02022d54(Query *q){assert(q->id==&obj);return note(7,q->type,q->mode,0);}
int func_02025a10(PcCardObject *o){return note(8,o->flags,0,0);}
int func_020264f0(PcCardObject *o){return note(9,o->flags,0,0);}
int func_02025880(const PcCardObject *o){note(10,o->flags,0,0);return seed&2;}
int func_02025f00(PcCardObject *o){return note(11,o->shape.texture[0],0,0);}
void *func_02022290(int i){return paths[i];}
const void *duel_command_ref(const void *p){assert(p==obj.state.pc+1);return paths[0];}
const char *duel_path_ref(const unsigned *p,int i){assert(p==obj.state.pc+1);return paths[i];}
#define PARAM(fn,id) int fn(Context *t,int n,int v){assert(t==&ctx);return note(id,n,v,0);}
PARAM(func_0200c428,12)
PARAM(func_0200c65c,13)
PARAM(func_0200c6ac,14)
PARAM(func_0200c6fc,15)
PARAM(func_0200c74c,16)
int func_0200c558(Context *t){assert(t==&ctx);return note(17,0,0,0);}
int func_0200c79c(Context *t,int n,unsigned v){assert(t==&ctx);return note(18,n,v,0);}
int func_0200c824(Context *t,int n,const unsigned *p){
    assert(t==&ctx && (const void *)p==paths[0]);return note(19,n,0,0);
}
void func_0202695c(PcCardObject *o,int n,unsigned k,int v){assert(o==&obj);note(20,n,k,v);}
int func_02026b38(PcCardObject *o,int i,unsigned f,const PcCardInput *in){
    assert(o==&obj);note(21,(signed char)i,f,in->extra);return !(seed&16);
}
int func_02026d50(PcCardObject *o,int i,unsigned f){assert(o==&obj);return note(22,i,f,0);}
int pc_override_texture(Context *t,int n,int v,const Dst_0200b250 *r){
    assert(t==&ctx);note(23,n,v,r->a);return note(24,r->h4,r->h6,r->w1c);
}
int pc_override_palette(Context *t,int n,int v){assert(t==&ctx);return note(25,n,v,0);}
static int func_0200bff4(Context *t,int n,int v,PcCardPool *g){
    assert(t==&ctx);note(23,n,v,g->work.mode);
    return note(24,g->work.width,g->work.height,g->work.values[5]);
}
#define func_0200c23c pc_override_palette
int func_02026f78(const int v[3]){return note(26,v[0],v[1],v[2]);}
/* SOURCE */
static const unsigned sites[][4]={/* SITES */};
static void run(int pc){
    memset(&obj,0,sizeof obj);memset(&ctx,0,sizeof ctx);
    memset(&logbook,0,sizeof logbook);
    memset(&data_0219a8ec,0,sizeof data_0219a8ec);
    memset(gSharedState.pad020,0,4);
    obj.state.pc=words;obj.state.timer=seed+33;
    obj.flags=(seed&1)|((seed&2)<<1)|((seed&4)<<8)|0xa300;
    obj.parameters[0]=obj.parameters[1]=0x12345678;
    for(int k=0;k<6;k++){
        obj.axes[k].active=seed>>k;
        obj.axes[k].mode=2;
    }
    obj.position.y=23;obj.rotation.y=-47;obj.scale.y=333;
    for(int i=0;i<3;i++)obj.delta[i].y=19+i;
    ctx.active=seed>>3;
    ctx.model.f18=textures;ctx.model.f1c=palettes;
    ctx.model.f24=ctx.model.f28=4;
    obj.target=&ctx;
    assert((pc?func_02024630(&obj):eur(&obj))==1);
}
static void compare(void){
    run(0);
    Log expected=logbook;
    PcCardObject before=obj; Context target=ctx;PcCardPool pool=data_0219a8ec;
    char dirty[4];memcpy(dirty,gSharedState.pad020,4);
    run(1);
    if(memcmp(&expected,&logbook,sizeof expected)||memcmp(&before,&obj,sizeof obj)||
       memcmp(&target,&ctx,sizeof ctx)||memcmp(&pool,&data_0219a8ec,sizeof pool)||
       memcmp(dirty,gSharedState.pad020,4)){
        fprintf(stderr,"mismatch %08x %u calls %d %d\n",words[0],seed,expected.n,logbook.n);
        abort();
    }
}
int main(void){
    for(int i=0;i<4;i++){
        paths[i][0]='a'+i;
        shapes[i]=(PcCardShape){.mode=i,.format=i+1,.us=i,.vs=7-i,.texflags=i,
            .texture_address=100+i,.palette=200+i,.vertices=(void *)paths[i],.uv=(void *)paths[3-i]};
        inputs[i].extra=i;
        textures[i].w18=palettes[i].f8=i*100;
    }
    unsigned n=0;
    for(unsigned i=0;i<sizeof sites/sizeof *sites+2;i++){
        if(i<sizeof sites/sizeof *sites)memcpy(words,sites[i],16);
        else words[0]=(i&1)?0x4c000000:0x5c000000;
        unsigned op=words[0]>>24;
        end=op==0x41?4:op==0x43 || (op>=0x46 && op<=0x4c) || op==0x60 ||
            (op>=0x67 && op<=0x69)?3:op==0x44 || op==0x45 || (op>=0x51 && op<=0x55) ||
            op==0x58 || op==0x61 || op==0x6e || (op==0x4e && ((words[0]>>16)&15)==2)?1:2;
        for(seed=0;seed<64;seed++){compare();n++;}
    }
    for(seed=0;seed<64;seed++){
        words[0]=0x4e000000;words[1]=1;end=2;compare();n++;
        for(unsigned op=0x67;op<=0x68;op++)for(unsigned mode=0;mode<3;mode++)
        for(int d=-1;d<=1;d++){
            words[0]=op<<24;words[1]=mode;words[2]=100*(seed&3)+d;
            end=3;compare();n++;
        }
    }
    for(seed=0;seed<256;seed++){
        unsigned seq[]={0x45000001,0x46000000,0x80007fff,0xffff,0x56000001,12,
            0x6a000000,0x13572468,0x6e000000,0x44000000};
        memcpy(words,seq,sizeof seq);end=10;compare();
        unsigned replace[]={0x60000000,0x10000,1,0x45000001,0x61000001,0x6e000000};
        memcpy(words,replace,sizeof replace);end=6;compare();
        assert(obj.state.pc==words+((seed&2)?5:6) && obj.state.timer==1);
    }
    printf("card loop %u single steps, 512 chained sequences\n",n);
}
