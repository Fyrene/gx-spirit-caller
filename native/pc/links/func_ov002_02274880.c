#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];

extern int Ov002_AskYesNo(int x);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterLowLevelOpposingTribute(int arg0, int arg1, int arg2);
extern int Ov002_ChooseSummonTributes(void);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);

int Ov002_ChooseLowLevelOpposingTribute(void) {
    if (gOv002_Selection.flag1) {
        switch (gOv002_Selection.phase) {
        case 0:
            gOv002_Selection.phase++;
            /* fall through */
        case 1:
            if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                gOv002_Duel.dialogResult = 1;
            else
                Ov002_AskYesNo(1);
            gOv002_Selection.count = 0;
            gOv002_Selection.phase++;
            return 0;
        case 2:
            if (gOv002_Duel.dialogResult == 0)
                return -1;
            if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                                   Ov002_FilterLowLevelOpposingTribute);
            else
                Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterLowLevelOpposingTribute));
            gOv002_Selection.phase++;
            return 0;
        case 3:
            if (Ov002_IsTargetPicked()) {
                int player = gOv002_Duel.selectedPlayer;
                int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
                Ov002_StartScreenCommand(0x28, player, sum,
                                    gOv002_Duel.players[player & 1].slots[sum].card.index * 2 +
                                        gOv002_Duel.players[player & 1].slots[sum].card.player);
                gOv002_Selection.list[gOv002_Selection.count++] = (u8)player | ((u8)sum << 8);
                gOv002_Selection.phase++;
                gOv002_Selection.savedCard = gOv002_Selection.card;
                return 1;
            }
            Ov002_StartScreenCommand(0x29, 0, 0, 0);
            gOv002_Selection.phase = 1;
            return 0;
        }
        return 0;
    }
    return Ov002_ChooseSummonTributes();
}
