#include "links/trigger_actions.h"
#include "effects/effects.h"

extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueLinkSlots(int, unsigned short, unsigned short, int);
int Ov002_ResolveEquipTargetToSelf(PcTrigger *self) {
    int packed;
    int player, idx, target, other;
    const Ov002Slot *source;
    if (self->flag2) return 0;
    if (Ov002_IsTargetStillThere(self, 0, &packed)) {
        player = (u8)packed;
        idx = (u8)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot(self, player, idx)) {
            target = Ov002_FindFreeSpellZone(self->side);
            source = &gOv002_Duel.players[self->side].slots[self->slot];
            if (source->card.id && source->active && target >= 0) {
                other = 1 - player;
                Ov002_MoveSlotByEffect(self, player, idx, other, target);
                if (self->id == 0x15d8) {
                    Ov002_QueueLinkSlots(self->side, (u16)((u8)self->side | ((u8)target << 8)), (u16)((u8)self->side | ((u8)self->slot << 8)), 10);
                } else {
                    Ov002_QueueSetSlotFlag(other, target, 9, 1);
                    Ov002_QueueLinkSlots(self->side, (u16)((u8)self->side | ((u8)target << 8)), (u16)((u8)self->side | ((u8)self->slot << 8)), 13);
                }
            } else {
                Ov002_SendSlotToGrave(self, player, idx);
            }
        }
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveEquipTargetToSelf)
