#include "list_owner.h"
_Static_assert(offsetof(LegacyEvents, reactions.count) == 0x5d4, "reaction count");
#include "posture.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];
extern void func_ov002_021b1570(int a, int b, void *c, int n);
extern void func_ov002_02244fe4(int a, u32 b);
extern int func_ov002_021e7418(void);
int func_ov002_022768b4(int a) {
    SummonPacket m = {0};
    switch (data_ov002_022cd300.phase) {
    case 3:
        if (data_ov002_022ce288.secondary_count > 1) {
            data_ov002_022cd300.phase = 8;
            return 0;
        }
        if (data_ov002_022cf16c.players[data_ov002_022cd300.player & 1]
                .slots[data_ov002_022cd300.slot]
                .card.id == 0)
            return 1;
        data_ov002_022cd300.part1 = 0;
        data_ov002_022cd300.part2 = 0;
        data_ov002_022cd300.phase++;
        if (data_ov002_022cf16c.linked != 0 &&
            data_ov002_022cd744[data_ov002_022cf16c.turnPlayer] == 2) {
            func_ov002_021b1570(0x16, -1, &data_ov002_022cd300, sizeof data_ov002_022cd300);
            data_ov002_022cd300.flag0 = 0;
            data_ov002_022cd300.flag6 = 0;
            return 0;
        }
        /* fall through */
    case 4:
        data_ov002_022ce288.reactions.count = 0;
        m.player = data_ov002_022cd300.player;
        m.slot = data_ov002_022cd300.slot;
        m.id = (data_ov002_022cf16c.players[m.player & 1].slots[m.slot].card.index * 2) +
               data_ov002_022cf16c.players[m.player & 1].slots[m.slot].card.player;
        m.flag15 = data_ov002_022cf16c.players[m.player & 1].slots[m.slot].active & 1;
        m.flag14 = data_ov002_022cf16c.players[m.player & 1].slots[m.slot].value & 1;
        m.flag16 = (data_ov002_022cd300.flags & 0x10) > 0;
        m.flag17 = (data_ov002_022cd300.flags & 1) > 0;
        m.type = data_ov002_022cd300.distinct;
        func_ov002_02244fe4((u16)a, summon_payload(m));
        data_ov002_022cd300.phase = 7;
        /* fall through */
    case 7:
        if (func_ov002_021e7418() == 0)
            data_ov002_022cd300.phase = 8;
        return 0;
    }
    return 1;
}
