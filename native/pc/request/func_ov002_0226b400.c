#include "request.h"
#include "duel_commands.h"
#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_FilterHandDiscardOrSend(int player, int kind, int slot);
extern int Ov002_ShowHandCardPrompt(int x);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind9CardSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_RunHandDiscardOrSendRequest(int side, int count, int flags) {
    int f16;
    u32 i;
    int found = 0;
    i = 0;
    int f1 = flags & 1;
    int f2 = flags & 2;
    int f8 = flags & 8;
    f16 = flags & 16;
    int f32 = flags & 32;
    int f128 = flags & 128;
    if (i < gOv002_Duel.players[side & 1].handCount) {
        do {
            if (Ov002_FilterHandDiscardOrSend(side, 11, i)) {
                found = 1;
                break;
            }
            i++;
        } while (i < gOv002_Duel.players[side & 1].handCount);
    }
    switch (gOv002_Duel.requestState) {
    case 0:
        if (!found)
            return 1;
        Ov002_BeginEventGroup();
        gOv002_Duel.replyValues[1] = count;
        gOv002_Duel.requestState++;
    /* fall through */
    case 1:
        if (gOv002_PlayerTypes[side] == 0) {
            if (f32)
                Ov002_ShowHandCardPrompt(0x3d);
            else if (f8)
                Ov002_ShowHandCardPrompt(0x14);
            else if (f1)
                Ov002_ShowHandCardPrompt(0x29);
            else
                Ov002_ShowHandCardPrompt(0xeb);
        }
        gOv002_Duel.requestState++;
        return 0;
    case 2:
        if (!gOv002_Duel.replyValues[1] || !found) {
            Ov002_EndEventGroup();
            return 1;
        }
        if (gOv002_PlayerTypes[side] == 1) {
            Ov002_AiPickTarget(side, (!f16 && !f128) + 2, Ov002_FilterHandDiscardOrSend);
        } else {
            u32 index = gOv002_Duel.players[side & 1].handCount - 1;
            if (index >= (u32)gOv002_Duel.selectedIndex - 1u)
                index = gOv002_Duel.selectedIndex - 1;
            Ov002_StartScreenCommand(7, side, 11, index);
            Ov002_StartKind9CardSelection(pc_request_reference(Ov002_FilterHandDiscardOrSend));
        }
        gOv002_Duel.requestState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked()) {
            gOv002_Duel.replyValues[2] = gOv002_Duel.selectedIndex;
            gOv002_Duel.requestState++;
            return 0;
        }
        gOv002_Duel.requestState -= 2;
        return 0;
    case 4:
        if (f32) {
            int selected = gOv002_Duel.replyValues[2];
            if (f16)
                Ov002_SendHandCardAsCost(side, selected);
            else
                Ov002_SendHandCardToGrave(side, &gOv002_Duel.players[side & 1].hand[selected],
                                          f2 != 0);
        } else {
            int selected = gOv002_Duel.replyValues[2];
            if (f128)
                Ov002_DiscardHandCardForHandLimit(side, selected);
            else if (f16)
                Ov002_DiscardHandCardAsCost(side, selected);
            else
                Ov002_DiscardHandCard(side, selected, f2);
        }
        gOv002_Duel.replyValues[1]--;
        gOv002_Duel.requestState -= 2;
        return 0;
    }
    return 0;
}
