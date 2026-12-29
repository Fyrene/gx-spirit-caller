#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 rest : 24;
};
extern struct Phase gOv002_Summon_Phase;
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequiredSummonMonster(int player, int a, int b);
int Ov002_PayElementalHeroNeoBubblemanCost(void) {
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterRequiredSummonMonster);
        else {
            Ov002_ShowPrompt(gOv002_Selection.player, 0x3a);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterRequiredSummonMonster));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int c, b, a, index;
        if (Ov002_IsTargetPicked() == 0)
            return -1;
        a = gOv002_Duel.selectedPlayer;
        b = gOv002_Duel.selectedArea;
        c = gOv002_Duel.selectedIndex;
        index = Ov002_FindInHandById(gOv002_Selection.player, 0x15a3);
        Ov002_BeginEventGroup();
        Ov002_SendSlotToGraveByCardId(a, b + c, 0, 0);
        Ov002_SendHandCardToGrave(
            gOv002_Selection.player,
            &gOv002_Duel.players[gOv002_Selection.player & 1].hand[index], 0);
        Ov002_EndEventGroup();
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 2:
        return 1;
    }
    return 0;
}
