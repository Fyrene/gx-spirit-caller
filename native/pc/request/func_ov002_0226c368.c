#include "request.h"
extern int data_ov002_022cd744[];
extern int func_ov002_0226c2b8(int a, int b, int c);
extern int func_ov002_021b1200(int (*fn)(int, int, int));
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern void Ov002_AiPickTarget(int a, int b, int (*fn)(int, int, int));
extern int func_ov002_0229ade0(int a, int b, int c, int d);
int func_ov002_0226c368(int a, int b, int c) {
    (void)b;
    c = (u8)c;
    switch (data_ov002_022cf16c.requestState) {
    case 0:
        data_ov002_022cf16c.requestValues[3] = c;
        data_ov002_022cf16c.replyValues[2] = 0;
        data_ov002_022cf16c.replyValues[1] = 0;
        if (func_ov002_021b1200(func_ov002_0226c2b8) == 0)
            return 1;
        func_ov002_021ae400(a, 0x12);
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cd744[a] == 1)
            Ov002_AiPickTarget(a, 1, func_ov002_0226c2b8);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_0226c2b8));
        data_ov002_022cf16c.requestState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            int x = data_ov002_022cf16c.selectedPlayer;
            int y = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            data_ov002_022cf16c.replyValues[x + 1] |= 1 << y;
            if (c) {
                const Ov002CardWord *s = &data_ov002_022cf16c.players[x & 1].slots[y].card;
                func_ov002_0229ade0(0x28, x, y, s->player + (s->index << 1));
            } else {
                int sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
                data_ov002_022cf16c.replyValues[0] =
                    (u8)data_ov002_022cf16c.selectedPlayer | ((u8)sum << 8);
                return 1;
            }
            data_ov002_022cf16c.requestState++;
            return 0;
        }
        func_ov002_0229ade0(0x29, 0, 0, 0);
        data_ov002_022cf16c.requestState = 0;
        return 0;
    case 3:
        if (data_ov002_022cf16c.requestValues[3] > 1) {
            data_ov002_022cf16c.requestValues[3]--;
            data_ov002_022cf16c.requestState = 1;
            return 0;
        }
        Ov002_TributeOwnSlots(a, data_ov002_022cf16c.replyValues[1] |
                                     (data_ov002_022cf16c.replyValues[2] << 16));
        data_ov002_022cf16c.requestState++;
        return 0;
    }
    return 1;
}
