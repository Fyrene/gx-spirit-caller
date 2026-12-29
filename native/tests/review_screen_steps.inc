#undef NDEBUG
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script_screen.h"
#include <nitro/types.h>
_Alignas(4) unsigned char host_io[8192];
static void *resolve(const void *p,int n){
    const unsigned char *b=p;
    assert(b>=host_io && b+n<=host_io+sizeof host_io);
    return (void *)p;
}
void Blend_SetWeightsAndBrightness(u16 *,int,int,int,int,int);
const PcScriptPools pc_script_pools={0};
static int budget,wait_tick;
static PcScreenScript *current;
static int calls[32],n;
static int ScriptObject_RunCommand(PcScreenScript *o){assert(o==current);return budget--<=0;}
static int pc_run_command(PcScriptState *s,const PcScriptPools *p){
    assert(p==&pc_script_pools && s==&current->state);
    return budget--<=0;
}
static int ScriptObject_ReadOperand(void *o,int mode,int val){
    assert(o==current && n<32);
    calls[n++]=mode*65536+val;
    return val;
}
static int lane(PcMotionState *s,PcMotionVector *v){
    PcScreenScript *o=current;
    if(s==&o->s0 && v==&o->v0)return 0;
    if(s==&o->s1 && v==&o->v1)return 1;
    if(s==&o->s2 && v==&o->v2)return 2;
    assert(s==&o->s3 && v==&o->v3);return 3;
}
int Script_RunMotionCommand(PcScriptState *state,PcMotionState *s,PcMotionVector *v){
    assert(state==&current->state && n<32);
    calls[n++]=100+lane(s,v);
    s->active=1;
    if(!wait_tick)state->pc++;
    return wait_tick;
}
int Script_UpdateMotion(PcScriptState *state,PcMotionState *s,PcMotionVector *v){
    assert(state==&current->state && n<32);
    calls[n++]=200+lane(s,v);
    s->vector=*v;
    return 1;
}
/* SOURCE */
static int pairs;
static void tick(PcScreenScript *o,int commands,int wait){
    static unsigned char before[8192],after[8192];
    PcScreenScript ref=*o;
    int log[32],length;
    memcpy(before,host_io,sizeof before);
    current=&ref;budget=commands;wait_tick=wait;n=0;
    int a=eur_step(&ref);
    memcpy(after,host_io,sizeof after);
    memcpy(log,calls,sizeof log);length=n;
    memcpy(host_io,before,sizeof before);
    current=o;budget=commands;n=0;
    assert(Script_UpdateEffect(o)==a && length==n && !memcmp(log,calls,n*sizeof(int)));
    assert(!memcmp(o,&ref,sizeof ref) && !memcmp(host_io,after,sizeof after));
    assert(eur_draw(&ref)==1);
    memcpy(before,host_io,sizeof before);
    memcpy(host_io,after,sizeof after);
    assert(Script_ApplyEffect(o)==1);
    assert(!memcmp(o,&ref,sizeof ref) && !memcmp(host_io,before,sizeof before));
    pairs++;
}
static void competing_windows(void){
    for(unsigned a=0;a<4;a++)for(unsigned b=0;b<4;b++)
    for(unsigned f=0;f<16;f++){
        unsigned script[2][4]={{0xa1000000|a,0xa6000003,0xa700000c,0xa2000000},
                               {0xa1000000|b,0xa6000030,0xa7000005,0xa2000000}};
        PcScreenScript actors[2]={0};
        for(int i=0;i<2;i++){
            actors[i].state.pc=script[i];
            actors[i].v1.x=i*160;
            actors[i].v2.x=1600+i*320;
            actors[i].v2.y=1600;
            actors[i].active=1;
        }
        memset(host_io,(int)(f*17),sizeof host_io);
        for(int i=0;i<4;i++){
            int first=(f>>i)&1;
            tick(&actors[first],1,0);
            tick(&actors[1-first],1,0);
        }
    }
}
int main(void){
    competing_windows();
    for(unsigned w=0;w<4;w++)for(unsigned engine=0;engine<2;engine++)
    for(unsigned x=0;x<4096;x++){
        memset(host_io,(int)x,sizeof host_io);
        unsigned mode=(x&255)<<16;
        unsigned data[]={0xa1000000|mode|w,0xa6000000|mode|(x&63),0xa7000000|mode|(x>>6),
            0xa3000000|mode,(x&1)?0xfff0fff0:0x00100010,(x&2)?0x00c00100:0x00400080,
            0xa4000000,0xa5000000,0xa2000000,0xa0000000,
            0xa9000000|mode|engine,(x&63)|((x>>6)<<16),0xaa000000|mode|((x>>2)&1),0xa8000000};
        PcScreenScript o={.state={.pc=data,.timer=4},.active=(x>>3)&1};
        int f=(int)(x%33)-16;
        o.v0.x=f*16;o.v0.y=-f*16;
        o.v3.x=(f+16)*8;o.v3.y=(16-f)*8;o.v3.z=f*16;
        tick(&o,0,0);
        for(int i=0;i<4;i++)tick(&o,1,0);
        for(int i=0;i<2;i++){tick(&o,1,1);tick(&o,1,0);}
        tick(&o,1,0);
        tick(&o,1,1);tick(&o,1,0);
        tick(&o,2,0);
        tick(&o,1,1);tick(&o,1,0);
        assert(o.state.pc==data+14);
    }
    printf("%d paired screen updates and draws\n",pairs);
}
