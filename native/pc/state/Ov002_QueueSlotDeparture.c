#include "departure.h"
extern int data_ov002_022ce93c[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern int func_ov002_021b30ac(int, int, int);
extern u16 func_ov002_021b39c4(int a, int b, int c);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_IsCardActiveAt(int, int, int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_02244fe4(int a, u32 b);
int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause) {
    int id, pos, mask;
    int sidebit = side & 1;
    Ov002Slot *entry = &data_ov002_022cf16c.players[sidebit].slots[slot];
    id = entry->card.id;
    int flip, check, special, extra;
    if (!(flags & 0x10000)) {
        if (Card_GetType(cause) == 0x16) {
            if (Ov002_IsUnaffectedBySpell(side, slot, (flags & 1) > 0))
                return 0;
        } else if (Card_GetType(cause) == 0x17) {
            if (Ov002_IsUnaffectedByTrap(side, slot, (flags & 1) > 0))
                return 0;
        }
    }
    if (slot <= 4 && (flags & 2)) {
        if (func_ov002_021b30ac(side, slot, 0x1825)) {
            int v = func_ov002_021b39c4(side, slot, 1);
            Ov002_QueueSlotDeparture((u8)v, (u8)((u16)v >> 8), 14, 2, 0);
            return 0;
        }
    }
    if (slot >= 5 && (flags & 2) && cause) {
        if (Ov002_SlotHasEffect(side, slot, 0x1513))
            return 0;
    }
    if (kind != 14 && kind != 15) {
        if ((entry->flags >> 3) & 1) {
            if (cause != 0x14fb && cause != 0x19e1)
                return 0;
        }
    }
    if (id != 0) {
        mask = 1 << (slot + (side << 4));
        if (!(data_ov002_022cf16c.leavingSlots & mask)) {
            flip = (flags & 1) != 0;
            pos = entry->card.player + entry->card.index * 2;
            check = !(flags & 8);
            extra = kind == 14 && !Card_IsToken(id);
            special = (flags & 2) != 0;
            DepartureEvent event = {0};
            if (kind == 14) {
                if (data_ov002_022cf16c.removeInstead & 1)
                    kind = 15;
                if ((data_ov002_022cf16c.removeInstead & 2) && Card_IsMonster(id))
                    kind = 15;
                if ((data_ov002_022cf16c.removeInstead & 4) && !(pos & 1))
                    kind = 15;
                if ((data_ov002_022cf16c.removeInstead & 8) && (pos & 1) == 1)
                    kind = 15;
                if (kind == 15)
                    extra = 0;
            }
            if (check && kind > 10 && Ov002_IsCardActiveAt(side, slot, 0x16f8)) {
                kind = 15;
                extra = 0;
            }
            if (Card_GetIcon(cause) == 6 && Ov002_CountActiveCards(0x19da)) {
                kind = 13;
                extra = 0;
            }
            if (check && kind == 11 && Card_IsMonster(id) && Ov002_CountActiveCards(0x1afc))
                kind = 15;
            event.b.id = pos;
            event.b.side = side;
            event.b.index = slot;
            event.b.f14 = entry->value;
            event.b.f17 = entry->active;
            event.b.other = side ^ flip;
            event.b.f15 = special;
            event.b.f23 = check == 0;
            event.b.kind = kind;
            data_ov002_022cf16c.leavingSlots |= mask;
            if (flags & 0x30)
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, slot, data_ov002_022ce93c[slot],
                                   event.b.id);
            if (flags & 0x1000) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x46, slot, kind, event.b.id);
            } else if (special) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x31, slot,
                                   (u8)kind |
                                       ((u8)((u8)(flip & 15) | ((u8)(event.b.f23 & 15) << 4)) << 8),
                                   event.b.id);
            } else if (kind <= 10) {
                int swap = (flags & 0x40000) > 0;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x3d, (u8)side | ((u8)slot << 8),
                                   (u8)(side ^ swap) | ((u8)kind << 8), 0);
            } else if (Card_IsToken(id)) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x31, slot, 0x10, event.b.id);
            } else if (kind == 15) {
                if (flags & 0x20)
                    flags = (flags & ~0x20) | 0x10;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x33, slot & 255, flags, event.b.id);
            } else {
                int owner = ((flags & 0x40000) > 0) ^ entry->card.player;
                int value = 0;
                switch (kind) {
                case 11:
                    value = data_ov002_022cf16c.players[owner & 1].handCount;
                    break;
                case 12:
                    value = 1;
                    break;
                case 13:
                    if (flags & 0x800000)
                        value = 1;
                    break;
                case 14:
                    value = 1;
                    break;
                }
                Ov002_QueueCommand(0x40, sidebit | ((slot & 31) << 1),
                                   (owner & 1) | ((kind & 31) << 1) | ((value & 1023) << 6), flags);
            }
            if (kind > 10) {
                func_ov002_021d9828(event, entry, cause, flags | (cause ? 0x80000 : 0));
                if (!Card_IsToken(id))
                    func_ov002_02244fe4(0x1b, event.raw);
            }
            Ov002_QueueDependentDepartures(entry, side, slot, flags | (extra ? 0x1400000 : 0));
            return 1;
        }
    }
    return 0;
}
