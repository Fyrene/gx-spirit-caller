#include "request.h"
#include "game/ov002_battle.h"
#include <stdio.h>
#include <stdlib.h>
extern int data_ov002_022cd744[];
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_GetCardCopyAt(int player, int kind, int extra);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0226c584(int arg0, int arg1, int arg2);
extern int func_ov002_0226c5f4(int a, int b, int c);
extern int func_ov002_0226c6a8(int arg0, int arg1, int arg2);
extern int func_ov002_0226c708(int a, int b, int c);
extern int func_ov002_0226c7cc(int a, int b, int c);
extern int func_ov002_0226c884(int player, int a1, int a2);
extern int func_ov002_0226c930(int a, int b, int c);
int func_ov002_0226c988(int a, int b, int c) {
    int x, y, kind, extra;
    TargetFilter callback;
    (void)c;
    switch (data_ov002_022cf16c.requestState) {
    case 0:
        switch (b) {
        case 0x12dc:
            func_ov002_021ae400(a, 0x12);
            callback = func_ov002_0226c584;
            break;
        case 0x139c:
            gOv002_Battle.player = 1 - a;
            gOv002_Battle.slot = data_ov002_022cf16c.requestValues[1];
            func_ov002_0229ade0(11, data_ov002_022cf16c.requestValues[1], a, -1);
            func_ov002_0229ade0(10, 0, 0, 0);
            func_ov002_021ae400(a, 0xde);
            callback = func_ov002_0226c930;
            break;
        case 0x142a:
        case 0x18b5:
            func_ov002_021ae400(a, 0x95);
            callback = func_ov002_0226c5f4;
            break;
        case 0x1516:
            callback = func_ov002_0226c7cc;
            break;
        case 0x151a:
            func_ov002_021ae400(a, 0x4d);
            callback = func_ov002_0226c6a8;
            break;
        case 0x1544:
        case 0x15f3:
            func_ov002_021ae400(a, 0x7b);
            callback = func_ov002_0226c6a8;
            break;
        case 0x16df:
            callback = func_ov002_0226c884;
            break;
        case 0x198e:
            func_ov002_021ae400(a, 0x7c);
            callback = func_ov002_0226c708;
            break;
        default:
            fprintf(stderr, "Unsupported target filter for card %x\n", b);
            abort();
        }
        if (data_ov002_022cd744[a] == 1)
            Ov002_AiPickTarget(a, b, callback);
        else
            func_ov002_022592ec(pc_request_reference(callback));
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            kind = data_ov002_022cf16c.selectedArea;
            extra = data_ov002_022cf16c.selectedIndex;
            x = data_ov002_022cf16c.selectedPlayer;
            y = kind + extra;
            data_ov002_022cf16c.replyValues[0] = (u8)x | ((u8)y << 8);
            data_ov002_022cf16c.replyValues[1] = Ov002_GetCardCopyAt(x, kind, extra);
            data_ov002_022cf16c.requestState++;
            return 0;
        } else {
            data_ov002_022cf16c.requestState--;
        }
        return 0;
    default:
        return 1;
    }
}
