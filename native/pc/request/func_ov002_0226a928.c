#include "request.h"
#include "command_queue.h"
#include "commands/screen.h"
extern PcCommandQueue data_ov002_022ce950;
extern u32 data_ov002_022cdc68;
extern int data_ov002_022cd73c[];
extern void func_ov002_021b1570(int a, int b, void *c, int n);
extern int func_ov002_0226b8f8(int side, int flag, int count);
extern int func_ov002_0226bbb8(int side, int id, int flag);
extern int func_ov002_0226bfa8(int side, int id);
extern int func_ov002_0226cf50(int idx);
extern int func_ov002_0226c368(int a, int b, int c);
extern int func_ov002_0226c988(int a, int b, int c);
extern int func_ov002_0226a3bc(int a, int b);
extern int func_ov002_0226a488(int unused0, int arg1);
extern int func_ov002_0226cd68(int a, int b);
extern int func_ov002_0226ce8c(int idx, int unused, int p);
extern int func_ov002_0226d00c(int a, int b);
/* Original caller passes the side although the constant-return C definition ignores it. */
extern int func_ov002_0226d530(int side);
extern int func_ov002_0226cc0c(int a, int b, int c);
extern int func_ov002_02269ba0(int a, int b, int c);
extern int func_ov002_0226a284(int a, int b, int c);
extern int Ov002_RunDamageStepRequest(int a, int b);
extern int func_ov002_0226a504(void);
extern int func_ov002_0226a730(void);
extern int func_ov002_0226d538(int player, int id, int amount);
int func_ov002_0226a928(void) {
    struct {
        u16 operation;
        char payload[16];
    } message;
    _Static_assert(sizeof message == 18, "EUR operation and eight halfwords");
    Ov002Duel *duel = &data_ov002_022cf16c;
    int result;
    if (duel->requestActive == 0)
        return 0;
    if (duel->requestRemote != 0 && duel->requestPlayer == (data_ov002_022cd73c[1] ^ 1)) {
        if (duel->requestRemote == 2) {
            message.operation = duel->requestKind;
            func_ov002_0229cd70(message.payload, duel->requestValues, sizeof message.payload);
            func_ov002_021b1570(30, -1, &message, 18);
            duel->requestRemote = 1;
        }
        result = (data_ov002_022cdc68 >> 9) & 1;
    } else {
        switch (duel->requestKind) {
        case 1:
        case 2:
            result = func_ov002_0226b400(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 3:
            result = func_ov002_0226b73c(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1], 1);
            break;
        case 4:
            result = func_ov002_0226b73c(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1], 0);
            break;
        case 5:
            result = func_ov002_0226b8f8(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 6:
            result = func_ov002_0226bbb8(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 7:
            result = func_ov002_0226bfa8(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 8:
            result = func_ov002_0226cf50(duel->requestPlayer);
            break;
        case 9:
            result = func_ov002_0226c368(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 10:
            result = func_ov002_0226c988(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 11:
            result = func_ov002_0226a3bc(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 12:
            result = func_ov002_0226a488(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 13:
            result = func_ov002_0226cd68(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 14:
            result = func_ov002_0226ce8c(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 15:
            result = func_ov002_0226d00c(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 16:
            result = func_ov002_0226d530(duel->requestPlayer);
            break;
        case 17:
            result = func_ov002_0226cc0c(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 18:
            result = func_ov002_02269ba0(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 19:
            result = func_ov002_0226a284(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 20:
            result = Ov002_RunDamageStepRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 21:
            result = func_ov002_0226a504();
            break;
        case 22:
            result = func_ov002_0226a730();
            break;
        case 23:
            result = func_ov002_0226d538(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        default:
            return 1;
        }
    }
    if (result != 0) {
        if (data_ov002_022ce950.count != 0)
            return 1;
        if (duel->requestRemote != 0 && duel->requestPlayer == data_ov002_022cd73c[1]) {
            func_ov002_021b1570(31, -1, duel->replyValues, sizeof duel->replyValues);
        }
        duel->requestActive = 0;
    }
    return 1;
}
