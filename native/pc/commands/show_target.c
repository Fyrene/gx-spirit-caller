#include "screen.h"
#include "game/ov002_duel.h"

typedef struct { unsigned short flags, kind, id, count; unsigned char pad[0x804]; int active; int state; } State;
typedef struct { unsigned short player:1, kind:4, id:9, type:2; } Record;
typedef struct { unsigned char pad[0x494]; volatile int index; } History;
extern State gOv002_CommandQueue;

extern History gOv002_Chain;
extern unsigned short gOv002_ExtraTargets[];
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindInRemoved(unsigned int a, unsigned int b);
extern int Ov002_FindInHand(unsigned int a, unsigned int b);
extern void Ov002_MoveGraveCopyToEnd(int player, unsigned short id);
extern void Ov002_MoveRemovedCopyToEnd(int player, unsigned short id);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandShowTarget(void) {
    int f = (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0;
    int t = gOv002_CommandQueue.kind;
    int v = gOv002_CommandQueue.id;
    int u = gOv002_CommandQueue.count;
    Record rec;
    int a;
    switch (gOv002_CommandQueue.state) {
    case 0:
        if (t == 14) {
            if ((unsigned)Ov002_FindInGrave(f, v) != gOv002_Duel.players[f & 1].graveCount - 1) {
                Ov002_MoveGraveCopyToEnd(f, (unsigned short)v);
                Ov002_StartScreenCommand(0x16, f, t, v);
            }
        }
        if (t == 15) {
            if ((unsigned)Ov002_FindInRemoved(f, v) != gOv002_Duel.players[f & 1].removedCount - 1) {
                Ov002_MoveRemovedCopyToEnd(f, (unsigned short)v);
                Ov002_StartScreenCommand(0x16, f, t, v);
            }
        }
        gOv002_CommandQueue.state++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        if (u >= 6) {
            rec.player = (unsigned short)f;
            rec.kind = (unsigned short)t;
            rec.id = (unsigned short)v;
            rec.type = gOv002_Duel.records[rec.id].count;
            gOv002_ExtraTargets[gOv002_Chain.index] = *(unsigned short *)&rec;
            gOv002_Chain.index = (gOv002_Chain.index + 1) & 0x7f;
        }
        if (t != 11) a = 0;
        else a = Ov002_FindInHand(f, v);
        Ov002_StartScreenCommand(0x17, f, (unsigned short)((unsigned char)t | ((unsigned char)a << 8)), t == 13 ? 1 : 0);
        gOv002_CommandQueue.state++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x17) == 0) gOv002_CommandQueue.active = 0;
        break;
    }
}
