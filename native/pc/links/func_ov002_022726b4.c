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

extern int Card_IsAncientGear(int x);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_FindCopyByCardId(int a, unsigned int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_TributeOwnSlot(int a, int b);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int a, int b, int c, int d);
extern int Ov002_FilterAncientGearCastle(int player, int a, int b);
extern int Ov002_ChooseSummonTributes(void);
int Ov002_OfferAncientGearCastle(void) {
    char message[256];
    int mask;
    switch (gOv002_Selection.phase) {
    case 0:
        mask = gOv002_Selection.mode ? 0x40 : 0x10;
        if ((mask & Ov002_GetNormalSummonOrSetMaskByMode(gOv002_Selection.player, gOv002_Selection.index, 2,
                                        gOv002_Selection.option)) > 0) {
            if ((mask & Ov002_GetNormalSummonOrSetMaskByMode(gOv002_Selection.player, gOv002_Selection.index, 0,
                                            gOv002_Selection.option)) > 0) {
                if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
                    gOv002_Duel.dialogResult = 1;
                else
                    Ov002_AskYesNoAboutCard(0xfa,
                                        Ov002_FindCopyByCardId(gOv002_Selection.player, 0x19b2));
            } else
                gOv002_Duel.dialogResult = 1;
        } else
            gOv002_Duel.dialogResult = 0;
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (!gOv002_Duel.dialogResult) {
            if (!gOv002_Selection.mode && Card_IsAncientGear(gOv002_Selection.card) &&
                Ov002_SlotHasEffectValue(gOv002_Selection.player, 11, 0x19ad,
                                         gOv002_Selection.index) &&
                Ov002_CountFreeMonsterZones(gOv002_Selection.player)) {
                gOv002_Selection.count = 0;
                return 1;
            }
            gOv002_Selection.phase = 0;
            break;
        }
        pc_expand_text(message, DialogText_Get(0x13), "%s", Card_GetName(0x19b2));
        pc_request_text(gOv002_Selection.player, message);
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, 1, Ov002_FilterAncientGearCastle);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterAncientGearCastle));
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2: {
        int player;
        int sum;
        Ov002Slot *slot;
        if (!Ov002_IsTargetPicked())
            return -1;
        player = gOv002_Duel.selectedPlayer;
        sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
        slot = gOv002_Duel.players[player & 1].slots;
        Ov002_QueueCardActivation(player, sum, slot[sum].card.index * 2 + slot[sum].card.player);
        Ov002_TributeOwnSlot(player, sum);
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 3:
        gOv002_Selection.count = 0;
        gOv002_Selection.savedCard = 0x19b2;
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
