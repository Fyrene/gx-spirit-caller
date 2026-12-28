#include "list_owner.h"
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern void func_ov002_021e2b3c(void),func_ov002_021e2c5c(void);
extern void func_ov002_02244fe4(int,u32);
extern int pc_call_test_start(PcTrigger *);
extern void Ov002_SendBattleDestroyedMonster(void *,u32);
extern int func_ov002_021afbc4(void);
_Static_assert(offsetof(LegacyEvents,first_result)==0x5b4,"start step");
_Static_assert(offsetof(LegacyEvents,reactions.value)==0x5fc,"battle event words");

/* Keep the actual battle sender, event store, list dispatch, grave
 * lookup and start callback. Only eligibility and queued effects are
 * observed locally. Retain all grave matches for the upper bound. */
int Card_IsMonster(int id){assert(id==0x1234);return 1;}
int func_ov002_021c33e4(int a,int b,int i){assert(a==b && i>=0 && i<2);return 1;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){
    assert((a&32767)==0x32 && b<5 && c==14 && d<=1);
}
void func_ov002_021d9828(u32 e,void *obj,int a,int b){assert(e && obj && !a && !b);}
void Ov002_QueueDependentDepartures(void *o,int p,int i,int f){
    assert(o && (unsigned)p<2 && i<5 && (f&6)==6);
}
void test_discard(int p,int i){
    assert(i==0 && data_ov002_022cf16c.players[p].handCount);
    data_ov002_022cf16c.players[p].handCount--;
    func_ov002_02244fe4(0x1d,0xe000);
}
int main(void){
    LegacyEvents *e=&data_ov002_022ce288;
    int cases=0,peak=0;
    for(int p=0;p<2;p++)for(int slot=0;slot<5;slot++)
    for(int other=0;other<5;other++)for(int flags=0;flags<16;flags++)
    for(int blocked=0;blocked<2;blocked++)for(int nested=0;nested<2;nested++)
    for(int hand=0;hand<=8;hand++){
        memset(e,0,sizeof *e);
        PcReactions *r=&e->reactions;
        data_ov002_022cf16c.players[p].handCount=hand;
        data_ov002_022cf16c.players[p].graveCount=2;
        r->count=32;
        memset(r->kind,0x16,32);
        if(nested)func_ov002_021e2b3c();
        func_ov002_021e2b3c();
        assert(!r->count);
        for(unsigned j=0;j<2;j++){
            unsigned key=2*(17+j)+p;
            Ov002CardWord card={.id=0x1234,.index=17+j,.player=p};
            data_ov002_022cf16c.players[p].grave[j]=card;
            u32 obj[5]={0};
            memcpy(obj,&card,4);
            unsigned value=key|((p^j)<<9)|((j?other:slot)<<10)|(1u<<17)|((1u-(p^j))<<18)|
                (((flags>>(2*j))&3)<<15)|(14u<<19);
            Ov002_SendBattleDestroyedMonster(obj,value);
            assert(r->kind[j]==0x16 && r->value[j]==value);
        }
        func_ov002_021e2c5c();
        assert(r->count==2 && r->active==nested);
        r->blocked=blocked;
        PcTrigger t={.id=0x14a7,.side=p};
        for(int i=0;i<hand+3;i++)
            assert(pc_call_test_start(&t)==(i==hand+2));
        int expected=0;
        if(blocked || nested)for(int j=0;j<2;j++)if(((flags>>(2*j))&3)==3){
            assert(t.target_slots[expected]==2*(17+j)+p);
            expected++;
        }
        assert(t.target_base==expected && func_ov002_021afbc4()==expected);
        assert(r->active==nested && r->count==(unsigned)(blocked?2:hand+2*nested));
        r->blocked=0;
        if(nested)func_ov002_021e2c5c();
        if(expected>peak)peak=expected;
        cases++;
    }
    assert(peak==2);
    printf("Rope battle batches %d peak %d\n",cases,peak);
}
