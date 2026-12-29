#undef NDEBUG
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script_bg.h"
#include <nitro/types.h>
typedef struct {int a,b,x,y,e,f,g,h;} Record;
static Record records[4];
static const char *paths[]={"a","b","c","d"};
static unsigned char host_io[8192];
const PcScriptPools pc_script_pools={0};
static PcScriptBg *active;
static int budget,stall;
typedef struct {int n,e[32][6];} Log;
static Log events;
static void mark(int a,int b,int c,int d,int e,int f){
    int row[]={a,b,c,d,e,f};
    assert(events.n<32);
    memcpy(events.e[events.n++],row,sizeof row);
}
static int ScriptObject_RunCommand(PcScriptBg *o){assert(o==active);return budget--<=0;}
static int pc_run_command(PcScriptState *s,const PcScriptPools *p){
    assert(s==&active->state && p==&pc_script_pools);return budget--<=0;
}
static int ScriptObject_ReadOperand(void *o,int mode,int val){
    assert(o==active);mark(1,mode,val,0,0,0);return val;
}
static const unsigned *duel_bg_at(const unsigned *p,int i){assert(*p==7);return (unsigned *)&records[i];}
static const char *duel_command_ref(const unsigned *p){return paths[*p];}
static const char *duel_path_ref(const unsigned *p,int i){assert(*p==8);return paths[i];}
static void *Script_GetSharedHandle(int i){return (void *)paths[i];}
static int load_record(PcScriptBg *o,Record *r){
    PcBgInput in={.name=paths[r->a],.colors=r->b&255,.size=r->b>>8,.offset=r->x,.palette=r->y,
        .position={.x=r->e,.y=r->f,.z=r->g},.flags=r->h};
    return Script_ResetBackground(o,&in);
}
static unsigned Vram_GetBgExtPaletteBanks(void){return 32;}
int LoadQueue_AddOrReplace(Request *r){
    assert(r->sub==&active->target && r->arg==active && r->callback==Script_FinishBackgroundLoad);
    mark(2,r->a,r->b,r->sub->x,r->sub->y,r->name[0]);return 1;
}
int LoadQueue_CancelParts(Query *q){
    assert(q->id==active);mark(3,q->type,q->mode,0,0,0);return 1;
}
static u16 buffer[16384];
static void *Memory_AllocForGroup(int size,int align,int group){
    assert((unsigned)size<=sizeof buffer);mark(4,size,align,group,0,0);return buffer;
}
static void Memory_FreeBlock(void *p){assert(p==buffer);mark(5,0,0,0,0,0);}
static void MIi_CpuClear16(int v,void *p,unsigned n){
    assert(p==buffer);for(unsigned i=0;i<n/2;i++)buffer[i]=v;
}
int Script_UploadBackgroundPalette(PcScriptBg *o,const void *p,unsigned offset,unsigned n){
    assert(p==buffer && o==active);
    for(unsigned i=0;i<n/2;i++)assert(buffer[i]==buffer[0]);
    mark(6,offset,n,buffer[0],o->layer,0);return 1;
}
int Script_SetBackgroundPaletteTransition(PcScriptBg *o,int v,int d){mark(7,v,d,o->busy,0,0);return 1;}
void pc_end_motion(PcMotionState *s){s->active=0;}
int Script_RunMotionCommand(PcScriptState *s,PcMotionState *m,PcMotionVector *v){
    assert(s==&active->state && m==&active->motion && v==&active->position);
    mark(8,stall,0,0,0,0);m->active=1;if(!stall)s->pc+=3;return stall;
}
int Script_UpdateMotion(PcScriptState *s,PcMotionState *m,PcMotionVector *v){
    assert(s==&active->state && m==&active->motion && v==&active->position);
    mark(9,v->x,v->y,v->z,m->mode,0);v->x+=16;return 1;
}
/* SOURCE */
static int pairs;
static void step(PcScriptBg *o,int wait){
    PcScriptBg copy=*o;
    unsigned char before[8192],after[8192];
    memcpy(before,host_io,8192);
    stall=wait;
    active=&copy;events=(Log){0};budget=1;
    int status=eur(&copy);
    Log expected=events;
    memcpy(after,host_io,8192);
    memcpy(host_io,before,8192);
    active=o;events=(Log){0};budget=1;
    assert(Script_UpdateBackground(o)==status);
    assert(!memcmp(&expected,&events,sizeof events) && !memcmp(after,host_io,8192));
    /* C does not define padding after size or after flags. */
    size_t a=offsetof(PcBgInput,size)+sizeof copy.input.size;
    size_t b=offsetof(PcBgInput,flags)+sizeof copy.input.flags;
    memcpy((u8 *)&copy.input+a,(u8 *)&o->input+a,offsetof(PcBgInput,offset)-a);
    memcpy((u8 *)&copy.input+b,(u8 *)&o->input+b,sizeof copy.input-b);
    assert(!memcmp(&copy,o,sizeof copy));pairs++;
}
int main(void){
    Record live[]={/* ROWS */};
    for(unsigned i=0;i<sizeof live/sizeof *live;i++)for(unsigned layer=0;layer<8;layer++){
        records[0]=live[i];
        unsigned stream[]={0x70000000,7,0x72000000,16,0x80000000,0x73000000};
        PcScriptBg obj={.state={.pc=stream},.layer=layer};
        step(&obj,0);step(&obj,0);step(&obj,0);
    }
    for(int i=0;i<4;i++)records[i]=(Record){i,256*i+(i&1),0x4000*i,32*i,-16*i,48*i,64,3};
    for(unsigned x=0;x<4096;x++){
        unsigned ix=x&3,mask=(x&255)<<16;
        unsigned data[]={0x74000000|(x>>2&7),0x70000000|ix,7,0x6e000000,
            0x71000000|ix,7,(x&32)?0x80000000:64,(x&64)?0x80000000:16,
            0x72000000,(x&128)?0x80000000:128,(x&256)?0x80000000:8,
            0x75000000|(x>>9&1),0x78000000|ix,0x76000000|mask,0x8000ffff,x,
            0x77000001,0,0,0x6b000000,0,0,0,0x6c000000,x,128,(x&31)|((x>>5&31)<<16),ix,
            0x6d000000|mask,x|((x&1)?0xffff0000:0x100000),0x4e000000,ix,
            0x4e010000|ix,8,0x4e020000|ix,0x73000000};
        PcScriptBg o={.state={.pc=data,.timer=20}};
        memset(host_io,(int)x,8192);
        step(&o,0);step(&o,0);assert(o.busy);
        step(&o,0);assert(o.state.pc==data+3);Script_FinishBackgroundLoad(&o);step(&o,0);
        for(int i=0;i<5;i++)step(&o,0);
        step(&o,1);step(&o,0);step(&o,0);
        assert(o.busy && o.state.pc==data+23);
        step(&o,0);assert(o.state.pc==data+23);Script_FinishBackgroundLoad(&o);
        for(int i=0;i<6;i++)step(&o,0);
        assert(!o.active && o.state.pc==data+sizeof data/4);
    }
    printf("paired background steps %d\n",pairs);
}
