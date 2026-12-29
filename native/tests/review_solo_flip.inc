#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/battle/flip.c"
#include "pc/links/func_ov002_021df2c4.c"
/* TYPES */
_Static_assert(sizeof(Event)==4 && sizeof(Obj)==20,"packed");
Ov002Duel gOv002_Duel;
Ov002Battle gOv002_Battle;
_Alignas(8) Ov002Slot gOv002_SavedBattleSlots[2];
S gOv002_BattleSides[2];
typedef struct {int n,v[48];} Trace;
static Trace trace;
static int mask,id;
static int call(int a,int b,int c,int d,int e){
    int args[]={a,b,c,d,e};
    assert(trace.n<=43);memcpy(trace.v+trace.n,args,sizeof args);trace.n+=5;return 0;
}
int Ov002_CanFlipSummon(int p,int i){call(1,p,i,0,0);return mask&1;}
int Ov002_GetSlotCardId(int p,int i){call(2,p,i,0,0);return id;}
int Ov002_CountSpellsAndTrapsWithFilters(int p,int a,int b,int c){call(3,p,a,b,c);return mask>>1;}
int Ov002_CountFittingSlotsOf(void *card,int p){
    call(4,p,0,0,0);memcpy(trace.v+trace.n,card,24);trace.n+=6;return mask&2;
}
int Card_GetFlipKind(int v){call(5,v,0,0,0);return 3;}
int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p){call(6,p-gOv002_SavedBattleSlots,0,0,0);return id;}
int Card_IsToken(int v){call(7,v,0,0,0);return mask&1;}
int Ov002_GoesToGrave(int v){call(8,v,0,0,0);return mask&2;}
int Ov002_IsBattleCardEffectEnabled(S *p){call(9,p-gOv002_BattleSides,0,0,0);return mask&4;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){call(10,a,b,c,d);}
void Ov002_RecordEvent(int a,u32 b){call(11,a,b,0,0);}
void Ov002_HandleSlotDepartureEffects(DepartureEvent e,Ov002Slot *p,int a,u32 b){call(12,e.raw,p-gOv002_SavedBattleSlots,a,b);}
static void eur_record(Event e,Obj *p,int a,u32 b){
    u32 v;memcpy(&v,&e,4);call(12,v,(Ov002Slot *)p-gOv002_SavedBattleSlots,a,b);
}
void Ov002_QueueDependentDepartures(Ov002Slot *p,int a,int b,int c){call(13,p-gOv002_SavedBattleSlots,a,b,c);}
/* SOURCES */
int main(void){
    int n=0;
    for(id=0;id<8192;id++)
    for(int p=0;p<2;p++)
    for(int i=0;i<5;i++)
    for(mask=0;mask<8;mask++){
        Ov002Player *player=&gOv002_Duel.players[p];
        player->handCount=mask;player->slots[i].card=(Ov002CardWord){.index=id&255,.player=p};
        trace=(Trace){0};int r=eur_flip(p,i);Trace t=trace;trace=(Trace){0};
        assert(Ov002_AiShouldFlipBeforeTribute(p,i)==r && !memcmp(&t,&trace,sizeof t));n++;
    }
    printf("%d flip pairs\n",n);
    n=0;
    for(int k=0;k<3;k++)
    for(int i=0;i<2;i++)
    for(int side=0;side<2;side++)
    for(int v=0;v<512;v++)
    for(mask=0;mask<32;mask++){
        id=k==0?0:k==1?0x16f8:1;
        gOv002_Battle=(Ov002Battle){.player=side,.other=1-side,.slot=v%5,.otherSlot=(v+1)%5};
        Ov002Slot *slot=&gOv002_SavedBattleSlots[i];
        slot->card=(Ov002CardWord){.index=v>>1,.player=v&1};
        slot->value=(mask>>3)&1;slot->active=mask>>4;
        trace=(Trace){0};int r=eur_drop(i);Trace t=trace;trace=(Trace){0};
        assert(Ov002_QueueTributeCardInBattleBuffer(i)==r && !memcmp(&t,&trace,sizeof t));n++;
    }
    printf("%d departure pairs\n",n);
}
