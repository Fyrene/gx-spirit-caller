#include "game/ov002_core.h"
#include <stddef.h>

struct Self {
    u16 kind;
    u16 owner:1, slot:5, category:6, mode:2, reverse:1, rest:1;
    u16 pad4;
    u16 count:8, rest6:8;
    u16 arr8[5], f18;
    int f20;
};
struct node;
struct Card {
    u32 id:13, rest:19;
    u16 pad4, position;
    char pad8[8];
    u32 flags;
};
struct Player {
    int life;
    char pad[44];
    struct Card cards[100];
    char tail[104];
};
struct Battle {
    int side[2];
    char pad[20];
    int slot[2];
};
struct State {
    char pad[0xcec];
    int turn;
    char gap[8];
    u32 phase;
};
struct Selection {
    int player;
    char pad[480];
    u32 values[5];
};
extern struct Player gOv002_Duel[];
extern struct Battle gOv002_Battle;
extern struct State data_ov002_022d016c;
extern struct Selection gOv002_AiState;
_Static_assert(sizeof(struct Self) == 24 && sizeof(struct Player) == 0x868, "EUR targeting");
_Static_assert(offsetof(struct Selection, values) == 0x1e4, "EUR 022cd708");
_Static_assert(sizeof(Ov002CardStats) == 44 && offsetof(Ov002CardStats, attack) == 20 &&
               offsetof(Ov002CardStats, defense) == 24, "EUR scoring");

extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_FindFaceUpSpellOrTrap(int arg0, int arg1);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int a, int b);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotDefense(int a, int b);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern int Ov002_GetFittingSlotsInCurrentMode(void *arg0);
extern void Ov002_AiGetMonsterStats(int arg, int a, Ov002CardStats *b);
extern int Ov002_AiGetBestMonsterStat(int a, int player, int skip, int attack, int defense);
extern int Ov002_AiPickEquipTarget(struct Self *self, int player, int skip, int flag);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attack, int defense);
extern int Ov002_AiPickStrongestByPosition(int player, u32 mask, int filter);
/* This wrapper forwards the slot from 0228c584 in r0. */
extern int Ov002_AiPickFittingMonsterExcept(void *a, int b, int c, int d, int e);
extern int Ov002_AiPickSlotByScore(int arg0, u32 mask, int (*callback)(int, int));
extern int Ov002_AiPickPriorityOrStrongSlot(int player, u32 mask, int flag);
extern int Ov002_AiPickWeakNonPrioritySlot(int a, u32 mask);
extern int Ov002_AiChooseRandomFittingTarget(void *name, int arg1);
extern int Ov002_AiScoreFaceDownFlipMonster(int player, int idx);
extern int Ov002_AiScoreFaceUpFlipMonster(int player, int idx);
/* These scoring callbacks receive the player and slot from 0228c864. */
extern int Ov002_AiScoreByBaseAttack(int player, int idx);
extern int Ov002_AiScoreSlotWithoutFlag8(int a0, int idx);
extern int Ov002_AiCountMachineDuplicationChoices(int player, int idx);
extern int Ov002_AiScoreByStandbyCost(int arg0, int arg1);
extern int Ov002_AiScoreDefenseMinusAttack(int a, int b);
extern int Ov002_AiScoreAttackAgainst2000(int arg0, int arg1);

