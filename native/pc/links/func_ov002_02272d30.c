#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase {
    unsigned int phase : 8;
    unsigned int rest : 24;
};
extern struct Phase gOv002_Summon_Phase;
extern int gOv002_PlayerTypes[];

extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterSpecialSummonTribute(int player, int a, int b);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_ChooseSpecialSummonTribute(void) {
    if (!gOv002_Selection.flag1)
        return Ov002_ChooseSummonTributes();
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterSpecialSummonTribute);
        else {
            Ov002_ShowPrompt(gOv002_Selection.player, 0x12);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterSpecialSummonTribute));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int player;
        int sum;
        Ov002Slot *slot;
        if (!Ov002_IsTargetPicked())
            return -1;
        player = gOv002_Duel.selectedPlayer;
        sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
        slot = gOv002_Duel.players[player & 1].slots;
        Ov002_StartScreenCommand(0x28, player, sum, slot[sum].card.index * 2 + slot[sum].card.player);
        gOv002_Selection.count = 1;
        gOv002_Selection.list[0] = (unsigned char)player | ((unsigned char)sum << 8);
        return 1;
    }
    }
    return 0;
}
