#include "command_queue.h"
#include "commands/screen.h"
#include "game/ov002_battle.h"
#include <stddef.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_FindCard(int val);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void func_ov002_021cfda8(void) {
    int flag = (data_ov002_022ce950.current.number & 0x8000) != 0;
    int f2;
    int f4;
    f4 = data_ov002_022ce950.current.id;
    f2 = data_ov002_022ce950.current.kind;
    int result = Ov002_FindCard(f4);
    int hi = 0;
    switch (data_ov002_022ce950.next) {
    case 0:
        if (f2 == 11 || f2 >= 16) {
            data_ov002_022ce950.active = 0;
            return;
        }
        if (flag == (result & 0xff) && f2 == (((int)(u16)result >> 8) & 0xff)) {
            hi = (u16)((unsigned int)result >> 16);
        } else if (f2 <= 10) {
            if (data_ov002_022cf16c.players[flag & 1].slots[f2].card.id == 0) {
                data_ov002_022ce950.active = 0;
                return;
            }
        }
        if (f2 == 14 && data_ov002_022cf16c.records[f4].id == 0x1571) {
            Ov002CardWord *p = Ov002_GetCardWordByCopy(f4);
            p->unk17 = 0;
        }
        func_ov002_0229ade0(0x21, flag, f2, hi);
        data_ov002_022ce950.next++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x21) == 0)
            data_ov002_022ce950.active = 0;
        break;
    }
}
