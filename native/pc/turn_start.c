#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern u8 gOv002_AiState[];
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void Ov002_ClearDuelBytes(void *dst, int size);
int Ov002_StartTurn(void) {
    int side = gOv002_Duel.turnPlayer;
    switch (gOv002_Duel.stepState) {
    case 0:
        Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (gOv002_PlayerTypes[side] == 1)
            Ov002_ClearDuelBytes(gOv002_AiState, 0x218);
        gOv002_Duel.stepState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffect(side, 0xb, 0x1356) != 0)
            Ov002_QueueSetPlayerFlag(side, 0x18, 1);
        if (gOv002_Duel.duelKind != 1 && gOv002_Duel.turnCount == (u32)gOv002_Duel.timeUpTurn + 1)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 1, 0, 0);
        if (gOv002_Duel.turnCount == (u32)gOv002_Duel.timeUpTurn + 4)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 2, 0, 0);
        break;
    }
    return 1;
}
