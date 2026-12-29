#include "request.h"
#include "duel_card_tables.h"
#include <stdlib.h>
extern char *Card_GetTypeName(int idx);
extern char *Card_GetAttributeName(int idx);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern int Ov002_AskFromFourOptions(int, int, int, int, int, int);
extern int Ov002_FindCopyByCardId(int a, unsigned int b);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_GetEffectOptionMessage(int, int);
extern int Ov002_AiHasSpellDiscardCandidate(int self);
extern int Ov002_AiGuessHandCardKind(int player, int slot);
extern int gOv002_PlayerTypes[];
int Ov002_RunCardPromptRequest(int player, int id, int arg) {
    int a, b, c;
    char buf2[256];
    char buf1[256];
    int values[6];
    int count, i;
    switch (gOv002_Duel.requestState) {
    case 0:
        if (gOv002_PlayerTypes[player] == 1) {
            switch (id) {
            case 0xfe0:
            case 0x1488:
            case 0x15dd:
                gOv002_Duel.replyValues[0] = 1;
                break;
            case 0x140d:
                gOv002_Duel.replyValues[0] = Ov002_AiHasSpellDiscardCandidate(player);
                break;
            case 0x1544:
                gOv002_Duel.replyValues[0] =
                    gOv002_Duel.players[player & 1].handCount == 0;
                break;
            case 0x153f:
                gOv002_Duel.replyValues[0] = Ov002_AiGuessHandCardKind(1 - player, arg);
                break;
            case 0x167a:
                gOv002_Duel.replyValues[0] =
                    gOv002_Duel.players[player & 1].lifePoints <
                    gOv002_Duel.players[(1 - player) & 1].lifePoints;
                break;
            case 0x1300:
                gOv002_Duel.replyValues[0] =
                    (gOv002_Duel.turnPlayer != player &&
                     Ov002_CountMonsters(player) > Ov002_CountMonsters(1 - player));
                break;
            case 0x12fd:
                gOv002_Duel.replyValues[0] =
                    (gOv002_Duel.turnPlayer != player &&
                     gOv002_Duel.players[player & 1].lifePoints < 0xbb8);
                break;
            case 0x1932:
                gOv002_Duel.replyValues[0] = gOv002_Duel.turnPlayer != player;
                break;
            default:
                gOv002_Duel.replyValues[0] = 0;
                break;
            }
            return 1;
        }
        gOv002_Duel.requestState++;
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
            Ov002_ShowPrompt(player, 0x11);
            break;
        case 0x135b:
            if (arg)
                Ov002_ShowPrompt(player, 0x11);
            else
                Ov002_ShowPrompt(player, 0xed);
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
            Ov002_AskYesNoAboutCard(0xe, Ov002_FindCopyByCardId(player, id));
            break;
        case 0x153f:
            a = Ov002_GetEffectOptionMessage(id, 0);
            b = Ov002_GetEffectOptionMessage(id, 1);
            c = Ov002_GetEffectOptionMessage(id, 2);
            Ov002_AskFromFourOptions(0x104, a, b, c, 0, 15);
            break;
        case 0x1544:
            a = 0;
            if (gOv002_Duel.players[player & 1].handCount != 0)
                a |= 1;
            if (Ov002_CountMonsters(player) != 0)
                a |= 2;
            b = Ov002_GetEffectOptionMessage(id, 0);
            c = Ov002_GetEffectOptionMessage(id, 1);
            Ov002_AskFromFourOptions(0x103, b, c, 0, 0, a);
            break;
        case 0x15dd:
            Ov002_AskYesNo(0x55);
            break;
        case 0x15f3:
            Ov002_ShowPrompt(player, 0x7b);
            break;
        case 0x167a:
            Ov002_AskYesNo(0x12a);
            break;
        case 0x1516:
        case 0x16df:
            Ov002_ShowPrompt(player, 0x3a);
            break;
        case 0x1717:
            Ov002_ShowPrompt(player, 0xd);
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
            Ov002_ShowPrompt(player, 0x1f);
            break;
        case 0x198e:
            if (arg)
                Ov002_ShowPrompt(player, 0x141);
            else
                Ov002_ShowPrompt(player, 0x122);
            break;
        default:
            Ov002_AskYesNoAboutCard(0xfa, Ov002_FindCopyByCardId(player, id));
            break;
        }
        gOv002_Duel.requestState++;
        return 0;
    default:
        gOv002_Duel.replyValues[0] = gOv002_Duel.dialogResult;
        return 1;
    }
}
