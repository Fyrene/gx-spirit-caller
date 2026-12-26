#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_GetFlipKind(int x);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsExceptSides(int a0, int a1, int a2);
extern int Ov002_GetSpellImmunityMask(int self, int idx);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
int Ov002_GetSlotController(int self, int idx, int mode) {
    const Ov002Slot *current = &data_ov002_022cf16c.players[self & 1].slots[idx];
    int result = current->card.player;
    int original = result;
    int mask = Ov002_GetSpellImmunityMask(self, idx);
    int link;
    const Ov002Node *e;
    int id;

    if (Ov002_CountActiveCardsExceptSides(0x1632, self, mask)) return result;
    result ^= current->flags & 1;
    link = current->chain;
    while (link) {
        e = &data_ov002_022cf16c.nodes[link];
        id = e->pair;
        link = e->next;
        switch (e->kind) {
        case 1:
            if (mode) break;
            /* fall through */
        case 5:
            if (Card_GetFlipKind(id) == 1) {
                if (Ov002_CountActiveCards(0x148e)) break;
                if (Ov002_CountActiveCards(0x14da)) break;
            }
            switch (id) {
            case 0x11cf: case 0x1227: case 0x12c3: case 0x12d1:
            case 0x12e2: case 0x12fc: case 0x1322: case 0x13ab:
            case 0x13b0: case 0x13ea: case 0x142a: case 0x1430:
            case 0x143a: case 0x1466: case 0x14b8: case 0x14cd: case 0x14ce:
            case 0x1581: case 0x169a: case 0x17e0: case 0x1877:
            case 0x18b5: case 0x18bf: case 0x18c0: case 0x18c1:
            case 0x18c2: case 0x18c6: case 0x195d: case 0x19c0:
            case 0x1b41: case 0x1b42: case 0x1b43:
                result = e->value & 1; break;
            case 0x1857: result = original; break;
            case 0x1925: result = 1 - (e->value & 1); break;
            }
            break;
        case 10: {
            int player; short index;
            if (mode) break;
            index = (unsigned char)((unsigned short)id >> 8);
            player = id & 255;
            const Ov002Slot *source = &data_ov002_022cf16c.players[player & 1].slots[index];
            if (source->card.id && source->active && !(source->flags & 0x40)) {
                if ((mask & ((self != player) + 1)) > 0) {
                    if (Card_GetType(source->card.id) != 0x17) break;
                }
                switch (source->card.id) {
                case 0x1322: case 0x1466: case 0x169a: case 0x1877:
                    original = player; result = player; break;
                case 0x13ea:
                    original = (int)source->counter; result = original; break;
                }
            }
            break;
        }
        case 6: case 7: {
            int player; int index;
            if (mode) break;
            player = id & 255;
            index = (unsigned char)((unsigned short)id >> 8);
            const Ov002Slot *source = &data_ov002_022cf16c.players[player & 1].slots[index];
            if (source->card.id && source->active && !(source->flags & 0x40)) {
                switch (Ov002_GetSlotCardId(player, index)) {
                case 0x18bf: case 0x18c0: case 0x18c1: case 0x18c2:
                    if (Ov002_SlotHasAttribute(self, idx, Card_GetAttribute(Ov002_GetSlotCardId(player, index)))) {
                        original = e->value & 1; result = original;
                    }
                    break;
                case 0x1a9c:
                    if (!Ov002_IsUnaffectedByTrap(self, idx, self != player)) { original = player; result = player; }
                    break;
                }
            }
            break;
        }
        }
    }
    return result;
}
