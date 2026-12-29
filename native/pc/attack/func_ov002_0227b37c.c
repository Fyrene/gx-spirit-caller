#include "stats.h"
#include "game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern int Card_GetFlipKind(int a);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);

extern int Ov002_AiWeighBattlePosition(int player, int attack, int defense);
extern int Ov002_AiFindPreferredTribute(int player, int arg);
extern int Ov002_GetSlotBaseAttack(int a, int b);
int Ov002_AiChooseSlotPosition(int player, int slot) {
    Ov002CardStats buf;
    int id = Ov002_GetSlotCardId(player, slot);
    int i, found, n, result;
    if (!((gOv002_Duel.players[player & 1].slots[slot].flags >> 6) & 1)) {
        switch (id) {
        case 0x1286:
        case 0x1370:
        case 0x1476:
        case 0x19bd:
        case 0x19d2:
            if (gOv002_Duel.players[player & 1].slots[slot].active == 0)
                return 1;
            break;
        case 0x129a:
        case 0x12a3:
        case 0x1439:
        case 0x14af:
        case 0x1621:
        case 0x1639:
        case 0x1743:
        case 0x18c3:
        case 0x1a07:
        case 0x1a78:
            return 0;
        case 0x1813:
        case 0x1815:
        case 0x195a:
            return 1;
        case 0x13ad:
            if (gOv002_Duel.players[player & 1].slots[slot].active == 0)
                return 0;
            break;
        case 0x13a7:
            if (gOv002_Duel.players[player & 1].lifePoints > 2000)
                return 0;
            break;
        case 0x1451:
            if (gOv002_Duel.players[player & 1].slots[slot].active != 0 &&
                Ov002_CountMonsters(1 - player) == 0 && Ov002_CountMonsters(player) > 1)
                return 1;
            break;
        case 0x147f:
            if (gOv002_Duel.players[player & 1].slots[slot].active == 0) {
                found = 0;
                for (i = 0; i <= 4; i++) {
                    if (gOv002_Duel.players[(1 - player) & 1].slots[i].card.id &&
                        ((gOv002_Duel.players[(1 - player) & 1].slots[i].flags >> 4) & 1))
                        found = 1;
                }
                if (found) {
                    for (i = 0; i <= 4; i++) {
                        if (gOv002_Duel.players[player & 1].slots[i].card.id &&
                            ((gOv002_Duel.players[player & 1].slots[i].flags >> 4) & 1))
                            found = 0;
                    }
                    if (found)
                        return 0;
                }
            }
            break;
        case 0x147a:
            if (Ov002_CountFaceUpCardsOf(player, 0x146f) == 0)
                return 1;
            break;
        case 0x19a8:
            if (Ov002_CountMonsters(1 - player) == 0)
                return 0;
            break;
        case 0x191c:
            if (Ov002_CountFaceUpMonstersOfType(player, 7) != 0)
                return 0;
            break;
        case 0x1855:
            n = Ov002_AiFindPreferredTribute(player, 0);
            if (n >= 0 && Ov002_GetSlotBaseAttack(n & 0xff, ((u16)n >> 8) & 0xff) >= 1000)
                return 0;
            break;
        case 0x160a:
        case 0x1620:
        case 0x190b:
        case 0x1917:
            if (gOv002_Duel.fieldSpell == 0x175e)
                return 0;
            break;
        }
        if (Card_GetFlipKind(id) != 0 &&
            gOv002_Duel.players[player & 1].slots[slot].active == 0)
            return 1;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].active != 0) {
        Ov002_ComputeCardStats(player, slot, &buf);
    } else {
        gOv002_Duel.players[player & 1].slots[slot].active = 1;
        Ov002_ComputeCardStats(player, slot, &buf);
        gOv002_Duel.players[player & 1].slots[slot].active = 0;
    }
    result = Ov002_AiWeighBattlePosition(player, buf.attack, buf.defense);
    if (result == -1)
        return -1;
    return result;
}
