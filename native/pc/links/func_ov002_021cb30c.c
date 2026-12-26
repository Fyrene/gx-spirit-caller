#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
void *Ov002_GetCardWordByCopy(int copy);
extern Ov002Slot gOv002_SavedBattleSlots[2];
_Static_assert(offsetof(Ov002Battle, sides[0].unk34) == 0x60, "EUR 022cd454");
typedef struct {
    u16 player : 1;
    u16 kind : 5;
    u16 index : 8;
    u16 b14 : 1;
    u16 b15 : 1;
} Loc;
static u16 pack(Loc loc) {
    u16 word;
    _Static_assert(sizeof loc == sizeof word, "EUR card location");
    memcpy(&word, &loc, sizeof word);
    return word;
}
extern void func_ov002_021b1e80(int a0, int a1);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern void func_ov002_0229cd5c(void *dst, int size);
void func_ov002_021cb30c(void) {
    int player = (data_ov002_022ce950.current.number & 0x8000) ? 1 : 0;
    int index = data_ov002_022ce950.current.kind;
    int dest = data_ov002_022ce950.current.id;
    Loc from, to;
    switch (data_ov002_022ce950.next) {
    case 0:
        from.player = (u16)player;
        from.kind = 0;
        from.index = (u16)index;
        from.b15 = data_ov002_022cf16c.players[player & 1].slots[index].value;
        from.b14 = data_ov002_022cf16c.players[player & 1].slots[index].active;
        to.player = (u16)player;
        to.kind = (u16)index;
        to.index = 0xff;
        to.b15 = from.b15;
        to.b14 = from.b14;
        func_ov002_0229ade0(0x18,
                            (u16)(data_ov002_022cf16c.players[player & 1].slots[index].card.index * 2 +
                                  data_ov002_022cf16c.players[player & 1].slots[index].card.player) |
                                0x60000,
                            pack(from), pack(to));
        data_ov002_022ce950.next++;
        break;
    case 1:
        func_ov002_021b1e80(player, index);
        func_ov002_0229cd70(&gOv002_SavedBattleSlots[dest],
                            &data_ov002_022cf16c.players[player & 1].slots[index], sizeof(Ov002Slot));
        gOv002_SavedBattleSlots[dest].card.used =
            gOv002_Battle.sides[gOv002_Battle.player ^ dest].unk34 > 0 ? 1 : 0;
        func_ov002_0229cd5c(&data_ov002_022cf16c.players[player & 1].slots[index], sizeof(Ov002Slot));
        data_ov002_022cf16c.leavingSlots &= ~(1 << (index + (player << 4)));
        data_ov002_022ce950.active = 0;
        break;
    }
}
