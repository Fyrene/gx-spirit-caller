#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterGateGuardianTribute(int player, int a, int b);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);

int Ov002_ChooseGateGuardianTributes(void) {
    char message[256];
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterGateGuardianTribute);
        else {
            pc_expand_text(message, DialogText_Get(0xd2), "%s",
                           Card_GetName(gOv002_Selection.count + 0x1119));
            pc_request_text(gOv002_Selection.player, message);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterGateGuardianTribute));
        }
        gOv002_Selection.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int player = gOv002_Duel.selectedPlayer;
            int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, player, sum,
                                gOv002_Duel.players[player & 1].slots[sum].card.index * 2 +
                                    gOv002_Duel.players[player & 1].slots[sum].card.player);
            gOv002_Selection.list[gOv002_Selection.count] =
                (unsigned char)player | ((unsigned char)sum << 8);
            if (++gOv002_Selection.count >= 3)
                return 1;
            gOv002_Selection.phase--;
            return 0;
        }
        return -1;
    }
    return 0;
}
