#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 rest : 24;
};
extern struct Phase gOv002_Summon_Phase;
extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterTributeForCard5097(int player, int a, int b);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_ChooseTributesForCard5097(void) {
    char text2[256], text[256];
    int a, b, c;
    Ov002Slot *entries;
    Ov002Slot *entry;
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterTributeForCard5097);
        else {
            pc_expand_text(text, DialogText_Get(0xda), "%s", Card_GetName(0x13e5));
            pc_expand_text(text2, text, "%s", Card_GetName(0x13e7));
            pc_request_text(gOv002_Selection.player, text2);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterTributeForCard5097));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0)
            return -1;
        a = gOv002_Duel.selectedPlayer;
        b = gOv002_Duel.selectedArea;
        c = gOv002_Duel.selectedIndex;
        entries = gOv002_Duel.players[a & 1].slots;
        b = b + c;
        entry = &entries[b];
        Ov002_StartScreenCommand(0x28, a, b, entry->card.index * 2 + entry->card.player);
        gOv002_Selection.count = 1;
        gOv002_Selection.list[0] = (unsigned char)a | ((unsigned char)b << 8);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterTributeForCard5097);
        else {
            Ov002_ShowPrompt(gOv002_Selection.player, 4);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterTributeForCard5097));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            a = gOv002_Duel.selectedPlayer;
            b = gOv002_Duel.selectedArea;
            c = gOv002_Duel.selectedIndex;
            entries = gOv002_Duel.players[a & 1].slots;
            b = b + c;
            entry = &entries[b];
            Ov002_StartScreenCommand(0x28, a, b, entry->card.index * 2 + entry->card.player);
            gOv002_Selection.count = 2;
            gOv002_Selection.list[1] = (unsigned char)a | ((unsigned char)b << 8);
            return 1;
        }
        gOv002_Selection.phase = 0;
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        return 0;
    }
    return 0;
}
