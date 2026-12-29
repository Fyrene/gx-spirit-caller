#include "request.h"
#include "command_queue.h"
#include "commands/screen.h"
extern PcCommandQueue gOv002_CommandQueue;
extern u32 gOv002_LinkState;
extern int gOv002_DuelInfo[];
extern void Ov002_SendLinkMessage(int a, int b, void *c, int n);
extern int Ov002_RunRandomHandChoiceRequest(int side, int flag, int count);
extern int Ov002_RunChooseOtherHandCardRequest(int side, int id, int flag);
extern int Ov002_RunChooseHandCardRequest(int side, int id);
extern int Ov002_RunShowOtherDeckRequest(int idx);
extern int Ov002_RunTributeChoiceRequest(int a, int b, int c);
extern int Ov002_RunEffectTargetRequest(int a, int b, int c);
extern int Ov002_RunChangeControlRequest(int a, int b);
extern int Ov002_RunVanitysCallRequest(int unused0, int arg1);
extern int Ov002_RunMonsterTypeRequest(int a, int b);
extern int Ov002_RunAttributeRequest(int idx, int unused, int p);
extern int Ov002_RunCardListChoiceRequest(int a, int b);
/* Original caller passes the side although the constant-return C definition ignores it. */
extern int Ov002_CompleteRequest16(int side);
extern int Ov002_RunGraveCardChoiceRequest(int a, int b, int c);
extern int Ov002_RunCardPromptRequest(int a, int b, int c);
extern int Ov002_RunShowSelectionRequest(int a, int b, int c);
extern int Ov002_RunDamageStepRequest(int a, int b);
extern int Ov002_RunCoinTossRequest(void);
extern int Ov002_RunDiceRollRequest(void);
extern int Ov002_RunNumberRequest(int player, int id, int amount);
int Ov002_RunPlayerRequest(void) {
    struct {
        u16 operation;
        char payload[16];
    } message;
    _Static_assert(sizeof message == 18, "EUR operation and eight halfwords");
    Ov002Duel *duel = &gOv002_Duel;
    int result;
    if (duel->requestActive == 0)
        return 0;
    if (duel->requestRemote != 0 && duel->requestPlayer == (gOv002_DuelInfo[1] ^ 1)) {
        if (duel->requestRemote == 2) {
            message.operation = duel->requestKind;
            Ov002_CopyDuelBytes(message.payload, duel->requestValues, sizeof message.payload);
            Ov002_SendLinkMessage(30, -1, &message, 18);
            duel->requestRemote = 1;
        }
        result = (gOv002_LinkState >> 9) & 1;
    } else {
        switch (duel->requestKind) {
        case 1:
        case 2:
            result = Ov002_RunHandDiscardOrSendRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 3:
            result = Ov002_RunRandomHandSendRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1], 1);
            break;
        case 4:
            result = Ov002_RunRandomHandSendRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1], 0);
            break;
        case 5:
            result = Ov002_RunRandomHandChoiceRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 6:
            result = Ov002_RunChooseOtherHandCardRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 7:
            result = Ov002_RunChooseHandCardRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 8:
            result = Ov002_RunShowOtherDeckRequest(duel->requestPlayer);
            break;
        case 9:
            result = Ov002_RunTributeChoiceRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 10:
            result = Ov002_RunEffectTargetRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 11:
            result = Ov002_RunChangeControlRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 12:
            result = Ov002_RunVanitysCallRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 13:
            result = Ov002_RunMonsterTypeRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 14:
            result = Ov002_RunAttributeRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 15:
            result = Ov002_RunCardListChoiceRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 16:
            result = Ov002_CompleteRequest16(duel->requestPlayer);
            break;
        case 17:
            result = Ov002_RunGraveCardChoiceRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 18:
            result = Ov002_RunCardPromptRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 19:
            result = Ov002_RunShowSelectionRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        case 20:
            result = Ov002_RunDamageStepRequest(duel->requestPlayer, duel->requestValues[0]);
            break;
        case 21:
            result = Ov002_RunCoinTossRequest();
            break;
        case 22:
            result = Ov002_RunDiceRollRequest();
            break;
        case 23:
            result = Ov002_RunNumberRequest(duel->requestPlayer, duel->requestValues[0],
                                         duel->requestValues[1]);
            break;
        default:
            return 1;
        }
    }
    if (result != 0) {
        if (gOv002_CommandQueue.count != 0)
            return 1;
        if (duel->requestRemote != 0 && duel->requestPlayer == gOv002_DuelInfo[1]) {
            Ov002_SendLinkMessage(31, -1, duel->replyValues, sizeof duel->replyValues);
        }
        duel->requestActive = 0;
    }
    return 1;
}
