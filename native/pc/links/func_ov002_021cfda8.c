#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue gOv002_CommandQueue;
void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_FindCard(int val);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandSendScreen21(void) {
    int flag = (gOv002_CommandQueue.current.number & 0x8000) != 0;
    int f2;
    int f4;
    f4 = gOv002_CommandQueue.current.id;
    f2 = gOv002_CommandQueue.current.kind;
    int result = Ov002_FindCard(f4);
    int hi = 0;
    switch (gOv002_CommandQueue.next) {
    case 0:
        if (f2 == 11 || f2 >= 16) {
            gOv002_CommandQueue.active = 0;
            return;
        }
        if (flag == (result & 0xff) && f2 == (((int)(u16)result >> 8) & 0xff)) {
            hi = (u16)((unsigned int)result >> 16);
        } else if (f2 <= 10) {
            if (gOv002_Duel.players[flag & 1].slots[f2].card.id == 0) {
                gOv002_CommandQueue.active = 0;
                return;
            }
        }
        if (f2 == 14 && gOv002_Duel.records[f4].id == 0x1571) {
            Ov002CardWord *p = Ov002_GetCardWordByCopy(f4);
            p->battleDestructionMark = 0;
        }
        Ov002_StartScreenCommand(0x21, flag, f2, hi);
        gOv002_CommandQueue.next++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x21) == 0)
            gOv002_CommandQueue.active = 0;
        break;
    }
}
