#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "zone_context.c"
#include "zone_actions.c"
#define duel gOv002_Duel
#define events gOv002_Chain
typedef struct {unsigned low:13,side:1,middle:8,index:8,high:2;} Entry;
static PcTrigger *current_owner,*expected_owner;
static int enabled,decision;
typedef struct {int n,values[12],error,result;} Trace;
static Trace t;
static int call(int fn,int a,int b,int c){
    int args[]={fn,a,b,c};assert(t.n<=8);memcpy(t.values+t.n,args,sizeof args);t.n+=4;return decision;
}
int Ov002_GetHandActionMask(int c,int p,int i){return call(1,c,p,i);}
int Ov002_GetMonsterActionMask(u16 c,int p,int i){return call(2,c,p,i);}
int Ov002_GetSpellTrapActionMask(u16 c,int p,int i){return call(3,c,p,i);}
int Ov002_GetAreaViewMask(int p,int a){return call(4,p,a,0);}
int Ov002_GetAreaEffectMask(int p,int a){return call(5,p,a,0)<<1;}
int Ov002_GetNormalSummonOrSetMaskByMode(int p,int c,int m,int k){assert(m==1);return call(6,p,c,k);}
static int previous(ReactionCard *p){
    if(duel.selectionKind==4){assert(!p);return 0;}
    assert((void*)p==&events.entries[31+events.depth]);return events.depth;
}
int Ov002_CanActivateSlotAgainstEffect(int p,int a,int i,ReactionCard *q){return call(7,p*2+a,i,previous(q));}
int Ov002_CanActivateHandAgainstEffect(int p,int i,ReactionCard *q){return call(8,p,i,previous(q));}
static int fit(void *owner,int a,int b){assert(owner==expected_owner);return call(9,a,b,0);}
static int filter(int a,int b,int c){return call(10,a,b,c);}
PcFit *pc_slot_filter(int r){assert(r==123);return fit;}
TargetFilter pc_battle_target_filter(int kind,int r){assert((kind==7 || kind==9) && r==123);return filter;}
/* ORIGINAL */
static Trace run(int native,int p,int a,int i){
    t=(Trace){0};duel.unk1d80=17;
    t.result=(native?Ov002_GetSelectionActionMask:original)(p,a,i);
    t.error=duel.unk1d80;return t;
}
int main(void){
    int count=0;
    for(int p=0;p<2;p++){
        duel.players[p].handCount=8;
        for(int i=0;i<8;i++){
            duel.players[p].hand[i].id=50+p+i;
            duel.players[p].hand[i].index=i+120;duel.players[p].hand[i].player=p;
        }
        for(int i=0;i<11;i++)duel.players[p].slots[i].card.id=i%3?i+p:0;
    }
    for(int d=0;d<=16;d++)for(int k=1;k<=10;k++)for(int mask=0;mask<32;mask++){
        events.depth=d;expected_owner=&events.entries[31+d];
        PcTrigger *outer=pc_swap_list_owner(expected_owner);
        gOv002_DuelInfo[1]=mask&1;duel.selectionPlayer=mask>>1&1;
        duel.selectionActive=mask>>2&1;duel.selectionKind=k;
        enabled=mask>>3&1;decision=mask>>4;duel.selectionFilter=enabled?123:0;
        for(int p=0;p<2;p++)for(int a=0;a<16;a++)for(int i=0;i<=(a<11?10-a:9);i++){
            Trace x=run(0,p,a,i),y=run(1,p,a,i);
            assert(!memcmp(&x,&y,sizeof x));count++;
        }
        assert(pc_swap_list_owner(outer)==expected_owner);
    }
    /* Stale selectors in branches that never call a predicate. No
     * owner is installed and neither resolver accepts this token. */
    assert(!current_owner);
    duel.selectionFilter=999;
    duel.selectionActive=enabled=1;
    for(int k=7;k<=12;k++)for(int p=0;p<2;p++)for(int a=0;a<32;a++)for(int i=0;i<32;i++){
        if((k==7 || k==9) && (a!=11 || i<8))continue;
        if((k==8 || k==10) && a+i<=10)continue;
        duel.selectionKind=k;
        Trace x=run(0,p,a,i),y=run(1,p,a,i);
        assert(!x.n && !memcmp(&x,&y,sizeof x));count++;
    }
    /* 02259124 ignores this argument on the branches below. Compare
     * with an in-array reference address, never form a bad pointer. */
    duel.selectionKind=5;
    for(int p=0;p<2;p++)for(int a=11;a<16;a++)for(int i=0;i<16;i++){
        duel.selectionPlayer=p^(i&1);
        if(a==11 && i<8 && duel.selectionPlayer==p)continue;
        events.depth=1;
        Trace x=run(0,p,a,i);
        for(int d=-1;d<=17;d+=18){
            events.depth=d;
            Trace y=run(1,p,a,i);
            assert(!memcmp(&x,&y,sizeof x));count++;
        }
    }
    printf("zones %d paired\n",count);
}
