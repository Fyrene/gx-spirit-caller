#include "request.h"
#include "duel_card_tables.h"
#include <stdlib.h>
#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];

extern int func_ov002_021f4260(int a, int b);

int func_ov002_0226a284(int a, int b, int c) {
    if (data_ov002_022cd744[a] == 1)
        return 1;
    if (data_ov002_022cf16c.requestState == 0) {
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
            pc_request_name(a, DialogText_Get(func_ov002_021f4260(b, c)));
            break;
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    } else {
        data_ov002_022cf16c.replyValues[0] = data_ov002_022cf16c.dialogResult;
        return 1;
    }
}