int Ov002_AiChooseEffectTarget(struct Self *self, struct Self *prev, int card)
{
    int slot, side, otherOffset, j;
    u32 mask = Ov002_GetFittingSlotsInCurrentMode(self);
    if (!mask) return 1;
    gOv002_AiState.player = self->owner ^ self->reverse;
    switch (card) {
    case 0x1103:
    case 0x1243:
    case 0x1330:
    case 0x14b2:
    case 0x14be:
    case 0x14eb:
    case 0x171a:
        if (gOv002_Battle.side[0] == 1 - self->owner) {
            if (mask & (1u << (gOv002_Battle.slot[0] + (gOv002_Battle.side[0]) * 16))) {
                Ov002_AddTarget(self, gOv002_Battle.side[0], gOv002_Battle.slot[0]); return 1;
            }
        } else {
            if (mask & (1u << (gOv002_Battle.slot[1] + (gOv002_Battle.side[1]) * 16))) {
                Ov002_AddTarget(self, gOv002_Battle.side[1], gOv002_Battle.slot[1]); return 1;
            }
        }
        break;
    case 0x1362:
    case 0x1420:
        if (mask & (1u << (gOv002_Battle.slot[1] + (gOv002_Battle.side[1]) * 16))) {
            Ov002_AddTarget(self, self->owner, gOv002_Battle.slot[1]); return 1;
        }
        break;
    case 0x10d3:
    case 0x13e3:
    case 0x13e9:
    case 0x1842:
        side = self->owner;
        switch (self->kind) {
        case 0x1237:
            if (gOv002_Duel[side & 1].life > gOv002_Duel[(1 - side) & 1].life)
                side = 1 - side;
            break;
        case 0x130d:
        case 0x130e:
        case 0x13e3:
        case 0x13e9:
        case 0x13ea:
        case 0x13f3:
        case 0x149d:
        case 0x1842:
        case 0x18d1:
            side = 1 - side;
            break;
        case 0x1980:
            if (gOv002_Battle.side[1] == side && (mask & (1u << (gOv002_Battle.slot[1] + (gOv002_Battle.side[1]) * 16)))) {
                Ov002_AddTarget(self, side, gOv002_Battle.slot[1]); return 1;
            }
            break;
        case 0x1959:
            slot = Ov002_AiPickSlotByScore(side, mask, Ov002_CountOtherFaceUpMonstersWithSameId);
            if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
            break;
        }
        slot = Ov002_AiPickEquipTarget(self, side, -1, 1);
        if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
        side = 1 - side;
        slot = Ov002_AiPickEquipTarget(self, side, -1, 1);
        if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
        break;
    case 0x132d:
        if ((data_ov002_022d016c.turn != self->owner && data_ov002_022d016c.phase == 5) ||
            (data_ov002_022d016c.turn == self->owner && data_ov002_022d016c.phase <= 1)) {
            slot = Ov002_FindFaceUpSpellOrTrap(self->owner, 0x1539);
            if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        }
        /* fall through */
    case 0xffa:
    case 0x1005:
    case 0x101e:
    case 0x1086:
    case 0x117b:
    case 0x119a:
    case 0x119b:
    case 0x1253:
    case 0x128d:
    case 0x128e:
    case 0x1298:
    case 0x12e6:
    case 0x12eb:
    case 0x12f8:
    case 0x134b:
    case 0x134c:
    case 0x134d:
    case 0x137c:
    case 0x1388:
    case 0x142e:
    case 0x147e:
    case 0x14c3:
    case 0x14cb:
    case 0x14e1:
    case 0x152a:
    case 0x152b:
    case 0x156c:
    case 0x15a8:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1617:
    case 0x161e:
    case 0x164b:
    case 0x166f:
    case 0x1718:
    case 0x174c:
    case 0x174d:
    case 0x179a:
    case 0x17da:
    case 0x18bb:
    case 0x18f8:
    case 0x1962:
    case 0x1970:
    case 0x19f3:
    case 0x19f4:
    case 0x1a09:
    case 0x1a1e:
    case 0x1a9a:
        slot = Ov002_AiPickPriorityOrStrongSlot(1 - self->owner, mask, 1);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        slot = Ov002_AiPickWeakNonPrioritySlot(self->owner, mask);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x11c3:
    case 0x1227:
    case 0x1281:
    case 0x1284:
    case 0x12fc:
    case 0x1322:
    case 0x13b0:
    case 0x1466:
    case 0x15e9:
    case 0x1656:
    case 0x1685:
    case 0x16ab:
    case 0x16ba:
    case 0x16cb:
    case 0x1727:
    case 0x1844:
    case 0x186e:
    case 0x18ba:
    case 0x18c6:
    case 0x19db:
    case 0x1a6d:
        slot = Ov002_AiPickPriorityOrStrongSlot(1 - self->owner, mask, 0);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        slot = Ov002_AiPickWeakNonPrioritySlot(self->owner, mask);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1537:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreFaceDownFlipMonster);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x175d:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreDefenseMinusAttack);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1690:
        if (data_ov002_022d016c.turn != self->owner && (mask & (1u << (self->slot + (self->owner) * 16)))) {
            Ov002_AddTarget(self, self->owner, self->slot); return 1;
        }
        slot = Ov002_AiPickFittingMonsterExcept(self, self->owner, 1, 1, -1);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1280:
    case 0x128a:
    case 0x1391:
    case 0x13eb:
    case 0x1485:
    case 0x1487:
    case 0x15f5:
    case 0x179f:
    case 0x17b8:
        side = 1 - self->owner;
        slot = Ov002_AiPickFittingMonsterExcept(self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(self, side, -1, -1, -1);
        }
        if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
        break;
    case 0x14b9:
    case 0x1612:
    case 0x1624:
    case 0x17fc:
    case 0x1893:
    case 0x1a0f:
    case 0x1a7c:
        side = self->owner;
        slot = Ov002_AiPickFittingMonsterExcept(self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(self, side, -1, -1, -1);
        }
        if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
        break;
    case 0x1853:
    case 0x1945:
        slot = Ov002_AiPickFittingMonsterExcept(self, self->owner, 1, 0, -1);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1669:
        slot = Ov002_AiPickStrongestByPosition(self->owner, mask, -1);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1889:
    {
        int i;
        u32 filtered = 0;
        for (i = 0; i <= 10; i++) {
            if (mask & (1u << (i + (self->owner) * 16))) {
                if (((gOv002_Duel[self->owner & 1].cards[i].flags >> 22) & 1) +
                    ((gOv002_Duel[self->owner & 1].cards[i].flags >> 23) & 1) &&
                    !Card_IsSpecialSummonOnly(gOv002_Duel[self->owner & 1].cards[i].id))
                    filtered |= 1u << (i + self->owner * 16);
            }
        }
        slot = Ov002_AiPickMaskedMonsterByStats(self->owner, filtered, 1, 0);
        if (slot < 0)
            slot = Ov002_AiPickMaskedMonsterByStats(self->owner, mask, 1, 0);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    }
    case 0x12bb:
    case 0x1a0d:
    case 0x1b1e:
        slot = Ov002_AiPickSlotByScore(1 - self->owner, mask, Ov002_AiScoreByBaseAttack);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x190e:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreAttackAgainst2000);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        slot = Ov002_AiPickSlotByScore(1 - self->owner, mask, Ov002_AiScoreAttackAgainst2000);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x12f1:
    case 0x12f2:
    case 0x1329:
    case 0x132a:
    case 0x1492:
    case 0x16e3:
    case 0x192d:
    case 0x1a69:
        slot = gOv002_Battle.side[0] == self->owner ? gOv002_Battle.slot[0] : gOv002_Battle.slot[1];
        if (mask & (1u << (slot + (self->owner) * 16))) {
            Ov002_AddTarget(self, self->owner, slot); return 1;
        }
        return Ov002_AiChooseRandomFittingTarget(self, self->owner);
    case 0x10e6:
    case 0x130a:
    case 0x1581:
    case 0x1909:
    case 0x1913:
    {
        Ov002CardStats info;
        int i, offset;
        int best = 0;
        for (i = 0, offset = 0; i < 5; i++, offset += 0x14) {
            if (((struct Card *)(offset + (char *)&gOv002_Duel[self->owner & 1] + 0x30))->id &&
                !*(u16 *)(offset + (char *)&gOv002_Duel[self->owner & 1] + 0x36) &&
                best <= Ov002_GetSlotAttack(self->owner, i))
                best = Ov002_GetSlotAttack(self->owner, i);
        }
        if (!best)
            best = Ov002_AiGetBestMonsterStat(self->owner, self->owner, -1, 1, 0);
        for (j = 0, otherOffset = 0; j < 5; j++, otherOffset += 0x14) {
            if (mask & (1u << (j + (1 - self->owner) * 16))) {
                Ov002_AiGetMonsterStats(1 - self->owner, j, &info);
                if (!*(u16 *)((char *)&gOv002_Duel[(1 - self->owner) & 1] + otherOffset + 0x36)) {
                    if (info.attack >= best && info.defense < best) {
                        Ov002_AddTarget(self, 1 - self->owner, j); return 1;
                    }
                } else if (info.defense >= best && info.attack < best) {
                    Ov002_AddTarget(self, 1 - self->owner, j); return 1;
                }
            }
        }
        break;
    }
    case 0x13fe:
        if (data_ov002_022d016c.turn == self->owner)
            return Ov002_AiChooseRandomFittingTarget(self, self->owner);
        break;
    case 0x1326:
    case 0x148d:
        return Ov002_AiChooseRandomFittingTarget(self, self->owner);
    case 0x138d:
    case 0x1475:
        side = 1 - self->owner;
        slot = Ov002_AiPickFittingMonsterExcept(self, side, 1, 0, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(self, side, 1, 0, -1);
        }
        if (slot >= 0) { Ov002_AddTarget(self, side, slot); return 1; }
        break;
    case 0x146b:
        slot = Ov002_AiPickFittingMonsterExcept(self, 1 - self->owner, -1, 1, -1);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x15b8:
        if (prev && prev->owner != self->owner) {
            int i;
            for (i = 0; i < prev->count; i++) {
                int pair = Ov002_GetTargetSlot((struct node *)prev, i);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (side == self->owner && slot <= 4 && (mask & (1u << (slot + (side) * 16)))) {
                    Ov002_AddTarget(self, side, slot); return 1;
                }
            }
        }
        break;
    case 0x157a:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiCountMachineDuplicationChoices);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x188a:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreFaceUpFlipMonster);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    case 0x1978:
    {
        for (j = 0; j < 5; j++) {
            if ((mask & (1u << (j + (self->owner) * 16))) &&
                Ov002_CountListableCards(self->owner, self->kind, gOv002_Duel[self->owner & 1].cards[j].id)) {
                Ov002_AddTarget(self, self->owner, j); return 1;
            }
        }
        break;
    }
    case 0x16ce:
    {
        int i;
        for (i = 0; i < 5; i++) {
            if ((mask & (1u << (i + (self->owner) * 16))) && gOv002_AiState.values[i] > 1 &&
                Ov002_GetSlotDefense(self->owner, i)) {
                Ov002_AddTarget(self, self->owner, i); return 1;
            }
        }
        break;
    }
    case 0x184b:
        if (prev && prev->count == 1 &&
            (u8)((u16)(int)Ov002_GetTargetSlot((struct node *)prev, 0) >> 8) <= 10u) {
            int pair = Ov002_GetTargetSlot((struct node *)prev, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * 16))) {
                Ov002_AddTarget(self, side, slot); return 1;
            }
        }
        return Ov002_AiChooseRandomFittingTarget(self, self->owner);
    case 0x14d3:
    case 0x1538:
        if (prev && prev->count == 1 &&
            (u8)((u16)(int)Ov002_GetTargetSlot((struct node *)prev, 0) >> 8) <= 10u) {
            int pair = Ov002_GetTargetSlot((struct node *)prev, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * 16))) {
                Ov002_AddTarget(self, side, slot); return 1;
            }
        }
        if ((self->category == 18 || self->category == 19) && gOv002_Battle.side[0] == 1 - self->owner) {
            if (mask & (1u << (gOv002_Battle.slot[0] + (gOv002_Battle.side[0]) * 16))) {
                Ov002_AddTarget(self, gOv002_Battle.side[0], gOv002_Battle.slot[0]); return 1;
            }
        }
        /* fall through */
    case 0x1694:
    case 0x172a:
    case 0x178e:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreFaceUpFlipMonster);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        slot = Ov002_AiPickMaskedMonsterByStats(1 - self->owner, mask, 1, 0);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x158e:
    case 0x18f0:
        slot = Ov002_AiPickSlotByScore(1 - self->owner, mask, Ov002_AiScoreSlotWithoutFlag8);
        if (slot >= 0) { Ov002_AddTarget(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x16a2:
        slot = Ov002_AiPickSlotByScore(self->owner, mask, Ov002_AiScoreByStandbyCost);
        if (slot >= 0) { Ov002_AddTarget(self, self->owner, slot); return 1; }
        break;
    }
    return Ov002_AiChooseRandomFittingTarget(self, 1 - (self->owner ^ self->reverse));
}
