#include "card_stats.h"
#include "game/ov002_duel.h"

#include "card_list_storage.h"

extern struct {
    char pad[16];
    int value;
} gOv002_AiState;
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_IsMonster(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountFieldCardsIncludingBattle(int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountMonstersByPosition(u32, u32);
extern int Ov002_CountInGraveByType(int, int);
extern int Ov002_HasAttackOption(int, int, int);
extern int Ov002_CountUnusedInGraveWithoutPlayerEffect(int, int);
extern int Ov002_CountInHand(int, int);
extern int Ov002_CountInHandAtOrAboveLevel(int, int);
extern int Ov002_AiIsListCardSelected(int);
extern int Ov002_AiFindUnselectedCardById(int);
extern int Ov002_AiFindMissingPriorityOrLimitedCard(int player);
extern int Ov002_AiFindMissingCardWithLimitBelowTwo(int);
extern int Ov002_AiPickElementalHeroPartner(int);
extern int Ov002_AiPickRandomListCardExceptId(u32);
extern int Ov002_AiFindUnselectedCardByOwnerAndId(u32, u32);
extern int Ov002_AiShouldAvoidListCard(int, int);
extern int Ov002_AiIsPriorityCard(int, int);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int, int);
extern int Ov002_AiHasCardInHandOrField(int player, int id);
/* The callers pass a third argument, which this function does not read. */
int Ov002_AiPickListIndex(int player, int card, int unused) {
    (void)unused;
    int count = gOv002_CardList.count;
    Ov002CardWord *q;
    int k;
    int result, i, value, best, index, stat, defense, found;
    int id;
    Ov002CardWord *p;
    _Alignas(16) Ov002CardStats out;
    if (count == 0)
        return -1;
    if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0xfbb)) {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0x1645) && (card == 0x1315 || card == 0x1342)) {
            if ((result = Ov002_AiFindUnselectedCardById(0xfb7)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfb8)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfb9)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfba)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfbb)) >= 0)
                return result;
        }
        switch (card) {
        case 0xfd6:
        case 0x11e4:
        case 0x1359:
        case 0x1796:
            if ((result = Ov002_AiFindUnselectedCardById(0xfb7)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfb8)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfb9)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfba)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfbb)) >= 0)
                return result;
            break;
        case 0x132f:
            if ((result = Ov002_AiFindUnselectedCardById(0xfb8)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfb9)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0xfba)) >= 0)
                return result;
            return Ov002_AiPickRandomListCardExceptId(0xfbb);
        case 0x12ea:
        case 0x133b:
        case 0x1366:
        case 0x137d:
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0xfd6)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x11e4)) >= 0)
                return result;
            break;
        case 0x1315:
        case 0x1342:
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0xfd6)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x11e4)) >= 0)
                return result;
            return Ov002_AiPickRandomListCardExceptId(0xfbb);
        }
    }
    switch (card) {
    case 0xfd6: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x19a3)) >= 0)
            return result;
        break;
    }
    case 0x12ea:
    case 0x1366:
    case 0x137d: {
        if (gOv002_Duel.turnPlayer == player && gOv002_Duel.phase <= 3 &&
            Ov002_CountMonsters(1 - player) == 0) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1388)) >= 0)
                return result;
        }
        break;
    }
    case 0x1365: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x11d8)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0xfd6)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x11e4)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1331)) >= 0)
            return result;
        break;
    }
    case 0x1379:
    case 0x1515: {
        for (k = count - 1; k >= 0; k--) {
            if (Ov002_AiIsListCardSelected(k) == 0 &&
                gOv002_AiState.value ==
                    gOv002_CardListCards[k].index * 2 + gOv002_CardListCards[k].player)
                return k;
        }
    }
    /* fall through */
    case 0x100c:
    case 0x1152:
    case 0x1638: {
        for (k = 0; k < count; k++) {
            if (Ov002_AiIsListCardSelected(k) == 0) {
                if (Ov002_AiIsPriorityCard(gOv002_CardListCards[k].id, 0))
                    return k;
                stat = gOv002_CardListCards[k].id;
                if (Card_GetDeckLimit(stat) < 3)
                    return k;
            }
        }
        break;
    }
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x1490: {
        int i;
        int value;
        int best;
        int index;
        best = -1;
        index = -1;
        for (i = 0; i < count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0) {
                id = gOv002_CardListCards[i].id;
                stat = Card_GetAttack(id);
                if (stat > Card_GetDefence(id))
                    value = Card_GetAttack(id);
                else
                    value = Card_GetDefence(id);
                if (best < 0 || value < best) {
                    best = value;
                    index = i;
                }
            }
        }
        return index;
    }
    case 0x12f9: {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0x16ca) || Ov002_AiHasCardInDeckHandGraveOrField(player, 0x19f5) ||
            Ov002_AiHasCardInDeckHandGraveOrField(player, 0x1712) || Ov002_AiHasCardInDeckHandGraveOrField(player, 0x17be)) {
            for (k = 0; k < count; k++)
                if (Ov002_AiIsListCardSelected(k) == 0 && player == gOv002_CardListCards[k].player &&
                    Card_IsMonster(gOv002_CardListCards[k].id))
                    return k;
        }
        for (k = 0; k < count; k++)
            if (Ov002_AiIsListCardSelected(k) == 0 && 1 - player != gOv002_CardListCards[k].player)
                break;
        count = k;
        if (k == 0)
            return -1;
        break;
    }
    case 0x133b: {
        if (Ov002_CountActiveCards(0x135d) == 0) {
            for (k = 0; k < count; k++)
                if (Ov002_AiIsListCardSelected(k) == 0 && card == gOv002_CardListCards[k].id)
                    return k;
        }
        break;
    }
    case 0x10e4: {
        if ((result = Ov002_AiFindUnselectedCardById(0xfe5)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x1477)) >= 0)
            return result;
        break;
    }
    case 0x132f:
    case 0x13ed: {
        int i;
        do {
            i = Ov002_Random(count);
        } while (Ov002_AiIsListCardSelected(i));
        return i;
    }
    case 0x170c: {
        int found;
        u32 handIndex;
        found = 0;
        handIndex = 0;
        if (handIndex < gOv002_Duel.players[player & 1].handCount)
            do {
                if (Card_GetIcon(gOv002_Duel.players[player & 1].hand[handIndex].id) == 6) {
                    found = 1;
                    break;
                }
            } while (++handIndex < gOv002_Duel.players[player & 1].handCount);
        if (!found)
            for (k = 0; k < count; k++)
                if (Card_GetIcon(gOv002_CardListCards[k].id) == 6)
                    return k;
        break;
    }
    case 0x114a: {
        if (Ov002_AiHasCardInHandOrField(player, 0x1409)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x18fc)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x18fd)) >= 0)
                return result;
        } else if (Ov002_CountMonsters(1 - player)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x18fc)) >= 0)
                return result;
        } else if (Ov002_CountMonstersByPosition(1 - player, 1)) {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x18fd)) >= 0)
                return result;
        }
        break;
    }
    case 0x1590: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1468)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x14f0)) >= 0)
            return result;
        break;
    }
    case 0x1445:
    case 0x159c: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1386)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1387)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1388)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x16cb)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x16e4)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x169c)) >= 0)
            return result;
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0)
            return result;
        break;
    }
    case 0x1562: {
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0x12be)) {
            if (Ov002_AiHasCardInHandOrField(player, 0x12be) == 0) {
                if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x12be)) >= 0)
                    return result;
            }
        } else {
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x1562)) >= 0)
                return result;
        }
        break;
    }
    case 0x1474: {
        if ((result = Ov002_AiFindUnselectedCardById(0xfb7)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0xfb8)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0xfb9)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0xfba)) >= 0)
            return result;
        if (Ov002_AiHasCardInDeckHandGraveOrField(player, 0x1645)) {
            if ((result = Ov002_AiFindUnselectedCardById(0xfbb)) >= 0)
                return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(0x19cb)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x16f9)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x197f)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x19fd)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x1a61)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x19fe)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0xfbe)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x18c5)) >= 0)
            return result;
        break;
    }
    case 0x18cc: {
        if (Ov002_CountActiveCardsOf(player, 0x1357, -1) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(0x18c3)) >= 0)
                return result;
        }
        break;
    }
    case 0x1612: {
        if (Ov002_CountInGraveByType(player, 0x16)) {
            if ((result = Ov002_AiFindUnselectedCardById(0x1152)) >= 0)
                return result;
        }
        break;
    }
    case 0x191f: {
        if (Ov002_AiHasCardInHandOrField(player, 0x179c) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(0x179c)) >= 0)
                return result;
        }
        break;
    }
    case 0x18da: {
        if ((result = Ov002_AiFindUnselectedCardById(0x152e)) >= 0)
            return result;
        break;
    }
    case 0x1333:
    case 0x1335:
    case 0x133c:
    case 0x133e:
    case 0x133f:
    case 0x1342:
    case 0x152f:
    case 0x17e5:
    case 0x17e6:
    case 0x18f4:
    case 0x1939: {
        if (gOv002_Duel.turnPlayer != player) {
            found = 0;
            for (k = 0; k < 5; k++)
                if (Ov002_HasAttackOption(1 - player, k, 1))
                    found++;
            if (found == 0) {
                if (Ov002_CountInHand(player, 0xff8)) {
                    if ((result = Ov002_AiFindUnselectedCardById(0x17dd)) >= 0)
                        return result;
                }
                if ((result = Ov002_AiFindUnselectedCardById(0x17d9)) >= 0)
                    return result;
                if ((result = Ov002_AiFindUnselectedCardById(0x12ac)) >= 0)
                    return result;
                if ((result = Ov002_AiFindUnselectedCardById(0x1439)) >= 0)
                    return result;
                if (Ov002_AiHasCardInHandOrField(player, 0x19bc) && Ov002_AiHasCardInHandOrField(player, 0x1870) == 0) {
                    if ((result = Ov002_AiFindUnselectedCardById(0x1870)) >= 0)
                        return result;
                }
                if ((result = Ov002_AiFindUnselectedCardById(0x19bc)) >= 0)
                    return result;
                if (Ov002_CountInHandAtOrAboveLevel(player, 7)) {
                    if ((result = Ov002_AiFindUnselectedCardById(0x17e8)) >= 0)
                        return result;
                    if ((result = Ov002_AiFindUnselectedCardById(0x1873)) >= 0)
                        return result;
                    if ((result = Ov002_AiFindUnselectedCardById(0x1874)) >= 0)
                        return result;
                }
            }
        }
        break;
    }
    case 0x1362:
    case 0x14ee:
    case 0x1522:
    case 0x1531:
    case 0x166b:
    case 0x1746: {
        k = 0;
        if (k < count) {
            p = gOv002_CardListCards;
            do {
                if (Ov002_AiIsListCardSelected(k) == 0) {
                    id = p->id;
                    if (Card_GetDeckLimit(id) >= 3 && Ov002_AiIsPriorityCard(id, 0) == 0)
                        return k;
                }
                p++;
            } while (++k < count);
        }
        break;
    }
    case 0x1811: {
        if (Ov002_SlotHasEffect(player, 11, 0x1811) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(0x1a7e)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0x1a7f)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x19a5)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x19a4)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x19a3)) >= 0)
                return result;
        }
        if ((result = Ov002_AiFindMissingCardWithLimitBelowTwo(player)) >= 0)
            return result;
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0)
            return result;
        break;
    }
    case 0x14d0:
    case 0x14d2:
    case 0x1845:
    case 0x18f7:
    case 0x1a10:
    case 0x1a80: {
        if ((result = Ov002_AiFindUnselectedCardByOwnerAndId(player, 0x18f6)) >= 0)
            return result;
        if (gOv002_Duel.players[player & 1].handCount +
                Ov002_CountFieldCardsIncludingBattle(player) <=
            1u) {
            if ((result = Ov002_AiFindUnselectedCardById(0x18f9)) >= 0)
                return result;
        }
        if (Ov002_CountUnusedInGraveWithoutPlayerEffect(player, 0x197f)) {
            if ((result = Ov002_AiFindUnselectedCardById(0x194d)) >= 0)
                return result;
            if ((result = Ov002_AiFindUnselectedCardById(0x19fd)) >= 0)
                return result;
        }
        if (Ov002_AiHasCardInHandOrField(player, 0x12e5) == 0) {
            if ((result = Ov002_AiFindUnselectedCardById(0x1a80)) >= 0)
                return result;
        }
        if ((result = Ov002_AiPickElementalHeroPartner(player)) >= 0)
            return result;
        if ((result = Ov002_AiFindUnselectedCardById(0x1a80)) >= 0)
            return result;
        break;
    }
    case 0x1a7e:
    case 0x1a7f: {
        if (Ov002_CountInGraveByType(player, 1)) {
            if ((result = Ov002_AiFindUnselectedCardById(0x1ab1)) >= 0)
                return result;
        }
        if ((result = Ov002_AiFindUnselectedCardById(0x1a4e)) >= 0)
            return result;
        break;
    }
    }
    found = 0;
    i = 0;
    if (i < count) {
        q = gOv002_CardListCards;
        do {
            if (Ov002_AiIsListCardSelected(i) == 0 && Card_IsMonster(q->id)) {
                found = 1;
                break;
            }
            q++;
        } while (++i < count);
    }
    if (!found) {
        if ((result = Ov002_AiFindMissingPriorityOrLimitedCard(player)) >= 0)
            return result;
    } else {
        /* First compare each candidate with the opposing field. */
        defense = 0;
        index = -1;
        best = 0;
        found = 0;
        if (card == 0x1366 || card == 0x137d || card == 0x15e6)
            found = 1;
        if (!found) {
            stat = 0;
            for (i = 0; i < 5; i++) {
                Ov002_AiEstimateCardStats(1 - player, i, &out);
                if (stat < out.attack)
                    stat = out.attack;
                if (defense < out.defense)
                    defense = out.defense;
            }
            i = 0;
            if (i < count) {
                p = gOv002_CardListCards;
                do {
                    if (Ov002_AiIsListCardSelected(i) == 0 && Ov002_AiShouldAvoidListCard(card, i) == 0) {
                        id = p->id;
                        value = Card_GetAttack(id);
                        if (value > Card_GetDefence(id))
                            value = Card_GetAttack(id);
                        else
                            value = Card_GetDefence(id);
                        if (best < value) {
                            if (stat <= Card_GetAttack(id) || defense < Card_GetAttack(id) ||
                                stat <= Card_GetDefence(id)) {
                                best = value;
                                index = i;
                            }
                        }
                    }
                    p++;
                } while (++i < count);
            }
            if (index > -1)
                return index;
        }
        /* In this pass best holds the selected slot and index holds its score. */
        best = -1;
        index = 0;
        for (i = 0; i < count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0 && Ov002_AiShouldAvoidListCard(card, i) == 0) {
                value = Card_GetAttack(gOv002_CardListCards[i].id) * 4;
                switch (gOv002_CardListAreas[i]) {
                case 13:
                    value += 2;
                    break;
                case 14:
                    value++;
                    break;
                }
                if (index < value) {
                    index = value;
                    best = i;
                }
            }
        }
        if (best > -1)
            return best;
    }
    /* Pick uniformly from the remaining eligible slots. */
    k = 0;
    for (i = 0; i < count; i++)
        if (Ov002_AiIsListCardSelected(i) == 0)
            k++;
    if (k == 0)
        return -1;
    value = Ov002_Random(k);
    for (i = 0; i < count; i++)
        if (Ov002_AiIsListCardSelected(i) == 0) {
            if (value-- == 0)
                break;
        }
    return i;
}
