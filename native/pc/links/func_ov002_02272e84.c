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
extern int Ov002_FilterSpecialSummonTribute(int player, int a, int b);
extern int Ov002_FilterTributeForCard6757(int player, int arg1, int arg2);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_GetSpecialSummonTributeCount(int id);
static inline int addTarget(Ov002Selection *state, u16 *list, int player, int slot) {
    list[state->count] = (u8)player | ((u8)slot << 8);
    return ++state->count >= Ov002_GetSpecialSummonTributeCount(state->card);
}
int Ov002_ChooseMultiSpecialSummonTributes(void) {
    int selection = gOv002_Selection.card;
    int (*callback)(int, int, int) = Ov002_FilterSpecialSummonTribute;
    switch (selection) {
    case 0x1a65:
        callback = Ov002_FilterTributeForCard6757;
        break;
    }
    switch (gOv002_Selection.phase) {
    case 0:
        gOv002_Selection.count = 0;
        Ov002_ShowPrompt(gOv002_Selection.player, 0x12);
        gOv002_Selection.phase++;
        return 0;
    case 1:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, selection, callback);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(callback));
        gOv002_Selection.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = gOv002_Duel.selectedPlayer;
            int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, player, sum,
                                gOv002_Duel.players[player & 1].slots[sum].card.index * 2 +
                                    gOv002_Duel.players[player & 1].slots[sum].card.player);
            if (addTarget(&gOv002_Selection, gOv002_Selection.list, player, sum))
                return 1;
            gOv002_Selection.phase--;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        return -1;
    }
    return 0;
}
