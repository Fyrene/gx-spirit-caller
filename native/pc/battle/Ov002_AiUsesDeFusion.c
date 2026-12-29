#include "ai.h"
extern int gOv002_CardListCards[];
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int id);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *p);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetFusionMaterialCount(int key);
extern int Ov002_CheckFusionMaterialArray(int arg0, int arg1, int *arg2);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
int Ov002_AiUsesDeFusion(PcAiCard *card, PcAiCard *other) {
    (void)other;
    int i;
    if (Ov002_CanSpecialSummon(card->side) == 0) return 0;
    if (Ov002_CountMonsters(1-card->side) != 0) return 0;
    for (i=0; i<=4; i++) {
        if (Ov002_EffectFitsSlot(card, card->side, i)) {
            if (Ov002_PassesRevivalMarkCheck(&gOv002_Duel.players[card->side & 1].slots[i].card)) {
                Ov002Player *base = &gOv002_Duel.players[card->side & 1];
                unsigned flags = base->slots[i].flags;
                if (((flags>>22)&1)+((flags>>23)&1)) {
                    unsigned v = *(u32 *)&base->slots[i].card;
                    int id = base->slots[i].card.id;
                    int pos = ((v<<2)>>24)*2+((v<<18)>>31);
                    int n = Ov002_GetFusionMaterialCount(id);
                    int a = Card_GetAttack(id);
                    if (a >= Card_GetDefence(id)) {
                        if (Ov002_CountFreeMonsterZones(card->side)+1 >= n) {
                            if (n == Ov002_ListCards(card->side,card->id,pos)) {
                                if (Ov002_CheckFusionMaterialArray(id,n,gOv002_CardListCards)) return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
