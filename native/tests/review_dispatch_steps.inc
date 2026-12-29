#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "script_command.h"
#include "script_data.h"
static unsigned code[128];
static PcScriptPart parts[7];
static unsigned *token(unsigned i){assert(i<128);return code+i;}
const void *duel_command_ref(const void *p){return token(*(const unsigned *)p);}
unsigned *duel_script_header(unsigned i){return i==2?code+80:NULL;}
const PcScriptPart *duel_script_parts(unsigned i,unsigned *n){
    assert(i==2);*n=7;return parts;
}
typedef struct {
    PcScriptSlot slot;
    PcScriptState actors[7];
    int events[32],n;
    short shared[32];
} Pool;
static Pool pool;
PcScriptSlot *Script_GetCurrent(void){return &pool.slot;}
static int log_call(int x){assert(pool.n<32);pool.events[pool.n++]=x;return 1;}
#define KIND(i) static void *create##i(const void *p){log_call(20+i); \
    pool.actors[i]=(PcScriptState){.pc=(unsigned *)p};return pool.actors+i;} \
    static int release##i(void *p){assert(p==pool.actors+i);pool.actors[i].pc=NULL;return log_call(10+i);}
KIND(0) KIND(1) KIND(2) KIND(3) KIND(4) KIND(5) KIND(6)
const PcScriptPools pc_script_pools={
 .create={create0,create1,create2,create3,create4,create5,create6},
 .release={release0,release1,release2,release3,release4,release5,release6}};
int Script_SetRequestFlags(int x){pool.slot.unk8|=x;return log_call(x);}
int ScriptObject_WriteLocalValue(void *s,int i,unsigned v){
    assert((unsigned)i<32);((PcScriptState *)s)->values[i]=v;return 1;
}
int Script_SetSharedValue(unsigned i,unsigned v){assert(i<28);pool.shared[i]=v;return 1;}
int ScriptObject_ReadOperand(void *s,int mode,int val){
    if(mode!=1)return mode==0?val:0;
    assert((unsigned)val<64);
    return val<32?pool.shared[val]:((PcScriptState *)s)->values[val-32];
}
int ScriptObject_Calculate(void *s,int op,int idx,int rhs){
    assert(op==0 && idx>=32);return ScriptObject_WriteLocalValue(s,idx-32,ScriptObject_ReadOperand(s,1,idx)+rhs);
}
int ScriptObject_Compare(void *s,unsigned flags,int c,int b){
    assert(flags==1);return ScriptObject_ReadOperand(s,1,c)==b;
}
/* SOURCE */
static int pairs;
static int check(int actor){
    Pool before=pool;
    int a=eur(pool.actors+actor);
    Pool after=pool;
    pool=before;
    int b=ScriptObject_RunCommand(pool.actors+actor);
    assert(a==b && !memcmp(&after,&pool,sizeof pool));
    pairs++;
    return b;
}
static void reset(int actor){
    memset(&pool,0,sizeof pool);
    pool.slot.count=7;
    for(int i=0;i<7;i++){
        pool.slot.entries[i]=(PcScriptEntry){.type=i,.ptr=pool.actors+i};
        pool.actors[i].pc=code+100+i;
    }
    pool.actors[actor].pc=code;
}
int main(void){
    code[80]=0xf1000000;code[95]=0xf0000000;
    for(int i=0;i<7;i++){
        code[81+i*2]=100+i;code[82+i*2]=i;
        code[100+i]=0xf0000000;
        parts[i]=(PcScriptPart){code+100+i,i};
    }
    for(int actor=0;actor<7;actor++)for(int x=0;x<64;x++){
        for(int variant=0;variant<2;variant++){
            reset(actor);
            code[0]=variant?0xfe000000:0xf9022001;
            code[1]=80;
            assert(check(actor) && pool.n==15 && pool.slot.count==7 && pool.slot.unk8==8);
            for(int j=0;j<7;j++)assert(check(j));
        }
        reset(actor);
        PcScriptState *s=pool.actors+actor;
        for(int d=0;d<4;d++){
            code[d*4]=0x10000000;code[d*4+1]=(d+1)*4;
            code[d*4+2]=d?0x11000000:0xff000000|(x&3);
        }
        code[16]=0xf2000000|(x+1);code[17]=0x11000000;
        assert(check(actor) && s->stack[3] && s->pc==code+16);
        s->timer=x+1;
        assert(check(actor) && !s->stack[0] && s->pc==code+3);
        reset(actor);
        code[0]=0xf5000000|(x<<16)|0x8001;code[1]=0xf63f0000|x;
        code[2]=0xf700003f;code[3]=3;
        code[4]=0xfa000120;code[5]=7;
        code[6]=0xfb000120;code[7]=0x00030008;code[8]=16;
        code[9]=0xf8000000;code[10]=16;
        for(int j=0;j<5;j++)code[16+3*j]=0xfc000100;
        code[31]=0x30000000;code[32]=0xfd000000;code[33]=0xf0000000;
        assert(check(actor) && s->pc==code+4);
        s->values[0]=7;assert(check(actor) && s->pc==code+6);
        s->timer=3;if(x&1)s->values[0]=8;
        assert(!check(actor) && s->pc==code+31 && s->active[3]==code+25);
        s->pc++;
        assert(check(actor) && !s->active[0] && !s->active[3]);
        for(int mode=0;mode<2;mode++)for(int j=-1;j<4;j++){
            reset(actor);
            s->values[0]=j;
            code[0]=0xf9002002|(mode<<16);code[1]=40;code[2]=44;
            code[3]=0xf0000000;
            code[40]=code[44]=0x12000000;
            code[41]=code[45]=mode?0x11000000:0xf0000000;
            assert(check(actor));
            if(j<0){s->values[0]=1;assert(check(actor));}
        }
    }
    printf("shared command pairs %d\n",pairs);
}
