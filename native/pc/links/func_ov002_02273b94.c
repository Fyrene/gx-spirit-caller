#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Cd318Local {
    unsigned int low_byte : 8;
};
extern struct Cd318Local gOv002_Summon_Phase;

extern int gOv002_PlayerTypes[];

extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_DiscardHandCardAsCost(int a, int b);
extern int Ov002_FilterTheTrickyDiscard(int player, int kind, int idx);
extern void Ov002_StartKind7LocalSelection(int reference);

int Ov002_PayTheTrickyCost(void) {
    unsigned int bit1 = gOv002_Selection.flag1;
    if (bit1 == 0)
        goto L_f4;
    {
        unsigned int low_byte = gOv002_Selection.phase;
        if (low_byte == 0)
            goto L_34;
        if (low_byte != 1)
            goto L_ec;
        goto L_a0;
    }

L_34: {
    u32 player = gOv002_Selection.player;
    int tableval = gOv002_PlayerTypes[player];
    if (tableval != 1)
        goto L_64;
    {
        Ov002_AiPickTarget((int)player, gOv002_Selection.card, Ov002_FilterTheTrickyDiscard);
    }
    goto L_74;
L_64:
    Ov002_ShowPrompt((int)player, 0xeb);
    Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterTheTrickyDiscard));
    /* fallthrough */
}
L_74:
    gOv002_Summon_Phase.low_byte = gOv002_Summon_Phase.low_byte + 1;
    return 0;

L_a0:
    if (Ov002_IsTargetPicked() == 0)
        goto L_c0;
    Ov002_DiscardHandCardAsCost(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedIndex);
    goto L_ec;
L_c0:
    gOv002_Summon_Phase.low_byte = gOv002_Summon_Phase.low_byte - 1;
    return 0;

L_ec:
    return 1;

L_f4:
    return Ov002_ChooseSummonTributes();
}
