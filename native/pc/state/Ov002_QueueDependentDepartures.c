#include "departure.h"
struct Input {
    u16 index : 16;
    u16 kind : 4;
    u16 rest : 12;
};
extern int Card_IsToon(int unused0);
extern int Card_IsSpirit(int unused0);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p);
extern int Ov002_CanOpposingCardDestroySlot(int a, int b, u16 c, int d, int e);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int func_ov002_021b34f4(int row_sel, int col_idx, int lo_want, int hi_want);
extern int func_ov002_021b3618(int player, int idx);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b43a4(struct Input *p, int arg1, int arg2);
extern int Ov002_HasActiveBackRowCard(int player, int val);
extern int Ov002_QueueSlotDeparture(int a, int b, int c, int d, int e);
#define CARD(a, b) (&data_ov002_022cf16c.players[(a) & 1].slots[b])
#define FLAGS(a, b) (CARD(a, b)->flags)
#define MASK(a, b) (CARD(a, b)->active)
#define ACTIVE(a, b)                                                                                   \
    (MASK(a, b) & ~((FLAGS(a, b) >> 6) & 1) & ~(((FLAGS(a, b) >> 1) | (FLAGS(a, b) >> 2)) & 1))
void Ov002_QueueDependentDepartures(Ov002Slot *self, int a, int b, int mode) {
    int turn, turn2, turn3, turn4;
    int id = Ov002_GetBattleCardIdBeforeAliases(self);
    int allow = (mode & 8) == 0;
    int enabled = (mode & 2) != 0;
    int extra = (mode & 4) != 0;
    int special = (mode & 0x1000000) != 0;
    Ov002Node *p;
    int inherited;
    u16 next;
    switch (id) {
    case 0x12be:
        if (allow && enabled) {
            for (turn = 0; turn < 2; turn++) {
                int side = data_ov002_022cf16c.turnPlayer ^ turn;
                int j;
                Ov002Slot *p = CARD(side, 0);
                for (j = 0; j < 5; p++, j++) {
                    u32 f = p->flags;
                    u16 h = p->active;
                    if (h & ~((f >> 6) & 1) & ~(((f >> 1) | (f >> 2)) & 1)) {
                        if (Card_IsToon(Ov002_GetSlotCardId(side, j)) != 0)
                            Ov002_QueueSlotDeparture(side, j, 14, (side != a ? 1 : 0) + 2, id);
                    }
                }
            }
        }
        break;
    case 0x137d:
    case 0x16a2:
    case 0x1768:
    case 0x17b7:
    case 0x1a36:
    case 0x1a42:
    case 0x1a7e:
    case 0x1a9b:
    case 0x1b65:
        if (CARD(a, b)->card.id != 0 && ACTIVE(a, b)) {
            Ov002Slot *p;
            int i, j;
            for (i = 0; i < 2; i++) {
                for (j = 0, p = CARD(i, 0); j <= 10; p++, j++) {
                    if (func_ov002_021b34f4(i, j, a, b) != 0 && p->card.id != 0 &&
                        Ov002_CanOpposingCardDestroySlot(i, j, id, b, 1) != 0)
                        Ov002_QueueSlotDeparture(i, j, 14, (i != a ? 1 : 0) + 2, id);
                }
            }
        }
        break;
    case 0x17bf:
        if (CARD(a, b)->card.id != 0 && ACTIVE(a, b)) {
            Ov002Slot *p = CARD(a, 0);
            int j;
            for (j = 0; j < 5; j++, p++) {
                int v = Ov002_GetSlotCardId(a, j);
                if ((v == 0x17c7 || (u32)v == 0x17c8) && p->active != 0)
                    Ov002_QueueSlotDeparture(a, j, 15, 2, id);
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
    case 0x19d7:
        if (!enabled)
            break;
        /* fall through */
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        if (CARD(a, b)->card.id != 0 && ACTIVE(a, b)) {
            int pair = func_ov002_021b3618(a, b);
            if (pair != 0xffff) {
                int x = (u8)pair, y = (u8)(pair >> 8);
                if (CARD(x, y)->card.id != 0 && MASK(x, y) != 0) {
                    if (id == 0x1625 || id == 0x1880 || (u32)id == 0x1881)
                        Ov002_QueueSlotDeparture(x, y, 15, x != a ? 1 : 0, id);
                    else if (Ov002_CanOpposingCardDestroySlot(x, y, id, b, 1) != 0)
                        Ov002_QueueSlotDeparture(x, y, 14, (x != a ? 1 : 0) + 2, id);
                }
            }
        }
        break;
    case 0x1468:
    case 0x1497:
    case 0x1498:
    case 0x1499:
    case 0x149a:
        if (b >= 5 && MASK(a, b) != 0 && Ov002_HasActiveBackRowCard(a, 0x1468) != 0) {
            Ov002Slot *p = CARD(a, 5);
            int i;
            for (i = 5; i < 10; p++, i++) {
                if (i != b && p->card.id != 0 && p->active != 0) {
                    switch (p->card.id) {
                    case 0x1468:
                    case 0x1497:
                    case 0x1498:
                    case 0x1499:
                    case 0x149a:
                        Ov002_QueueSlotDeparture(a, i, 14, 0, 0x1468);
                        break;
                    }
                }
            }
        }
        break;
    case 0x17ad:
    case 0x17ae:
    case 0x17af:
        if (b >= 5 && MASK(a, b) != 0 && Ov002_HasActiveBackRowCard(a, 0x17af) != 0) {
            Ov002Slot *p = CARD(a, 5);
            int i;
            for (i = 5; i < 10; p++, i++) {
                if (i != b && p->card.id != 0 && p->active != 0) {
                    if (p->card.id == 0x17ad || (int)p->card.id == 0x17ae || p->card.id == 0x17af)
                        Ov002_QueueSlotDeparture(a, i, 14, 0, 0x17af);
                }
            }
        }
        break;
    case 0x150e:
        if (b >= 5 && ACTIVE(a, b)) {
            Ov002Slot *p;
            int side, j;
            for (turn4 = 0; turn4 < 2; turn4++) {
                side = data_ov002_022cf16c.turnPlayer ^ turn4;
                p = CARD(side, 0);
                for (j = 0; j < 5; p++, j++) {
                    if (p->active != 0 && Card_IsSpirit(p->card.id) != 0)
                        Ov002_QueueSlotDeparture(side, j, 11, side != a ? 1 : 0, 0x150e);
                }
            }
        }
        break;
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
        if (self->active != 0) {
            int side, j, i;
            for (i = 0; i < 2; i++) {
                side = data_ov002_022cf16c.turnPlayer ^ i;
                for (j = 0; j < 5; j++) {
                    if (Ov002_SlotHasEffect(side, j, id) != 0)
                        Ov002_QueueSlotDeparture(side, j, 14, (side != a ? 1 : 0) + 2, id);
                }
            }
        }
        break;
    case 0x1a7c:
        if (b >= 5 && ACTIVE(a, b)) {
            Ov002Slot *p = CARD(a, 0);
            int side, j;
            for (turn3 = 0; turn3 < 2; turn3++) {
                side = data_ov002_022cf16c.turnPlayer ^ turn3;
                for (j = 0; j < 5; j++) {
                    if (Ov002_SlotHasEffectValue(side, j, id, p[b].card.index * 2 + p[b].card.player) !=
                        0)
                        Ov002_QueueSlotDeparture(side, j, 11, side != a ? 1 : 0, id);
                }
            }
        }
        break;
    case 0x1a95: {
        Ov002Slot *p;
        int side, j;
        for (turn2 = 0; turn2 < 2; turn2++) {
            side = data_ov002_022cf16c.turnPlayer ^ turn2;
            p = CARD(side, 0);
            for (j = 0; j <= 10; p++, j++) {
                if ((func_ov002_021b34f4(side, j, a, b) != 0 ||
                     Ov002_SlotHasEffectValue(side, j, id, self->card.index * 2 + self->card.player) !=
                         0) &&
                    p->card.id != 0 && Ov002_CanOpposingCardDestroySlot(side, j, id, b, 0) != 0)
                    Ov002_QueueSlotDeparture(side, j, 14, (side != a ? 1 : 0) + 2, id);
            }
        }
        break;
    }
    }
    next = self->chain;
    if (next == 0)
        return;
    inherited = mode & 0x400000;
    do {
        p = &data_ov002_022cf16c.nodes[next];
        struct Input input = {p->pair, p->kind, 0};
        int result = func_ov002_021b43a4(&input, enabled, special);
        next = p->next;
        if (result != 0) {
            int pair = p->pair;
            int x = (u8)pair, y = (u8)(pair >> 8);
            int recurseMode = result == 1 ? 2 : 0;
            Ov002_QueueSlotDeparture(x, y, 14,
                                     recurseMode + (enabled << 20) + (extra << 21) + inherited, 0);
        }
    } while (next != 0);
}
