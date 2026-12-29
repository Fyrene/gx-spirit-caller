#include "request.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequestedHandCard(int side, int kind, int index);
int Ov002_RunChooseHandCardRequest(int side, int id) {
    unsigned short card = gOv002_Duel.requestValues[1];
    unsigned int i, found;
    Ov002CardWord *slot;
    char buffer[256];
    switch (gOv002_Duel.requestState) {
    case 0:
        found = 0;
        gOv002_Duel.replyValues[0] = 0;
        gOv002_Duel.replyValues[1] = 0;
        gOv002_Duel.replyValues[2] = id;
        i = found;
        if (i < gOv002_Duel.players[side & 1].handCount)
            do {
                if (Ov002_FilterRequestedHandCard(side, 0xb, i)) {
                    found = 1;
                    break;
                }
                i++;
            } while (i < gOv002_Duel.players[side & 1].handCount);
        if (!found)
            return 1;
        switch (id) {
        case 0x135b:
            break;
        case 0x132b:
            Ov002_ShowPrompt(side, 0x1f);
            break;
        case 0x137c:
            Ov002_ShowPrompt(side, 0x2e);
            break;
        case 0x1579:
        case 0x17c3:
            Ov002_ShowPrompt(side, 0x11e);
            break;
        case 0x16d3:
            pc_expand_text(buffer, DialogText_Get(0x60), "%s", Card_GetName(card));
            pc_request_text(side, buffer);
            break;
        case 0x15dc:
        case 0x1888:
            Ov002_ShowPrompt(side, 0x1f);
            break;
        case 0x15e8:
            Ov002_ShowPrompt(side, 0xf3);
            break;
        case 0x1a19:
            Ov002_ShowPrompt(side, 0x46);
            break;
        }
        if (gOv002_PlayerTypes[side] == 1)
            Ov002_AiPickTarget(side, id, Ov002_FilterRequestedHandCard);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterRequestedHandCard));
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            gOv002_Duel.replyValues[0] = gOv002_Duel.selectedIndex;
            slot = &gOv002_Duel.players[side & 1].hand[gOv002_Duel.selectedIndex];
            gOv002_Duel.replyValues[1] = slot->index * 2 + slot->player;
            gOv002_Duel.requestState++;
            return 0;
        }
        gOv002_Duel.requestState--;
        return 0;
    case 2:
        Ov002_QueueShowTargetCopy(side, 0xb, gOv002_Duel.replyValues[1]);
        gOv002_Duel.requestState++;
        return 0;
    }
    return 1;
}
