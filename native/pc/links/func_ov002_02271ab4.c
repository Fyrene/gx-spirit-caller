#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];

extern int Ov002_AskYesNo(int x);
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern int Ov002_GetHandCardLevel(int side, int index);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterSummonTribute(int player, int index, int offset);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);

int Ov002_ChooseSummonTributes(void) {
    switch (gOv002_Selection.phase) {
    case 0:
        switch (Ov002_GetHandCardLevel(gOv002_Selection.player, gOv002_Selection.index)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            gOv002_Selection.count = 0;
            return 1;
        case 5:
        case 6:
            if (gOv002_Selection.option == 1) {
                gOv002_Selection.count = 0;
                return 1;
            }
            gOv002_Selection.phase = 10;
            return 0;
        default:
            if (gOv002_Selection.option == 2) {
                gOv002_Selection.count = 0;
                return 1;
            }
            gOv002_Selection.phase = 20;
            return 0;
        }
    case 30:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            gOv002_Duel.dialogResult = 1;
        else {
            char buf3[256];
            pc_request_number(buf3, DialogText_Get(2), 3);
            pc_show_prompt_text(1, buf3, 0);
        }
        gOv002_Selection.count = 0;
        gOv002_Selection.phase++;
        return 0;
    case 31:
        if (gOv002_Duel.dialogResult == 0)
            return -1;
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, 1, Ov002_FilterSummonTribute);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterSummonTribute));
        gOv002_Selection.phase++;
        return 0;
    case 32:
        if (Ov002_IsTargetPicked() != 0) {
            int player = gOv002_Duel.selectedPlayer;
            int slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, player, slot,
                                gOv002_Duel.players[player & 1].slots[slot].card.index * 2 +
                                    gOv002_Duel.players[player & 1].slots[slot].card.player);
            gOv002_Selection.list[gOv002_Selection.count] =
                (unsigned char)player | ((unsigned char)slot << 8);
            if (++gOv002_Selection.count < 3) {
                if (Ov002_CountsAsTwoTributes(gOv002_Selection.player, gOv002_Selection.card,
                                              player, slot) != 0) {
                    if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                        gOv002_Duel.dialogResult = 1;
                    else
                        Ov002_AskYesNo(0x124);
                    gOv002_Selection.phase++;
                } else
                    gOv002_Selection.phase--;
                return 0;
            }
            return 1;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Selection.phase = 30;
        return 0;
    case 33:
        if (gOv002_Duel.dialogResult != 0) {
            int count = gOv002_Selection.count;
            gOv002_Selection.list[count] = gOv002_Selection.list[count - 1];
            if (++gOv002_Selection.count >= 3)
                return 1;
        }
        gOv002_Duel.dialogResult = 1;
        gOv002_Selection.phase -= 2;
        return 0;
    case 20:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            gOv002_Duel.dialogResult = 1;
        else {
            char buf2[256];
            pc_request_number(buf2, DialogText_Get(2), 2);
            pc_show_prompt_text(1, buf2, 0);
        }
        gOv002_Selection.count = 0;
        gOv002_Selection.phase++;
        return 0;
    case 21:
        if (gOv002_Duel.dialogResult == 0)
            return -1;
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, 1, Ov002_FilterSummonTribute);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterSummonTribute));
        gOv002_Selection.phase++;
        return 0;
    case 22:
        if (Ov002_IsTargetPicked() != 0) {
            int player = gOv002_Duel.selectedPlayer;
            int slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, player, slot,
                                gOv002_Duel.players[player & 1].slots[slot].card.index * 2 +
                                    gOv002_Duel.players[player & 1].slots[slot].card.player);
            gOv002_Selection.list[gOv002_Selection.count] =
                (unsigned char)player | ((unsigned char)slot << 8);
            if (++gOv002_Selection.count < 2) {
                if (Ov002_CountsAsTwoTributes(gOv002_Selection.player, gOv002_Selection.card,
                                              player, slot) != 0) {
                    if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                        gOv002_Duel.dialogResult = 1;
                    else
                        Ov002_AskYesNo(0x124);
                    gOv002_Selection.phase++;
                } else
                    gOv002_Selection.phase--;
                return 0;
            }
            return 1;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Selection.phase = 20;
        return 0;
    case 23:
        if (gOv002_Duel.dialogResult != 0) {
            int count = gOv002_Selection.count;
            gOv002_Selection.list[count] = gOv002_Selection.list[count - 1];
            if (++gOv002_Selection.count >= 2)
                return 1;
        }
        gOv002_Duel.dialogResult = 1;
        gOv002_Selection.phase -= 2;
        return 0;
    case 10:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            gOv002_Duel.dialogResult = 1;
        else {
            Ov002_AskYesNo(1);
        }
        gOv002_Selection.phase++;
        return 0;
    case 11:
        if (gOv002_Duel.dialogResult == 0)
            return -1;
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, 1, Ov002_FilterSummonTribute);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterSummonTribute));
        gOv002_Selection.phase++;
        return 0;
    case 12:
        if (Ov002_IsTargetPicked() != 0) {
            int player = gOv002_Duel.selectedPlayer;
            int slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_StartScreenCommand(0x28, player, slot,
                                gOv002_Duel.players[player & 1].slots[slot].card.index * 2 +
                                    gOv002_Duel.players[player & 1].slots[slot].card.player);
            gOv002_Selection.count = 1;
            gOv002_Selection.list[0] = (unsigned char)player | ((unsigned char)slot << 8);
            return 1;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Selection.phase = 10;
        return 0;
    }
    return -1;
}
