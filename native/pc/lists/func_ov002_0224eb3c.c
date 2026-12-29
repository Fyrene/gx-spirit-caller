#include "game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_CardHasAttribute(int a,int b);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0,int arg1);
extern int Ov002_SlotMatchesFusionRequirement(int arg0,int arg1,int arg2);
extern int Ov002_GetFusionMaterialCount(int key);
extern int Ov002_GetFusionMaterialRequirement(int key,int idx);
extern void Ov002_AddToCardList(int player,int kind,int idx);
void Ov002_ListCardsForSameAttributeTributeFusion(int player, int card, int unused2) {
    (void)unused2;
    int slots[10];
    int req[3];
    int n=0;
    int a,b;
    int hits;
    Ov002CardWord *p;
    Ov002Player *s;
    unsigned int i;
    int id,j,k,c;
    for(a=0;a<2;a++) {
        for(b=0;b<=4;b++) {
            if(Ov002_CanTribute(player,a,b)!=0) {
                if(a==player || gOv002_Duel.players[a&1].slots[b].active!=0) {
                    slots[n++]=(unsigned short)((unsigned char)a | ((unsigned char)b<<8));
                }
            }
        }
    }
    i=0;
    if (!(i<gOv002_Duel.players[player&1].extraCount)) return;
    s=&gOv002_Duel.players[player&1];
    p=s->extra;
    do {
        id=p->id;
        if(Card_CanSpecialSummonByEffect(id)!=0 && Card_AllowsFusionSummon(id)!=0 && Ov002_CardHasAttribute(id,Card_GetAttribute(card))!=0 && Ov002_IsSummonTypeAndAttributeAllowed(player,id)!=0) {
            c=Ov002_GetFusionMaterialCount(id);
            hits=0;
            for(k=0;k<c;k++) req[k]=Ov002_GetFusionMaterialRequirement(id,k);
            for(j=0;j<n;j++) {
                for(k=0;k<c;k++) {
                    if(req[k]!=0 && Ov002_SlotMatchesFusionRequirement(req[k],(unsigned char)slots[j],(unsigned char)((unsigned short)slots[j]>>8))!=0) {
                        req[k]=0;
                        hits++;
                        break;
                    }
                }
            }
            if(hits+1>=c) Ov002_AddToCardList(player,12,i);
        }
        i++;p++;
    } while(i<s->extraCount);
}
