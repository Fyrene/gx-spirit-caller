#undef NDEBUG
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "script_light.h"
#include "script_data.h"
typedef struct {short v[12];} Big;
typedef struct {unsigned short v[4];} Small;
typedef struct {short v[16];} Obj;
typedef struct {short x,y,z;} Tri;
typedef struct {
    unsigned *pc;
    int ticks;
    struct {Tri v; short color;} slots[4];
} Context;
_Static_assert(sizeof(Obj)==sizeof(((PcLightScript*)0)->slots),"light payload");
static Big gDefaultLightDirections={/* VECTORS */};
static Small gScriptLightColours={/* COLORS */};
static PcLightDefaults defaults;
const PcScriptPools pc_script_pools={0};
const PcLightDefaults *pc_light_defaults(void){return &defaults;}
void VEC_Fx16Normalize(short *,short *);
static int budget,n,trace[32];
static void *active;
int ScriptObject_ReadOperand(void *o,int mode,int val){
    assert(o==active && n<32);
    trace[n++]=mode*65536+val;
    return val;
}
int ScriptObject_RunCommand(Context *o){assert(o==active);return budget--<=0;}
int pc_run_command(PcScriptState *s,const PcScriptPools *p){
    assert(s==active && p==&pc_script_pools);
    return budget--<=0;
}
/* SOURCE */
static int steps;
static void run(Context *e,PcLightScript *p,int commands){
    active=e; budget=commands; n=0;
    int r=eur(e),expected[32],count=n;
    memcpy(expected,trace,n*sizeof(int));
    active=&p->state; budget=commands; n=0;
    assert(Script_UpdateLights(p)==r && count==n && !memcmp(trace,expected,n*sizeof(int)));
    assert(e->pc==p->state.pc && e->ticks==p->state.timer);
    assert(!memcmp(e->slots,p->slots,sizeof e->slots));
    steps++;
}
int main(void){
    memcpy(defaults.direction,gDefaultLightDirections.v,24);
    memcpy(defaults.colors,gScriptLightColours.v,8);
    unsigned live[][3]={/* WORDS */};
    Context original={0};
    PcLightScript native={0};
    for(unsigned i=0;i<sizeof live/sizeof *live;i++){
        original.pc=native.state.pc=live[i];
        run(&original,&native,1);
    }
    for(unsigned i=0;i<4;i++)for(unsigned c=0;c<32768;c++){
        unsigned modes=((c&255)<<16)|i;
        unsigned words[]={0x30000000,0x31000000|modes,0xf0000800,0x400,
                          0x32000000|modes,(c&31)|((c>>5&31)<<16),c>>10,0x30000000};
        Context e={.pc=words,.ticks=5};
        PcLightScript p={.state={.pc=words,.timer=5}};
        run(&e,&p,0);
        run(&e,&p,1);
        run(&e,&p,2);
        assert(p.slots[i].color==c);
        run(&e,&p,0);
        run(&e,&p,1);
        for(int j=0;j<2;j++){
            assert(release_eur(&e.pc)==Script_ReleaseLightSet(&p));
            assert(!e.pc && !p.state.pc);
        }
    }
    printf("%d paired light updates\n",steps);
}
