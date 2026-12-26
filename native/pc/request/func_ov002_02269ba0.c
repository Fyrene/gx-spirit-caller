#include "request.h"
#include "duel_card_tables.h"
#include <stdlib.h>
extern char *Card_GetTypeName(int idx);
extern char *Card_GetAttributeName(int idx);
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_AskYesNo(int x);
extern int func_ov002_021ae4bc(int self, int idx);
extern int func_ov002_021ae514(int, int, int, int, int, int);
extern int Ov002_FindCopyByCardId(int a, unsigned int b);
extern int Ov002_CountMonsters(int arg0);
extern int func_ov002_021f4260(int, int);
extern int func_ov002_02281ae8(int self);
extern int func_ov002_02281b5c(int player, int slot);
extern int data_ov002_022cd744[];
int func_ov002_02269ba0(int player, int id, int arg) {
    int a, b, c;
    char buf2[256];
    char buf1[256];
    int values[6];
    int count, i;
    switch (data_ov002_022cf16c.requestState) {
    case 0:
        if (data_ov002_022cd744[player] == 1) {
            switch (id) {
            case 0xfe0:
            case 0x1488:
            case 0x15dd:
                data_ov002_022cf16c.replyValues[0] = 1;
                break;
            case 0x140d:
                data_ov002_022cf16c.replyValues[0] = func_ov002_02281ae8(player);
                break;
            case 0x1544:
                data_ov002_022cf16c.replyValues[0] =
                    data_ov002_022cf16c.players[player & 1].handCount == 0;
                break;
            case 0x153f:
                data_ov002_022cf16c.replyValues[0] = func_ov002_02281b5c(1 - player, arg);
                break;
            case 0x167a:
                data_ov002_022cf16c.replyValues[0] =
                    data_ov002_022cf16c.players[player & 1].lifePoints <
                    data_ov002_022cf16c.players[(1 - player) & 1].lifePoints;
                break;
            case 0x1300:
                data_ov002_022cf16c.replyValues[0] =
                    (data_ov002_022cf16c.turnPlayer != player &&
                     Ov002_CountMonsters(player) > Ov002_CountMonsters(1 - player));
                break;
            case 0x12fd:
                data_ov002_022cf16c.replyValues[0] =
                    (data_ov002_022cf16c.turnPlayer != player &&
                     data_ov002_022cf16c.players[player & 1].lifePoints < 0xbb8);
                break;
            case 0x1932:
                data_ov002_022cf16c.replyValues[0] = data_ov002_022cf16c.turnPlayer != player;
                break;
            default:
                data_ov002_022cf16c.replyValues[0] = 0;
                break;
            }
            return 1;
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        switch (id) {
        case 0x10d6:
            pc_request_name(player, DialogText_Get(0x1ac));
            break;
        case 0x12f3:
        case 0x14b3:
        case 0x1a19:
        case 0x1a50:
        case 0x1a67:
            func_ov002_021ae400(player, 0x11);
            break;
        case 0x135b:
            if (arg)
                func_ov002_021ae400(player, 0x11);
            else
                func_ov002_021ae400(player, 0xed);
            break;
        case 0x1357:
            pc_request_name(player, Card_GetTypeName(arg));
            break;
        case 0x139c:
            Ov002_AskYesNo(0xe1);
            break;
        case 0x140d:
            Ov002_AskYesNo(0xb);
            break;
        case 0x1488:
            func_ov002_021ae4bc(0xe, Ov002_FindCopyByCardId(player, id));
            break;
        case 0x153f:
            a = func_ov002_021f4260(id, 0);
            b = func_ov002_021f4260(id, 1);
            c = func_ov002_021f4260(id, 2);
            func_ov002_021ae514(0x104, a, b, c, 0, 15);
            break;
        case 0x1544:
            a = 0;
            if (data_ov002_022cf16c.players[player & 1].handCount != 0)
                a |= 1;
            if (Ov002_CountMonsters(player) != 0)
                a |= 2;
            b = func_ov002_021f4260(id, 0);
            c = func_ov002_021f4260(id, 1);
            func_ov002_021ae514(0x103, b, c, 0, 0, a);
            break;
        case 0x15dd:
            Ov002_AskYesNo(0x55);
            break;
        case 0x15f3:
            func_ov002_021ae400(player, 0x7b);
            break;
        case 0x167a:
            Ov002_AskYesNo(0x12a);
            break;
        case 0x1516:
        case 0x16df:
            func_ov002_021ae400(player, 0x3a);
            break;
        case 0x1717:
            func_ov002_021ae400(player, 0xd);
            break;
        case 0x171f:
        case 0x197d:
        case 0x19c2:
            pc_request_name(player, Card_GetAttributeName(arg));
            break;
        case 0x1739:
            count = 0;
            for (i = 1; i <= 6; i++) {
                if (arg & (1 << i))
                    values[count++] = i;
            }
            if (count != 2)
                abort();
            pc_request_number(buf1, DialogText_Get(0x129), values[0]);
            pc_request_number(buf2, buf1, values[1]);
            pc_request_text(player, buf2);
            break;
        case 0x17c3:
            Ov002_AskYesNo(0x2f);
            break;
        case 0x1968:
            func_ov002_021ae400(player, 0x1f);
            break;
        case 0x198e:
            if (arg)
                func_ov002_021ae400(player, 0x141);
            else
                func_ov002_021ae400(player, 0x122);
            break;
        default:
            func_ov002_021ae4bc(0xfa, Ov002_FindCopyByCardId(player, id));
            break;
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    default:
        data_ov002_022cf16c.replyValues[0] = data_ov002_022cf16c.dialogResult;
        return 1;
    }
}
