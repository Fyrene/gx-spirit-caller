#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

#include "trial/fusion.h"
#include "list_owner.h"

_Static_assert(offsetof(LegacyEvents, list_start) == 0x494 &&
               offsetof(LegacyEvents, list_ring) == 0x498 &&
               offsetof(PcFusionWork, count) == 8 && offsetof(PcFusionWork, selected) == 16,
               "EUR material selection fields");
extern int gOv002_PlayerTypes[];

extern int Card_IsInNeosGroup(int id);
extern void Ov002_ShowPrompt(int a, int b);
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern int Ov002_ReturnSlotToDeckByCardId(int p, int slot, int q, u16 val);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterExtraDeckSummonMaterial(int a, int b, int c);
int Ov002_ChooseExtraDeckSummonMaterials(void) {
    int i, j, value, player, slot, card, packed;
    switch (gOv002_Selection.phase) {
    case 0:
        gOv002_Selection.part1 = 0;
        pc_fusion_work.count = 2;
        switch (gOv002_Selection.card) {
        case 0x15b1:
            gOv002_FusionMaterials[0] = 0x1580;
            gOv002_FusionMaterials[1] = 0x15b0;
            break;
        case 0x15b4:
            gOv002_FusionMaterials[0] = 0x1580;
            gOv002_FusionMaterials[1] = 0x15b0;
            gOv002_FusionMaterials[2] = 0x15b3;
            pc_fusion_work.count = 3;
            break;
        case 0x15f9:
            gOv002_FusionMaterials[0] = 0x1580;
            gOv002_FusionMaterials[1] = 0x15b3;
            break;
        case 0x15fa:
            gOv002_FusionMaterials[0] = 0x15b0;
            gOv002_FusionMaterials[1] = 0x15b3;
            break;
        case 0x1953:
            gOv002_FusionMaterials[0] = 0x1947;
            gOv002_FusionMaterials[1] = 0x194b;
            break;
        case 0x1954:
            gOv002_FusionMaterials[0] = 0x1953;
            gOv002_FusionMaterials[1] = 0x15b4;
            break;
        case 0x1a6d:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a74;
            break;
        case 0x1a6e:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a70;
            break;
        case 0x1a6f:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a75;
            break;
        case 0x1b4c:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a73;
            break;
        case 0x1b4d:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a71;
            break;
        case 0x1b4e:
            gOv002_FusionMaterials[0] = 0x19fd;
            gOv002_FusionMaterials[1] = 0x1a72;
            break;
        }
        pc_fusion_work.selected = 0;
        if (Card_IsInNeosGroup(gOv002_Selection.card))
            Ov002_ShowPrompt(gOv002_Selection.player, 0x4c);
        else
            Ov002_ShowPrompt(gOv002_Selection.player, 0x46);
        gOv002_Selection.phase++;
        return 0;
    case 1:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterExtraDeckSummonMaterial);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterExtraDeckSummonMaterial));
        gOv002_Selection.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = gOv002_Duel.selectedPlayer;
            slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            card = Ov002_GetSlotCardId(player, slot);
            value = gOv002_Duel.players[player & 1].slots[slot].card.index * 2 +
                    gOv002_Duel.players[player & 1].slots[slot].card.player;
            for (i = 0; i < pc_fusion_work.count; i++)
                if (card == gOv002_FusionMaterials[i])
                    gOv002_FusionMaterials[i] = 0;
            gOv002_Chain.list_ring[(gOv002_Chain.list_start +
                                             pc_fusion_work.selected) & 127] = value;
            pc_fusion_work.selected++;
            if (pc_fusion_work.selected < (u32)pc_fusion_work.count)
                gOv002_Selection.phase--;
            else
                gOv002_Selection.phase++;
            return 0;
        }
        gOv002_Selection.phase = 0;
        return 0;
    case 3:
        if (pc_fusion_work.selected == (u32)pc_fusion_work.count) {
            for (i = 0; i < pc_fusion_work.count - 1; i++) {
                packed =
                    Ov002_FindCard(gOv002_Chain.list_ring[(gOv002_Chain.list_start + i) & 127]);
                for (j = 1; j < pc_fusion_work.count; j++) {
                    value = Ov002_FindCard(
                        gOv002_Chain.list_ring[(gOv002_Chain.list_start + j) & 127]);
                    if ((u32)((u16)packed >> 8 & 255) > (u32)((u16)value >> 8 & 255)) {
                        u16 temp;
                        packed = value;
                        temp = gOv002_Chain.list_ring[(gOv002_Chain.list_start + i) & 127];
                        gOv002_Chain.list_ring[(gOv002_Chain.list_start + i) & 127] =
                            gOv002_Chain.list_ring[(gOv002_Chain.list_start + j) & 127];
                        gOv002_Chain.list_ring[(gOv002_Chain.list_start + j) & 127] = temp;
                    }
                }
            }
        }
        pc_fusion_work.selected--;
        value = Ov002_FindCard(
            gOv002_Chain.list_ring[(gOv002_Chain.list_start + pc_fusion_work.selected) & 127]);
        slot = ((u16)value >> 8 & 255) + (u16)((u32)value >> 16);
        if (slot <= 10) {
            if (Card_IsInNeosGroup(gOv002_Selection.card)) {
                player = gOv002_Selection.player;
                gOv002_Selection.part1 |=
                    1 << gOv002_Duel.players[player & 1].slots[slot].card.player;
                Ov002_ReturnSlotToDeckByCardId(player, slot, 0, 0);
            } else
                Ov002_RemoveOwnSlotFromPlay(gOv002_Selection.player, slot, 0);
        }
        if (pc_fusion_work.selected == 0) {
            for (i = 0; i < 2; i++) {
                player = gOv002_Duel.turnPlayer ^ i;
                if ((gOv002_Selection.part1 >> player) & 1)
                    Ov002_QueueDeckShuffle(player);
            }
            gOv002_Selection.phase++;
        }
        return 0;
    }
    return 1;
}
