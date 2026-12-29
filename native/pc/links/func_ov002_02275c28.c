#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
/* Ov002_SendSpellTrapSummonMaterials: let the player pick two or three cards, one at a time, and then apply the effect
 * to all of them at once. The answer to each request is kept in the selection's list. */
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

#include "battle/move.h"
extern u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterSpellTrapSummonMaterial(int player, int arg1, int arg2);

int Ov002_SendSpellTrapSummonMaterials(void) {
    switch (gOv002_Selection.phase) {
    case 0:
        gOv002_Selection.count = 0;
        Ov002_ShowPrompt(gOv002_Selection.player, 0x3a);
        /* fall through */
    case 2:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterSpellTrapSummonMaterial);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterSpellTrapSummonMaterial));
        gOv002_Selection.phase = 1;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int limit;
            gOv002_Selection.list[gOv002_Selection.count++] =
                (u8)gOv002_Duel.selectedPlayer |
                ((u8)(gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex) << 8);
            switch (gOv002_Selection.card) {
            case 0x19c8:
                limit = 2;
                break;
            default:
                limit = 3;
                break;
            }
            if (gOv002_Selection.count >= limit) {
                gOv002_Selection.phase = 10;
                return 0;
            }
            gOv002_Selection.phase++;
            return 0;
        }
        return -1;
    case 10: {
        Card021c1e44 card = {0};
        int i;
        u32 mask = 0;
        card.flag0 = gOv002_Selection.player;
        for (i = 0; i < gOv002_Selection.count; i++) {
            u16 key = gOv002_Selection.list[i];
            mask |= 1u << ((u8)(key >> 8) + ((u8)key << 4));
        }
        Ov002_MoveSlotsByEffect(&card, mask, 14, 0);
        gOv002_Selection.count = 0;
        gOv002_Selection.phase++;
        return 0;
    }
    case 11:
        return 1;
    }
    return 0;
}
