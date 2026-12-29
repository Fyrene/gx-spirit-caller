#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 count : 8;
    u32 rest : 16;
};
extern struct Phase gOv002_Summon_Phase;

extern int gOv002_PlayerTypes[];
extern char *Card_GetTypeName(int idx);
extern char *Card_GetAttributeName(int idx);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern Ov002CardWord *Ov002_GetListCardByOrder(int id);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind9CardSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetSummonRemovalCountPerPass(int value);
extern int Ov002_FilterSummonRemovalMonster(int player, int a, int b);
int Ov002_RemoveSummonMaterials(void) {
    char out[256];
    char tmp[256];
    char *text;
    int amount;
    switch (gOv002_Selection.phase) {
    case 0:
        Ov002_BeginEventGroup();
        /* fall through */
    case 4:
        amount = Ov002_GetSummonRemovalCountPerPass(gOv002_Selection.card);
        switch (gOv002_Selection.card) {
        case 0x1466:
        case 0x18b4:
        case 0x19ca:
            text = Card_GetTypeName(Card_GetType(gOv002_Selection.card));
            break;
        case 0x16c9:
        case 0x16cb:
        case 0x16e4:
            text = Card_GetAttributeName(gOv002_Selection.part2 ? 2 : 1);
            break;
        default:
            text = Card_GetAttributeName(Card_GetAttribute(gOv002_Selection.card));
            break;
        }
        gOv002_Selection.part1 = amount;
        if (Ov002_SlotHasEffect(gOv002_Selection.player, 11, 0x14a0)) {
            if (amount >= 2) {
                pc_expand_text(tmp, DialogText_Get(0xd6), "%s", text);
                pc_request_number(out, tmp, amount);
            } else
                pc_expand_text(out, DialogText_Get(0xd8), "%s", text);
            gOv002_Selection.phase = 5;
        } else {
            if (amount >= 2) {
                pc_expand_text(tmp, DialogText_Get(0xd7), "%s", text);
                pc_request_number(out, tmp, amount);
            } else
                pc_expand_text(out, DialogText_Get(0xd9), "%s", text);
            gOv002_Selection.phase = 1;
        }
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 0)
            pc_request_text(gOv002_Selection.player, out);
        return 0;
    case 1:
        switch (gOv002_Selection.card) {
        case 0x18b4:
            Ov002_OpenCardList(gOv002_Selection.player, 0x47, gOv002_Selection.card,
                               gOv002_Selection.part2);
            break;
        default:
            Ov002_OpenCardList(gOv002_Selection.player,
                               (gOv002_Selection.part1 < 0x20 ? gOv002_Selection.part1 : 0x20) +
                                   6,
                               gOv002_Selection.card, gOv002_Selection.part2);
        }
        gOv002_Summon_Phase.phase++;
        gOv002_Selection.part1 = 0;
        return 0;
    case 2:
        gOv002_Summon_Phase.count++;
        if (gOv002_Duel.dialogResult >= gOv002_Selection.part1) {
            Ov002_QueueRemoveFromPlayByGraveCopy(gOv002_Selection.player,
                                                 Ov002_GetListCardByOrder(gOv002_Selection.part1), 0);
            return 0;
        } else
            gOv002_Summon_Phase.phase++;
        return 0;
    case 3:
        switch (gOv002_Selection.card) {
        case 0x16c9:
        case 0x16cb:
        case 0x16e4:
            if (gOv002_Selection.part2++ == 0) {
                gOv002_Selection.phase = 4;
                return 0;
            }
            break;
        case 0x18b4:
            gOv002_Selection.list[0] = gOv002_Duel.dialogResult;
            break;
        }
        Ov002_EndEventGroup();
        gOv002_Selection.count = 0;
        return 1;
    case 5:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterSummonRemovalMonster);
        else
            Ov002_StartKind9CardSelection(pc_request_reference(Ov002_FilterSummonRemovalMonster));
        gOv002_Summon_Phase.phase++;
        return 0;
    case 6:
        if (Ov002_IsTargetPicked()) {
            Ov002_RemoveOwnSlotFromPlay(gOv002_Duel.selectedPlayer,
                                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex,
                                0);
            gOv002_Summon_Phase.count--;
            if (gOv002_Selection.part1 == 0) {
                gOv002_Selection.phase = 3;
                return 0;
            }
        }
        gOv002_Summon_Phase.phase--;
        return 0;
    }
    return 0;
}
