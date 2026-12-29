#include "screen.h"
typedef unsigned short u16;
typedef struct { u16 flags, slot; short delta; u16 kind; unsigned char pad[0x804]; int active, state; } State;
extern State gOv002_CommandQueue;
extern unsigned char gOv002_Duel_SlotCounter[], gOv002_Duel[];
extern int gOv002_DuelInfo[];
extern int Card_GetMaxCounters(int x);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_AddToDuelRecord(int self, int arg1);
extern void Ov002_AppendSlotEffect(int a0, int a1, int a2, int a3, int a4);
extern int Ov002_CountSlotEffectsByKind(int arg0, int arg1, int a2, int a3);
extern void Ov002_RemoveEffectsById(int idx, int val, int flag);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandChangeCounters(void) {
    int f = (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0;
    int t = gOv002_CommandQueue.slot;
    int v = gOv002_CommandQueue.delta;
    int u = gOv002_CommandQueue.kind;
    int i;
    int id = Ov002_GetSlotCardId(f, t);
    switch (gOv002_CommandQueue.state) {
    case 0:
        if (id) {
            if (u == 0) {
                int max = Card_GetMaxCounters(id);
                int *p = (int *)(gOv002_Duel_SlotCounter + (f & 1) * 0x868 + t * 0x14);
                int old = *p;
                int n = old + v;
                if (n >= max) n = max;
                if (n <= 0) n = 0;
                *p = n;
                if (f == gOv002_DuelInfo[1]) {
                    if (v < 0) Ov002_AddToDuelRecord(0x2f, old - n);
                    else Ov002_AddToDuelRecord(0x2e, n - old);
                }
            } else if (u == 1) {
                int *p = (int *)(gOv002_Duel_SlotCounter + (f & 1) * 0x868 + t * 0x14);
                int n = *p + v;
                if (n <= 0) n = 0;
                *p = n;
            } else if (v > 0) {

                for (i = 0; i < v; i++) Ov002_AppendSlotEffect(f, t, 3, u, 0);
            } else {
                int n = Ov002_CountSlotEffectsByKind(f, t, u, 3);

                n = n < -v ? n : -v;
                for (i = 0; i < n; i++) {
                    Ov002_RemoveEffectsById(*(u16 *)(gOv002_Duel + (f & 1) * 0x868 + t * 0x14 + 0x3a), (u16)u, 0);
                }
            }
            Ov002_StartScreenCommand(0x25, (u16)((unsigned char)f | ((unsigned char)t << 8)), v, u);
        }
        gOv002_CommandQueue.state++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x25)) return;
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
        gOv002_CommandQueue.active = 0;
        break;
    }
}
