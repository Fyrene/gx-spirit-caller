#include "request.h"
extern int gOv002_PlayerTypes[];
extern int Ov002_FilterRequestedTribute(int a, int b, int c);
extern int Ov002_CountSlotsPassingTest(int (*fn)(int, int, int));
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern void Ov002_AiPickTarget(int a, int b, int (*fn)(int, int, int));
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_RunTributeChoiceRequest(int a, int b, int c) {
    (void)b;
    c = (u8)c;
    switch (gOv002_Duel.requestState) {
    case 0:
        gOv002_Duel.requestValues[3] = c;
        gOv002_Duel.replyValues[2] = 0;
        gOv002_Duel.replyValues[1] = 0;
        if (Ov002_CountSlotsPassingTest(Ov002_FilterRequestedTribute) == 0)
            return 1;
        Ov002_ShowPrompt(a, 0x12);
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (gOv002_PlayerTypes[a] == 1)
            Ov002_AiPickTarget(a, 1, Ov002_FilterRequestedTribute);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterRequestedTribute));
        gOv002_Duel.requestState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            int x = gOv002_Duel.selectedPlayer;
            int y = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            gOv002_Duel.replyValues[x + 1] |= 1 << y;
            if (c) {
                const Ov002CardWord *s = &gOv002_Duel.players[x & 1].slots[y].card;
                Ov002_StartScreenCommand(0x28, x, y, s->player + (s->index << 1));
            } else {
                int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
                gOv002_Duel.replyValues[0] =
                    (u8)gOv002_Duel.selectedPlayer | ((u8)sum << 8);
                return 1;
            }
            gOv002_Duel.requestState++;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Duel.requestState = 0;
        return 0;
    case 3:
        if (gOv002_Duel.requestValues[3] > 1) {
            gOv002_Duel.requestValues[3]--;
            gOv002_Duel.requestState = 1;
            return 0;
        }
        Ov002_TributeOwnSlots(a, gOv002_Duel.replyValues[1] |
                                     (gOv002_Duel.replyValues[2] << 16));
        gOv002_Duel.requestState++;
        return 0;
    }
    return 1;
}
