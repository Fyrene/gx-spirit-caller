#include "ai.h"
#include "flip.h"
extern const PcAiEntry gOv002_AiCardRules[];
extern int Ov002_GetCardListCount(void);
extern int Ov002_GetVisibleListCardId(int idx);
extern int Ov002_FindInDeckById(int player,int arg1);
extern int Ov002_FindLastInGraveById(int player,int arg1);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CanChangeBattlePosition(int,int);
extern int Ov002_CanFlipSummon(int a,int b);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern void Ov002_RecordSelectedAction(int bit0,int val5,int val8,int flag);
extern void Ov002_RunAreaAction(int arg0,int arg1,int arg2,int arg3);
extern int Ov002_AiCompareBoards(int arg0);

int Ov002_AiTryEffectsAndFlips(int player) {
    Ov002Player *owner = &gOv002_Duel.players[player & 1];
    unsigned i;
    const PcAiEntry *rec = gOv002_AiCardRules;
    for (i = 0; i < 0x114; i++, rec++)
        if (Ov002_AiTryActivateCard(player, rec)) return 1;
    if (Ov002_ListCards(player, 0xfffe, 13)) {
        while (Ov002_GetCardListCount() > 0) {
            int id = Ov002_GetVisibleListCardId(0);
            int idx = Ov002_FindInDeckById(player, id);
            Ov002_RunAreaAction(player, 13, id, idx < 0 ? 0 :
                owner->deck[idx].player +
                (owner->deck[idx].index << 1));
            return 1;
        }
    }
    if (Ov002_ListCards(player, 0xfffe, 14)) {
        while (Ov002_GetCardListCount() > 0) {
            int id = Ov002_GetVisibleListCardId(0);
            int idx = Ov002_FindLastInGraveById(player, id);
            Ov002_RunAreaAction(player, 14, id, idx < 0 ? 0 :
                owner->grave[idx].player +
                (owner->grave[idx].index << 1));
            return 1;
        }
    }
    if (Ov002_CountActiveCards(0x166c)) return 0;
    {
        int id;
        int opponent = 1 - player;
        int j;
        for (j = 0; j <= 4; j++) {
            Ov002CardWord *entry = &owner->slots[j].card;
            id = entry->id;
            if (!Ov002_CanChangeBattlePosition(player, j)) continue;
            if (Ov002_CanFlipSummon(player, j)) {
                int ok = 0;
                switch (id) {
                case 0x11d8: case 0x12a1: case 0x1533: case 0x16fa: case 0x19f1:
                    ok = 1;
                    break;
                case 0xffa: case 0x1086: case 0x119b: case 0x11c3: case 0x1200: case 0x1227:
                case 0x13ab: case 0x13b0: case 0x1413: case 0x14cd: case 0x14ce: case 0x152a:
                case 0x152b: case 0x152e: case 0x16ba: case 0x179a: case 0x17e0: case 0x186e:
                case 0x1877: case 0x18b5: case 0x18ba: case 0x18bb: case 0x18bf: case 0x18c0:
                case 0x18c1: case 0x18c2:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                case 0x1331: case 0x1369:
                    ok = Ov002_AiCompareBoards(player) < 0;
                    break;
                case 0x11f5:
                    ok = owner->handCount < 5;
                    break;
                case 0x11f0: case 0x1489:
                    ok = Ov002_CountSpellsAndTraps(opponent) > 1;
                    break;
                }
                if (ok) {
                    gOv002_Duel.selectionPlayer = player;
                    gOv002_Duel.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, j, 0, 5);
                    return 1;
                }
            } else if (owner->slots[j].value) {
                int ok = 0;
                switch (id) {
                case 0x1005:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                }
                if (ok) {
                    gOv002_Duel.selectionPlayer = player;
                    gOv002_Duel.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, j, 0, 8);
                    return 1;
                }
            } else {
                int ok = 0;
                switch (id) {
                case 0x101e: case 0x1868:
                    ok = CountTargets(player, j, id, entry, opponent) > 0;
                    break;
                }
                if (ok) {
                    gOv002_Duel.selectionPlayer = player;
                    gOv002_Duel.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, j, 0, 9);
                    return 1;
                }
            }
        }
    }
    return 0;
}
