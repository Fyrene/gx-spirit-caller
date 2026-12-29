#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/ov002_selection.h"
/* LOOKUP */
Row gOv002_SavedBattleSlots[2];
int gOv002_Battle[9];
#define S gOv002_Selection
#define D gOv002_Duel
Ov002Selection S;
Ov002Duel D;
/* START */
static int free_slot, opened, answer, requests, n;
static u16 queue[2][4];
int gOv002_PlayerTypes[2];
static union { int align; u8 bytes[0x700]; } unused_bank;
#define gOv002_Chain unused_bank.bytes
static struct { int value, count; } pc_fusion_work;
int Ov002_CanActivateSummonTrapMonster(Self *self,int x){assert(self && !x);return 1;}
int Ov002_FindFreeMonsterZoneUncapped(int p){assert(p<2);return free_slot;}
int Ov002_CountActiveCards(int id){assert(id==0x135d);return 0;}
int Ov002_FindInHand(unsigned p,unsigned key){assert(p==S.player && key==S.index);return -1;}
void Ov002_PayChainEnergyCost(int p){(void)p;abort();}
void Ov002_BeginSummonPlacement(void){opened++; S.phase=0;}
static int Ov002_LacksPlayerEffect1A1B(int p){assert(p==S.player);return 1;}
static int Ov002_AiChooseSummonPosition(int p,int id,int active,int count,u16 *list,int mode){
    assert(p==S.player && id==S.card && active && !count && list==S.list && mode==1);
    requests++; return answer;
}
static void Ov002_AskForCardPosition(int cmd,unsigned key,unsigned active){
    assert(cmd==0xf7 && key==S.index && active); requests++; D.dialogResult=answer;
}
static void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){
    assert(n<2); memcpy(queue[n++],(u16[]){a,b,c,d},8);
}
static int Card_IsToken(int id){assert(id==S.card);return 0;}
#define Ov002_RequestTyrantDragonTribute(...) abort()
#define Ov002_AddPlayerEffect(...) abort()
/* STEP */
int main(void){
    (void)unused_bank; (void)pc_fusion_work;
    const int ids[]={0x1472,0x1636,0x172f,0x1809,0x1aca};
    int stable=0,moved=0,rejected=0;
    for(int i=0;i<5;i++)for(int p=0;p<2;p++)for(int j=5;j<10;j++)
    for(int key=2;key<256;key++)for(int variant=0;variant<8;variant++){
        memset(&D,0,sizeof D); memset(&S,0,sizeof S);
        Ov002Player *r=&D.players[p];
        Ov002CardWord *card=&r->slots[j].card;
        card->id=ids[i]; card->index=key/2; card->player=key&1;
        Self t={.f0=ids[i],.f2={.side=p,.idx=j},.f4={.val=key^1}};
        opened=requests=n=0;
        free_slot=(key+j)%5;
        gOv002_PlayerTypes[p]=variant&1; answer=(variant>>1)&1;
        assert(!Ov002_ResolvePlaceTrapAsMonster(&t,0) && !opened && !S.state);
        rejected++;
        t.f4.val=key;
        assert(!Ov002_ResolvePlaceTrapAsMonster(&t,0) && opened==1);
        int choice=i==0 || i==4;
        assert(S.state==3 && S.flags==5 && S.card==ids[i] && S.index==key);
        assert(S.slot==free_slot && S.player==p && S.mode==1+choice);
        assert(!Ov002_RunSpecialSummonPlacement() && S.phase==1 && requests==choice);
        assert(!Ov002_RunSpecialSummonPlacement() && S.phase==2 && n==1);
        int mode=choice?answer:1;
        assert(!memcmp(queue[0],(u16[]){0x60|(p<<15),ids[i],mode,6},8));
        int zone=j;
        if(variant&4){
            zone=12+(key%4);
            Ov002CardWord *pile[]={r->extra,r->deck,r->grave,r->removed};
            *pile[zone-12]=*card; memset(card,0,sizeof *card);
            r->extraCount=zone==12; r->deckCount=zone==13;
            r->graveCount=zone==14; r->removedCount=zone==15;
            moved++;
        }else stable++;
        assert(!Ov002_RunSpecialSummonPlacement() && S.phase==8 && n==2);
        assert(!memcmp(queue[1],(u16[]){45,p|(free_slot<<1)|0x4040|(mode<<15),key,p|(zone<<8)},8));
    }
    printf("stable %d relocated %d stale %d\n",stable,moved,rejected);
}
