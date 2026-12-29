#include "request.h"
#include "duel_commands.h"
#include "game/ov002_duel.h"

extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2,
                               unsigned short a3);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_RunRandomHandSendRequest(int side, int flag, int count, int mode) {
    int index;
    Ov002CardWord *slot;
    switch (gOv002_Duel.requestState) {
    case 0:
        gOv002_Duel.replyValues[1] = count;
        if (count == 0 || gOv002_Duel.players[side & 1].handCount == 0)
            return 1;
        Ov002_BeginEventGroup();
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (gOv002_Duel.replyValues[1] && gOv002_Duel.players[side & 1].handCount) {
            index = Ov002_Random(gOv002_Duel.players[side & 1].handCount);
            Ov002_QueueCommand((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &gOv002_Duel.players[side & 1].hand[index];
            Ov002_QueueShowTargetCopy(side, 0xb, slot->index * 2 + slot->player);
            if (mode)
                Ov002_DiscardHandCard(side, index, flag);
            else
                Ov002_SendHandCardToGrave(side, slot, flag != 0);
            gOv002_Duel.replyValues[0] = slot->index * 2 + slot->player;
            gOv002_Duel.replyValues[1]--;
            return 0;
        }
        gOv002_Duel.requestState++;
        return 0;
    case 2:
        Ov002_EndEventGroup();
        return 1;
    }
    return 1;
}
