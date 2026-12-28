#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "menu/menu.h"

typedef unsigned u32;
typedef unsigned short u16;
static struct { int state,busy; } data_ov002_022d0f2c;
static struct { int dialogResult; } data_ov002_022cf16c;
static struct { int count; } data_ov002_022cdc78;
_Alignas(8) static unsigned char host_io[0x2000];
static int seed,entries[8],ids[8];
typedef struct { int n,args[192],ranks[8],answer,state; } Trace;
static Trace t;
static int log_call(int op,int x){
    assert(t.n<191);
    t.args[t.n++]=op;t.args[t.n++]=x;
    return x;
}
#define Task_InvokeLocked(p) log_call(1,(p)==entries)
#define func_ov002_022b0444(i) log_call(2,i)
#define func_ov002_0229f3b4(p) log_call(3,(p)->value)
#define func_ov002_022a1784(p) log_call(4,seed&1)
#define func_ov002_022a1870(p) log_call(5,seed&2)
#define func_ov002_0226b3f0() log_call(6,seed&4)
#define func_ov002_022477d8() log_call(7,seed&4)
#define func_ov002_022a16fc(p) log_call(8,seed&8)
#define Touch_IsHeld() log_call(9,seed&16)
#define Touch_IsReleased() log_call(10,seed&32)
#define func_ov002_022b2048(p) log_call(11,(p)->total)
#define func_ov002_022a10fc(p,i) log_call(12,i)
#define func_ov002_021afaf0() log_call(13,1+seed%4)
#define func_ov002_021afbc4() log_call(14,8)
#define func_ov002_021aff78(i) log_call(15,t.ranks[i])
#define func_ov002_021afb64(i) log_call(16,i)
void func_ov002_0229f9a4(PcMenu *p,int m,uintptr_t v,unsigned bits){
    assert(m==32 && !v && bits==p->bits);log_call(17,m);
}
void func_ov002_022a19a8(PcMenu *p){log_call(18,p->index);}
void func_ov002_022a1e60(PcMenu *p){log_call(19,p->index);}
void func_ov002_0229f788(void *p){((PcMenu *)p)->closing=1;log_call(20,data_ov002_022cf16c.dialogResult);}
int func_ov002_022abf88(PcMenu *p,int i){return log_call(21,p->entries[i]);}
int func_ov002_022ac028(PcMenu *p,int i){return log_call(22,t.ranks[p->entries[i]]);}
static void func_ov002_021aff4c(int i,int rank){t.ranks[i]=rank;log_call(23,i*16+rank);}
/* BODIES */
static Trace run(PcMenu *p,int pc){
    memset(&t,0,sizeof t);
    for(int i=0;i<8;i++)t.ranks[i]=(seed+i)%4;
    data_ov002_022cf16c.dialogResult=-1;
    data_ov002_022d0f2c.state=(seed>>6)%3;
    data_ov002_022d0f2c.busy=(seed>>7)%3-1;
    memset(host_io+0x1000,seed,80);
    if(pc)func_ov002_022a215c(p);else original(p);
    t.answer=data_ov002_022cf16c.dialogResult;
    t.state=data_ov002_022d0f2c.state;
    return t;
}
int main(void){
    int n=0;
    data_ov002_022cdc78.count=8;
    for(int i=0;i<8;i++)entries[i]=7-i;
    for(int mode=-80;mode<=32;mode++)for(seed=0;seed<512;seed++)
    for(int b=0;b<6;b++){
        PcMenu a={.active=seed!=0,.mode=mode,.count=8,.index=seed%8,.total=seed%3,
                  .invalid=1,.selection=1,.cursor=1,.entries=entries,.ids=ids,
                  .fade=seed%18,.closing=seed%5==0,.options=3,.bits=0x07310002};
        for(int i=0;i<8;i++)a.icons[i]=(1+i)|((i&1)<<15);
        for(int i=0;i<3;i++)a.buttons[i]=(PcMenuButton){.f0=i>=b%3,.state=b<3?16:15,.value=10+i};
        PcMenu c=a;
        Trace ref=run(&a,0);
        unsigned char image[80];memcpy(image,host_io+0x1000,80);
        Trace got=run(&c,1);
        assert(!memcmp(&a,&c,sizeof a) && !memcmp(&ref,&got,sizeof ref));
        assert(!memcmp(image,host_io+0x1000,80));n++;
    }
    printf("%d menu update pairs\n",n);
}
