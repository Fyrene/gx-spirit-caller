#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int, int);
extern int Ov002_SendSlotToGraveByCardId(int, int, int, unsigned short);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind7LocalSelection(int);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_ChooseSummonTributes(void);
extern int Ov002_FilterPairedSummonMaterial(int, int, int);
int Ov002_SendPairedSummonMaterials(void) {
    if (!gOv002_Selection.flag1)
        return Ov002_ChooseSummonTributes();
    switch (gOv002_Selection.phase) {
    case 0:
        gOv002_Selection.count = 0;
        Ov002_ShowPrompt(gOv002_Selection.player, 0x3a);
        /* fall through */
    case 2:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterPairedSummonMaterial);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterPairedSummonMaterial));
        gOv002_Selection.phase++;
        return 0;
    case 1:
    case 3:
        if (!Ov002_IsTargetPicked())
            return -1;
        gOv002_Selection.list[gOv002_Selection.count++] =
            (u8)gOv002_Duel.selectedPlayer |
            ((u8)(gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex) << 8);
        gOv002_Selection.phase++;
        return 0;
    case 4:
        Ov002_BeginEventGroup();
        Ov002_SendSlotToGraveByCardId((u8)gOv002_Selection.list[0],
                                      (u8)(gOv002_Selection.list[0] >> 8), 0, 0);
        Ov002_SendSlotToGraveByCardId((u8)gOv002_Selection.list[1],
                                      (u8)(gOv002_Selection.list[1] >> 8), 0, 0);
        Ov002_EndEventGroup();
        gOv002_Selection.count = 0;
        gOv002_Selection.phase++;
        return 0;
    case 5:
        return 1;
    }
    return 0;
}
