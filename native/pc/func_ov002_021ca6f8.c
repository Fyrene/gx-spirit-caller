#include "game/ov002_duel.h"
extern int data_ov002_022ce950[], data_ov002_022cd744[], data_ov002_022cd73c[];
extern u32 data_ov002_022cdc68;
extern int Ov002_IsScreenCommandBusy(int);
extern int func_ov002_021b1cf0(void);

int func_ov002_021ca6f8(int idx) {
    Ov002Duel *duel = &data_ov002_022cf16c;
    if (data_ov002_022ce950[0x80c / 4] || data_ov002_022ce950[0x808 / 4])
        return 0;
    if (data_ov002_022cd744[idx] == 1)
        return duel->turnPlayer == idx && duel->idle && duel->turnStep == 3;
    if (idx == data_ov002_022cd73c[1])
        return duel->selectionKind || Ov002_IsScreenCommandBusy(0x31) ||
               Ov002_IsScreenCommandBusy(0x32);
    return !(data_ov002_022cdc68 & 1) && func_ov002_021b1cf0();
}
