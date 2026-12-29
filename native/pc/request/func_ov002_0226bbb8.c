#include "request.h"
extern int Ov002_FilterOtherHandCard(int, int, int);
#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2,
                               unsigned short a3);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterFengshengMirrorSpirit(int arg0, int arg1, int idx);
extern int Ov002_FilterOtherHandMonster(int arg0, int arg1, int arg2);
int Ov002_RunChooseOtherHandCardRequest(int side, int id, int flag) {
    TargetFilter callback = Ov002_FilterOtherHandCard;
    int other;
    Ov002CardWord *slot;
    switch (id) {
    case 0x1509:
        callback = Ov002_FilterFengshengMirrorSpirit;
        break;
    case 0x14ab:
    case 0x1546:
    case 0x1a70:
        callback = Ov002_FilterOtherHandMonster;
        break;
    }
    switch (gOv002_Duel.requestState) {
    case 0:
        if (gOv002_Duel.players[(1 - side) & 1].handCount == 0)
            gOv002_Duel.replyValues[0] = 0xffff;
        Ov002_ShowPrompt(side, 0xf4);
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (flag)
            Ov002_QueueSetHandOpen(1 - side, 1);
        gOv002_Duel.requestState++;
        return 0;
    case 2:
        if (gOv002_PlayerTypes[side] == 1) {
            if (flag)
                Ov002_AiPickTarget(side, id, callback);
            else {
                other = 1 - side;
                Ov002_QueueCommand((other ? 0x8000 : 0) | 0x53, 0, 0, 0);
                gOv002_Duel.replyValues[0] =
                    Ov002_Random(gOv002_Duel.players[other & 1].handCount);
                gOv002_Duel.requestState = 4;
                return 0;
            }
        } else
            Ov002_StartKind7LocalSelection(pc_request_reference(callback));
        gOv002_Duel.requestState++;
        return 0;
    case 3:
        if (!Ov002_IsTargetPicked()) {
            gOv002_Duel.requestState = 0;
            return 0;
        }
        gOv002_Duel.replyValues[0] = gOv002_Duel.selectedIndex;
        gOv002_Duel.requestState++;
        return 0;
    case 4:
        other = 1 - side;
        slot = &gOv002_Duel.players[other & 1].hand[gOv002_Duel.replyValues[0]];
        Ov002_QueueShowTargetCopy(other, 0xb, slot->index * 2 + slot->player);
        gOv002_Duel.requestState++;
        return 0;
    case 5:
        if (flag)
            Ov002_QueueSetHandOpen(1 - side, 0);
        gOv002_Duel.requestState++;
        return 0;
    }
    return 1;
}
