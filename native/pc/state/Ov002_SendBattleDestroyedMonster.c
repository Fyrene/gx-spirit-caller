#include "departure.h"
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_02244fe4(int a, u32 b);
void Ov002_SendBattleDestroyedMonster(Ov002Slot *obj, u32 event) {
    DepartureEvent e = {.raw = event};
    int side = e.b.side;
    int index = e.b.index;
    int different = e.b.other != side;
    int type = e.b.kind;
    int special = type == 14;
    int flags;
    if (obj->card.id == 0)
        return;
    if (index >= 5)
        return;
    Ov002_QueueCommand((u16)((side ? 0x8000 : 0) | 0x32), (u16)index, (u16)type,
                       (u16)(different ? 1 : 0));
    func_ov002_021d9828(e, obj, 0, 0);
    func_ov002_02244fe4(0x16, event);
    flags = 6;
    if (different)
        flags |= 1;
    if (special)
        flags |= 0x1000000;
    Ov002_QueueDependentDepartures(obj, side, index, flags);
}
