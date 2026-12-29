#include "request.h"
#include "game/ov002_battle.h"
#include <stdio.h>
#include <stdlib.h>
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_GetCardCopyAt(int player, int kind, int extra);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_FilterEctoplasmerTribute(int arg0, int arg1, int arg2);
extern int Ov002_FilterControlExchangeMonster(int a, int b, int c);
extern int Ov002_FilterRequestPlayerMonster(int arg0, int arg1, int arg2);
extern int Ov002_FilterInfernoRecklessSummonMonster(int a, int b, int c);
extern int Ov002_FilterBubbleCrashCard(int a, int b, int c);
extern int Ov002_FilterSpatialCollapseCard(int player, int a1, int a2);
extern int Ov002_FilterPatricianOfDarknessTarget(int a, int b, int c);
int Ov002_RunEffectTargetRequest(int a, int b, int c) {
    int x, y, kind, extra;
    TargetFilter callback;
    (void)c;
    switch (gOv002_Duel.requestState) {
    case 0:
        switch (b) {
        case 0x12dc:
            Ov002_ShowPrompt(a, 0x12);
            callback = Ov002_FilterEctoplasmerTribute;
            break;
        case 0x139c:
            gOv002_Battle.player = 1 - a;
            gOv002_Battle.slot = gOv002_Duel.requestValues[1];
            Ov002_StartScreenCommand(11, gOv002_Duel.requestValues[1], a, -1);
            Ov002_StartScreenCommand(10, 0, 0, 0);
            Ov002_ShowPrompt(a, 0xde);
            callback = Ov002_FilterPatricianOfDarknessTarget;
            break;
        case 0x142a:
        case 0x18b5:
            Ov002_ShowPrompt(a, 0x95);
            callback = Ov002_FilterControlExchangeMonster;
            break;
        case 0x1516:
            callback = Ov002_FilterBubbleCrashCard;
            break;
        case 0x151a:
            Ov002_ShowPrompt(a, 0x4d);
            callback = Ov002_FilterRequestPlayerMonster;
            break;
        case 0x1544:
        case 0x15f3:
            Ov002_ShowPrompt(a, 0x7b);
            callback = Ov002_FilterRequestPlayerMonster;
            break;
        case 0x16df:
            callback = Ov002_FilterSpatialCollapseCard;
            break;
        case 0x198e:
            Ov002_ShowPrompt(a, 0x7c);
            callback = Ov002_FilterInfernoRecklessSummonMonster;
            break;
        default:
            fprintf(stderr, "Unsupported target filter for card %x\n", b);
            abort();
        }
        if (gOv002_PlayerTypes[a] == 1)
            Ov002_AiPickTarget(a, b, callback);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(callback));
        gOv002_Duel.requestState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            kind = gOv002_Duel.selectedArea;
            extra = gOv002_Duel.selectedIndex;
            x = gOv002_Duel.selectedPlayer;
            y = kind + extra;
            gOv002_Duel.replyValues[0] = (u8)x | ((u8)y << 8);
            gOv002_Duel.replyValues[1] = Ov002_GetCardCopyAt(x, kind, extra);
            gOv002_Duel.requestState++;
            return 0;
        } else {
            gOv002_Duel.requestState--;
        }
        return 0;
    default:
        return 1;
    }
}
