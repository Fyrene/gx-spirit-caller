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
extern int data_ov002_022cd744[];

extern int func_0202ed04(int id);
extern void func_ov002_021ae400(int a, int b);
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_GetSlotCardId(int a, int b);
extern int func_ov002_021de5d4(int a, int b, int c);
extern int func_ov002_021dea48(int p, int slot, int q, u16 val);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02274ae0(int a, int b, int c);
int func_ov002_02274bc0(void) {
    int i, j, value, player, slot, card, packed;
    switch (data_ov002_022cd300.phase) {
    case 0:
        data_ov002_022cd300.part1 = 0;
        pc_fusion_work.count = 2;
        switch (data_ov002_022cd300.card) {
        case 0x15b1:
            data_ov002_022ce93c[0] = 0x1580;
            data_ov002_022ce93c[1] = 0x15b0;
            break;
        case 0x15b4:
            data_ov002_022ce93c[0] = 0x1580;
            data_ov002_022ce93c[1] = 0x15b0;
            data_ov002_022ce93c[2] = 0x15b3;
            pc_fusion_work.count = 3;
            break;
        case 0x15f9:
            data_ov002_022ce93c[0] = 0x1580;
            data_ov002_022ce93c[1] = 0x15b3;
            break;
        case 0x15fa:
            data_ov002_022ce93c[0] = 0x15b0;
            data_ov002_022ce93c[1] = 0x15b3;
            break;
        case 0x1953:
            data_ov002_022ce93c[0] = 0x1947;
            data_ov002_022ce93c[1] = 0x194b;
            break;
        case 0x1954:
            data_ov002_022ce93c[0] = 0x1953;
            data_ov002_022ce93c[1] = 0x15b4;
            break;
        case 0x1a6d:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a74;
            break;
        case 0x1a6e:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a70;
            break;
        case 0x1a6f:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a75;
            break;
        case 0x1b4c:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a73;
            break;
        case 0x1b4d:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a71;
            break;
        case 0x1b4e:
            data_ov002_022ce93c[0] = 0x19fd;
            data_ov002_022ce93c[1] = 0x1a72;
            break;
        }
        pc_fusion_work.selected = 0;
        if (func_0202ed04(data_ov002_022cd300.card))
            func_ov002_021ae400(data_ov002_022cd300.player, 0x4c);
        else
            func_ov002_021ae400(data_ov002_022cd300.player, 0x46);
        data_ov002_022cd300.phase++;
        return 0;
    case 1:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_02274ae0);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_02274ae0));
        data_ov002_022cd300.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = data_ov002_022cf16c.selectedPlayer;
            slot = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            card = Ov002_GetSlotCardId(player, slot);
            value = data_ov002_022cf16c.players[player & 1].slots[slot].card.index * 2 +
                    data_ov002_022cf16c.players[player & 1].slots[slot].card.player;
            for (i = 0; i < pc_fusion_work.count; i++)
                if (card == data_ov002_022ce93c[i])
                    data_ov002_022ce93c[i] = 0;
            data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start +
                                             pc_fusion_work.selected) & 127] = value;
            pc_fusion_work.selected++;
            if (pc_fusion_work.selected < (u32)pc_fusion_work.count)
                data_ov002_022cd300.phase--;
            else
                data_ov002_022cd300.phase++;
            return 0;
        }
        data_ov002_022cd300.phase = 0;
        return 0;
    case 3:
        if (pc_fusion_work.selected == (u32)pc_fusion_work.count) {
            for (i = 0; i < pc_fusion_work.count - 1; i++) {
                packed =
                    Ov002_FindCard(data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + i) & 127]);
                for (j = 1; j < pc_fusion_work.count; j++) {
                    value = Ov002_FindCard(
                        data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + j) & 127]);
                    if ((u32)((u16)packed >> 8 & 255) > (u32)((u16)value >> 8 & 255)) {
                        u16 temp;
                        packed = value;
                        temp = data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + i) & 127];
                        data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + i) & 127] =
                            data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + j) & 127];
                        data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + j) & 127] = temp;
                    }
                }
            }
        }
        pc_fusion_work.selected--;
        value = Ov002_FindCard(
            data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start + pc_fusion_work.selected) & 127]);
        slot = ((u16)value >> 8 & 255) + (u16)((u32)value >> 16);
        if (slot <= 10) {
            if (func_0202ed04(data_ov002_022cd300.card)) {
                player = data_ov002_022cd300.player;
                data_ov002_022cd300.part1 |=
                    1 << data_ov002_022cf16c.players[player & 1].slots[slot].card.player;
                func_ov002_021dea48(player, slot, 0, 0);
            } else
                func_ov002_021de5d4(data_ov002_022cd300.player, slot, 0);
        }
        if (pc_fusion_work.selected == 0) {
            for (i = 0; i < 2; i++) {
                player = data_ov002_022cf16c.turnPlayer ^ i;
                if ((data_ov002_022cd300.part1 >> player) & 1)
                    Ov002_QueueDeckShuffle(player);
            }
            data_ov002_022cd300.phase++;
        }
        return 0;
    }
    return 1;
}
