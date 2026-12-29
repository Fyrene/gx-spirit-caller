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
extern int Ov002_FilterLavaGolemTribute(int player, int a, int b);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_ChooseLavaGolemTributes(void) {
    char buf[256];
    int side, index;
    switch (gOv002_Selection.phase) {
    case 0:
        gOv002_Selection.phase++;
        /* fall through */
    case 1:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            gOv002_Duel.dialogResult = 1;
        else {
            pc_request_number(buf, DialogText_Get(2), 2);
            pc_show_prompt_text(1, buf, 0);
        }
        gOv002_Selection.count = 0;
        gOv002_Selection.phase++;
        return 0;
    case 2:
        if (gOv002_Duel.dialogResult == 0)
            return -1;
        /* fall through */
    case 4:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterLavaGolemTribute);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterLavaGolemTribute));
        gOv002_Selection.phase++;
        return 0;
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            side = gOv002_Duel.selectedPlayer;
            index = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, side, index,
                                gOv002_Duel.players[side & 1].slots[index].card.index * 2 +
                                    gOv002_Duel.players[side & 1].slots[index].card.player);
            gOv002_Selection.list[gOv002_Selection.count++] = (u8)side | ((u8)index << 8);
            gOv002_Selection.phase++;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Selection.phase = 1;
        return 0;
    case 6:
        gOv002_Selection.savedCard = gOv002_Selection.card;
        return 1;
    }
    return 0;
}
