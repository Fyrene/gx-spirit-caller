#include "screen.h"
/* Ov002_CommandAttackMonster: handle the command that starts an attack: set up the battle and the effects that
 * wait for one. */
#include "game/ov002_battle.h"
#include "game/ov002_duel.h"

typedef struct { u16 flags, slot, targetSlot, target; char pad[0x804]; int active, phase; } State;
extern State gOv002_CommandQueue;
extern void Ov002_RemoveEffectsById(int idx, int val, int flag);
extern void Ov002_AppendSlotEffect(int a0, int a1, int a2, int a3, int a4);
extern int Ov002_CountSlotLinksById(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Card_GetFlipKind(int x);
extern void Ov002_SetPlayerFlag(int arg0, int arg1, int arg2);
extern void Ov002_SetDuelFlag(int bit, int set);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandAttackMonster(void) {
    int i;
    int player = (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0;
    int slot = gOv002_CommandQueue.slot;
    int targetSlot = gOv002_CommandQueue.targetSlot;
    int target = gOv002_CommandQueue.target;
    if (gOv002_CommandQueue.phase == 0) {
        int value = gOv002_Duel.players[player & 1].slots[slot].card.index * 2 + gOv002_Duel.players[player & 1].slots[slot].card.player;
        int tvalue = gOv002_Duel.players[target & 1].slots[targetSlot].card.index * 2 + gOv002_Duel.players[target & 1].slots[targetSlot].card.player;
        gOv002_Battle.direct = 0;
        gOv002_Battle.player = player;
        gOv002_Battle.other = target;
        gOv002_Battle.slot = slot;
        gOv002_Battle.otherSlot = targetSlot;
        gOv002_Battle.packed = value;
        gOv002_Battle.revealedId = 0;
        gOv002_Battle.sides[1 - player].packed = tvalue;
        Ov002_RemoveEffectsById(gOv002_Duel.players[player & 1].slots[11].chain, 0x1846, 1);
        if (gOv002_Duel.players[target & 1].slots[targetSlot].active == 0 && gOv002_Duel.players[target & 1].slots[targetSlot].value != 0) {
            if (Ov002_CountSlotLinksById(player, slot, 0x1846) != 0) Ov002_AppendSlotEffect(player, 11, 4, 0x1846, 0);
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x1433:
                if ((gOv002_Duel.players[player & 1].slots[slot].active & ~((gOv002_Duel.players[player & 1].slots[slot].flags >> 6) & 1) & ~(((gOv002_Duel.players[player & 1].slots[slot].flags >> 1) | (gOv002_Duel.players[player & 1].slots[slot].flags >> 2)) & 1)) && Card_GetFlipKind(gOv002_Duel.players[target & 1].slots[targetSlot].card.id) == 1)
                    Ov002_AppendSlotEffect(target, targetSlot, 3, 0x1433, 0);
                break;
            case 0x152d:
                if (player == target) break;
                /* fall through */
            case 0x178d:
                Ov002_AppendSlotEffect(player, 11, 4, 0x1846, 0);
                break;
            }
        }
        for (i = 0; i <= 4; i++) {
            if (i != slot && Ov002_GetSlotCardId(player, i) == 0x1a79) gOv002_Duel.players[player & 1].slots[i].counter = 0;
        }
        Ov002_SetPlayerFlag(player, 0x12, 1);
        Ov002_SetDuelFlag(1, 1);
        Ov002_StartScreenCommand(11, slot, target, targetSlot);
        gOv002_CommandQueue.phase++;
    }
    if (Ov002_IsScreenCommandBusy(11) == 0) gOv002_CommandQueue.active = 0;
}
