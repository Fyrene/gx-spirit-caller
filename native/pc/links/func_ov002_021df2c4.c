#include "state/departure.h"
#include "game/ov002_battle.h"
typedef struct S { int pad0[2]; int f8, fc, f10; int pad14[8]; int f34; } S;
extern S gOv002_BattleSides[];
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p);
extern int Card_IsToken(int unused0);
extern int Ov002_GoesToGrave(int arg0);
extern int func_ov002_021badb0(S *p);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void func_ov002_02244fe4(int a,u32 b);
int func_ov002_021df2c4(int idx) {
    int side = idx == 0 ? gOv002_Battle.player : gOv002_Battle.other;
    int pos = idx == 0 ? gOv002_Battle.slot : gOv002_Battle.otherSlot;
    Ov002Slot *obj = &gOv002_SavedBattleSlots[idx];
    int id = Ov002_GetBattleCardIdBeforeAliases(obj);
    int packed = obj->card.index * 2 + obj->card.player;
    if (id != 0) {
        int flags = 0;
        int special = (!Ov002_GoesToGrave(packed)) == 0 && Card_IsToken(id) == 0;
        DepartureEvent event = {0};


        if (id == 0x16f8) {
            if (func_ov002_021badb0(&gOv002_BattleSides[gOv002_Battle.player ^ idx]) != 0) special = 0;
        }
        event.b.id = packed;
        event.b.side = side;
        event.b.index = pos;
        event.b.f14 = obj->value;
        event.b.f17 = obj->active;
        event.b.other = side;
        event.b.f15 = 1;
        event.b.f23 = 0;
        event.b.kind = special ? 14 : 15;
        Ov002_QueueCommand((u16)((side ? 0x8000 : 0) | 0x46),(u16)pos,(u16)event.b.kind,(u16)event.b.id);
        func_ov002_021d9828(event,obj,0,0);
        if (Card_IsToken(id) == 0) func_ov002_02244fe4(0x1b,event.raw);
        if (special) flags |= 0x1000000;
        Ov002_QueueDependentDepartures(obj,side,pos,flags);
        return 1;
    }
    return 0;
}
