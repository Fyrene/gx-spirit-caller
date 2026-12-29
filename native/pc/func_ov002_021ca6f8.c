#include "game/ov002_duel.h"
extern int gOv002_CommandQueue[], gOv002_PlayerTypes[], gOv002_DuelInfo[];
extern u32 gOv002_LinkState;
extern int Ov002_IsScreenCommandBusy(int);
extern int Ov002_IsAdjustedLinkBalancePositive(void);

int Ov002_IsWaitingForPlayer(int idx) {
    Ov002Duel *duel = &gOv002_Duel;
    if (gOv002_CommandQueue[0x80c / 4] || gOv002_CommandQueue[0x808 / 4])
        return 0;
    if (gOv002_PlayerTypes[idx] == 1)
        return duel->turnPlayer == idx && duel->idle && duel->turnStep == 3;
    if (idx == gOv002_DuelInfo[1])
        return duel->selectionKind || Ov002_IsScreenCommandBusy(0x31) ||
               Ov002_IsScreenCommandBusy(0x32);
    return !(gOv002_LinkState & 1) && Ov002_IsAdjustedLinkBalancePositive();
}
