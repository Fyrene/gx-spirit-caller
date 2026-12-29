#include "../list_support/summon.h"
#include "game/ov002_duel.h"

typedef struct { u32 id:13; u32 player:1; u32 rest:18; } Card;
typedef struct { int pad[3]; unsigned count; Card cards[256]; u16 kinds[256]; } Output;
extern char gOv002_Chain[];

extern Output gOv002_CardList;
extern int Ov002_FindInGrave(int player, int id);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern int Ov002_GetRawCardIdAt(int player, int kind, int extra);
extern u32 Ov002_CountCardsInArea(u32 side, int kind);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);
void Ov002_ListCardsForAvailableAreaActions(int player, int unused, int kind) {
    (void)unused;
    int list[32];
    int count = 0;
    int blocked = 0;
    unsigned i;
    for (i=0; i<*(u32 *)(gOv002_Chain+0x5d4); i++) {
        if ((unsigned char)gOv002_Chain[0x5dc+i]>5) blocked=1;
    }
    for (i=0; i<27; i++) {
        if (kind == gOv002_AreaActions[i].kind) {
            int id=gOv002_AreaActions[i].id;
        if (
            (!blocked || id==0x1aac || id==0x1b2c)) {
            if (gOv002_AreaActions[i].test(player,id)) list[count++]=i;
        }
        }
    }
    if (gOv002_Duel.turnPlayer==player &&
        (gOv002_Duel.phase==2 || gOv002_Duel.phase==4) &&
        !blocked && kind==14) {
        i=gOv002_Duel.players[player&1].slots[11].chain;
        if (i) {
            blocked=(((u32)player<<31)&0x80000000)|0x464e0000;
            do {
                Ov002Node *p = &gOv002_Duel.nodes[i];
                i=p->next;
                if (p->kind==1 && p->pair==0x1a04 && p->unk2==0) {
                    int value=p->value;
                    if (Ov002_FindInGrave(player,value)>=0) {
                        if (Ov002_CheckPackedEffectActivation(blocked | (u16)(int)gOv002_Duel.records[value].id, (u16)value,0))
                            list[count++]=-value;
                    }
                }
            } while(i);
        }
    }
    {
        int k;
        for(k=0;k<count;k++) {
            int index=list[k];
            if(index<0) {
                int slot=Ov002_FindInGrave(player,-index);
                gOv002_CardList.cards[gOv002_CardList.count]=*(Card *)Ov002_GetCardWord(player,kind,slot);
                gOv002_CardList.kinds[gOv002_CardList.count]=kind;
                gOv002_CardList.count += gOv002_CardList.count<255;
            } else {
                int id=gOv002_AreaActions[index].id;
                if(gOv002_AreaActions[index].action != pc_summon_without_index) {
                    int j;
                    for(j=Ov002_CountCardsInArea(player,kind)-1;j>=0;j--) {
                        if(id==Ov002_GetRawCardIdAt(player,kind,j)) {
                            gOv002_CardList.cards[gOv002_CardList.count]=*(Card *)Ov002_GetCardWord(player,kind,j);
                            gOv002_CardList.kinds[gOv002_CardList.count]=kind;
                            gOv002_CardList.count+=gOv002_CardList.count<255;
                        }
                    }
                } else {
                    Card card={0};
                    card.id=id;
                    card.player=player;
                    gOv002_CardList.cards[gOv002_CardList.count]=card;
                    gOv002_CardList.kinds[gOv002_CardList.count]=16;
                    gOv002_CardList.count+=gOv002_CardList.count<255;
                }
            }
        }
    }
}
