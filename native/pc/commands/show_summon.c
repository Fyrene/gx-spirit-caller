#include "screen.h"
#include "game/ov002_duel.h"

struct State { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810; };
extern struct State gOv002_CommandQueue;

extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandShowSummon(void) {
    int flag;
    int slot, kind;
    flag = (gOv002_CommandQueue.f0 & 0x8000) ? 1 : 0;
    slot = gOv002_CommandQueue.f4;
    kind = gOv002_CommandQueue.f6;
    switch (gOv002_CommandQueue.f810) {
    case 0:
        gOv002_CommandQueue.f810++;
        /* fall through */
    case 1:
        if (Ov002_IsScreenCommandBusy(-1) != 0) return;
        if (kind == 2) {
            Ov002CardWord *x = &gOv002_Duel.players[flag & 1].slots[slot].card;
            u32 a = gOv002_Duel.players[flag & 1].slots[slot].active;
            u32 b = gOv002_Duel.players[flag & 1].slots[slot].value;
            u16 packed = (flag & 1) | ((slot & 31) << 1) | ((a & 1) << 14) | ((b & 1) << 15);
            Ov002_StartScreenCommand(0x34, packed, x->index * 2 + x->player, 0);
        } else {
            Ov002CardWord *x = &gOv002_Duel.players[flag & 1].slots[slot].card;
            Ov002_StartScreenCommand(0x33, flag, slot, x->index * 2 + x->player);
        }
        gOv002_CommandQueue.f810++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(kind == 2 ? 0x34 : 0x33) == 0)
            gOv002_CommandQueue.f80c = 0;
        break;
    }
}
