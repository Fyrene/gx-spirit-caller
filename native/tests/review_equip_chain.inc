#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include "resolve/Ov002_ResolveCollectedPower.c"
/* Independent EUR view for the original resolver. */
struct Self {
    u16 id;
    u16 side:1, slot:5, rest2:10;
    u16 a:2, blocked:1, rest4:13;
    u16 f6, f8, masks[2];
};
Ov002Duel data_ov002_022cf16c;
struct State data_ov002_022ce288;
typedef struct {
    union { struct Self self; PcTrigger trigger; };
    union { struct Self prev; PcTrigger previous; };
    int log[512],count,changed,mask,steps;
} Trace;
static Trace t;
static int valid,allowed;
static jmp_buf stop;
static _Noreturn void missing(int code){longjmp(stop,code);}
_Noreturn void pc_missing_link(const char *s){assert(!strcmp(s,"Ov002_ResolveCollectedPower"));missing(2);}
/* ORIGINAL */
static void event(int value){assert(t.count<512);t.log[t.count++]=value;}
static int index_of(int s,int j){assert((unsigned)s<2 && j>=5 && j<=9);return s*5+j-5;}
int Ov002_IsTargetStillThere(PcTrigger *p,int i,int *out){
    assert((void*)p==&t.self && !i && !out);event(10);return valid;
}
u16 Ov002_GetTargetSlot(struct node *p,int i){
    assert((void*)p==&t.self && !i);event(11);return 0x301;
}
int Ov002_IsEquipCardAt(int s,int j,int id){
    int i=index_of(s,j);assert(id==100+i);event(20+i);return 1;
}
int func_ov002_021b34f4(int lo,int hi,int s,int j){
    int i=index_of(s,j);assert(lo==1 && hi==3);event(30+i);return t.changed>>i&1;
}
int func_ov002_021b3ac0(int s,int j,int lo,int hi){
    int i=index_of(s,j);assert(lo==1 && hi==3);event(40+i);return allowed>>i&1;
}
void Ov002_ChangeEquipTarget(int old,int pair){
    int i=index_of(old&255,old>>8);assert(pair==0x301);event(50+i);t.changed|=1<<i;
}
u32 Ov002_DestroySlots(PcTrigger *p,u32 mask){assert(p==&t.trigger);event(60);t.mask=mask;return 0;}
void func_ov002_021e2b3c(void){event(61);}
void func_ov002_021e2c5c(void){event(62);}
static int run(int port,int previous,int blocked){
    memset(&t,0,sizeof t);
    t.self.f8=0x301;t.self.blocked=blocked;t.self.masks[0]=t.self.masks[1]=0xffff;
    t.prev.side=previous/5;t.prev.slot=5+previous%5;
    if(previous==10)t.prev.slot=0; /* Outside the EUR equip scan (5..9). */
    data_ov002_022ce288.state=0x80;
    int code=setjmp(stop);
    if(code)return code;
    struct Self *p=(previous<10 || port==2) ? &t.prev : NULL;
    do{
        assert(++t.steps<=13);
        int next=port==1?pc_call_Ov002_ResolveCollectedPower(&t.trigger,p?&t.previous:NULL):original(&t.self,p);
        event(next);
        data_ov002_022ce288.state=next;
    }while(data_ov002_022ce288.state);
    return 0;
}
int main(void){
    int equal=0,missing_count=0;
    for(int turn=0;turn<2;turn++)for(int flags=0;flags<4;flags++){
        data_ov002_022cf16c.turnPlayer=turn;
        for(int i=0;i<10;i++){
            data_ov002_022cf16c.players[i/5].slots[5+i%5].card.id=100+i;
            data_ov002_022cf16c.players[i/5].slots[5+i%5].flags=flags<<1;
        }
        for(allowed=0;allowed<1024;allowed++)for(int prev=0;prev<=10;prev++)
        for(int mode=0;mode<3;mode++){
            valid=mode!=1;
            int a=run(0,prev,mode==2);Trace expected=t;
            if(a){
                /* The intercepted EUR read has no defined result. Use the
                 * unmodified nonmatching branch as an independent control. */
                assert(a==1 && prev==10 && flags && allowed && !mode);
                assert(!run(2,prev,mode==2));
                expected=t;
                assert(!expected.prev.f8 && !expected.changed);
                unsigned mask=0;
                for(int i=0;i<10;i++)if(!(allowed&(1<<i)))
                    mask|=1u<<((i/5)*16+5+i%5);
                assert((unsigned)expected.mask==mask);
                missing_count++;
            }else equal++;
            int b=run(1,prev,mode==2);
            assert(!b);
            assert(!memcmp(&expected,&t,sizeof t));
        }
    }
    assert(missing_count==6138 && equal==264198);
    printf("equip %d equal %d base-link nonmatch controls\n",equal,missing_count);
}
