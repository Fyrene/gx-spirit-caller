#include "command_queue.h"
extern PcCommandQueue gOv002_CommandQueue;
extern int Ov002_FindCard(int val);
extern void Ov002_MoveGraveCopyToEnd(int player, u16 val);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 val);
extern int Ov002_GetRawCardIdAt(int player, int kind, int extra);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandCardActivation(void) {
    int flag = (gOv002_CommandQueue.current.number & 0x8000) != 0;
    int kind, id, val;
    val = gOv002_CommandQueue.current.flags;
    kind = gOv002_CommandQueue.current.kind;
    id = gOv002_CommandQueue.current.id;
    int result = Ov002_FindCard(val);
    int index = -1;
    if ((result & 0xff) == flag && (((int)(u16)result >> 8) & 0xff) == kind)
        index = (u16)((unsigned int)result >> 16);
    switch (gOv002_CommandQueue.next) {
    case 0:
        if (kind == 14 && index >= 0 && (u32)index != gOv002_Duel.players[flag & 1].graveCount - 1) {
            Ov002_MoveGraveCopyToEnd(flag, (u16)val);
            Ov002_StartScreenCommand(0x16, flag, kind, val);
        }
        if (kind == 15 && index >= 0 && (u32)index != gOv002_Duel.players[flag & 1].removedCount - 1) {
            Ov002_MoveRemovedCopyToEnd(flag, (u16)val);
            Ov002_StartScreenCommand(0x16, flag, kind, val);
        }
        gOv002_CommandQueue.next++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) return;
        Ov002_StartScreenCommand(0x43, flag, id, 0);
        gOv002_CommandQueue.next++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) return;
        if (index < 0 || (kind <= 10 && Ov002_GetRawCardIdAt(flag, kind, index) == 0)) {
            u16 packed = flag & 1;
            packed |= 0x20;
            Ov002_StartScreenCommand(0x20, packed, id, val);
        }
        else
            Ov002_StartScreenCommand(0x20, (u16)((flag & 1) | ((kind & 31) << 1) | ((index & 255) << 6)), id, val);
        gOv002_CommandQueue.next++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x20) != 0) return;
        if (gOv002_Duel.phase == 2)
            gOv002_Duel.players[gOv002_Duel.turnPlayer & 1].slots[11].flags |= 0x100000;
        gOv002_CommandQueue.active = 0;
        break;
    }
}
