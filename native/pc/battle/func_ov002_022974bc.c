#include "ai.h"
#include "game/ov002_duel.h"

struct Other { char pad[0x1cc]; int value; };

extern struct Other gOv002_AiState;
extern int Card_IsMonster(int x);
extern void *Ov002_GetListCard(int i);
extern int Ov002_GetCardListCount(void);
extern int Ov002_GetVisibleListCardId(int idx);
extern int Ov002_CountSlotMatches(int self, int arg2);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersByFace(int side, int val);
extern int Ov002_CountSpellsAndTrapsWithFilters(int a, int b, int c, int d);
extern int Ov002_CountMonstersInGrave(int self);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern void Ov002_RecordSelectedAction(int bit0, int val5, int val8, int flag);
extern void Ov002_RunAreaAction(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_GetSpecialSummonMask(int a, int b);
extern int Ov002_AiCanPickTributes(int arg0, int arg1, int arg2);
extern int Ov002_AiSumMonsterAttack(int arg0, int arg1);
int Ov002_AiTrySpecialSummon(int self, int flag) {
    int player = self;
    unsigned int i;
    int id, ok;
    Ov002CardWord *p;
    int opponent;
    Ov002Player *row;
    i = 0;
    if (i < gOv002_Duel.players[player & 1].handCount) {
        opponent = 1-player;
        row = &gOv002_Duel.players[player & 1];
        p = row->hand;
        do {
            id = p->id;
            if (Card_IsMonster(id)) {
                ok = 1;
                switch (id) {
                case 0x18b4:
                    ok = Ov002_CountListableCards(self, id, 0) >= 4;
                    break;
                case 0x1578:
                    if (gOv002_Duel.players[opponent&1].lifePoints <= 1000 || Ov002_CountSpellsAndTrapsWithFilters(player,0,1,0) > 0 || (Ov002_AiSumMonsterAttack(player,opponent) >= 0xbb8 && Ov002_CountMonsters(player) == 0)) ok = 1; else ok = 0;
                    break;
                case 0x1488: ok = Ov002_CountMonstersInGrave(opponent) == 0; break;
                case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
                    if (flag && Ov002_AiCanPickTributes(player, p->player + (p->index << 1), 1)) ok = 1;
                    else ok = 0;
                    break;
                case 0x1894: ok = Ov002_CountInHand(player,0x17f6) == 0; break;
                case 0x19a5: ok = Ov002_CountSlotMatches(player,id) == 0; break;
                case 0x1a92: ok = Ov002_CountMonsters(player) > 0; break;
                }
                if (ok && Ov002_GetSpecialSummonMask(player, p->player + (p->index << 1))) {
                    gOv002_Duel.selectionPlayer = player;
                    Ov002_RecordSelectedAction(player,11,i,2);
                    gOv002_Duel.actionRunning = 1;
                    gOv002_AiState.value = 0;
                    return 1;
                }
            }
            p++; i++;
        } while(i < row->handCount);
    }
    if (Ov002_ListCards(player,0xfffe,12)) {
        int id2;
        int opponent2;
        int j = 0;
        if (Ov002_GetCardListCount() > 0) {
        opponent2 = 1-player;
        do {
            id2 = Ov002_GetVisibleListCardId(j);
            ok = 1;
            switch(id2) {
            case 0x15b1: ok = Ov002_CountSpellsAndTrapsWithFilters(opponent2,1,0,1)>0; break;
            case 0x15f9: ok = Ov002_CountSpellsAndTrapsWithFilters(opponent2,0,1,1)>0; break;
            case 0x15fa: ok = Ov002_CountMonstersByFace(opponent2,0)>0; break;
            }
            if(ok) {
                Ov002CardWord *a = Ov002_GetListCard(j);
                Ov002CardWord *b = Ov002_GetListCard(j);
                Ov002_RunAreaAction(player,12,id2,a->player + (b->index<<1));
                return 1;
            }
            j++;
        } while (j < Ov002_GetCardListCount());
        }
    }
    return 0;
}
