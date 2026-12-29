#include "request.h"
#include "duel_card_tables.h"
#include <stdlib.h>
#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];

extern int Ov002_GetEffectOptionMessage(int a, int b);

int Ov002_RunShowSelectionRequest(int a, int b, int c) {
    if (gOv002_PlayerTypes[a] == 1)
        return 1;
    if (gOv002_Duel.requestState == 0) {
        switch (b) {
        case 0x1368:
        case 0x1568:
        case 0x1590:
        case 0x1593:
        case 0x15de:
        case 0x169d:
        case 0x16d3:
        case 0x1803:
        case 0x1a7e:
            pc_request_name(a, Card_GetName(c));
            break;
        default:
            pc_request_name(a, DialogText_Get(Ov002_GetEffectOptionMessage(b, c)));
            break;
        }
        gOv002_Duel.requestState++;
        return 0;
    } else {
        gOv002_Duel.replyValues[0] = gOv002_Duel.dialogResult;
        return 1;
    }
}
