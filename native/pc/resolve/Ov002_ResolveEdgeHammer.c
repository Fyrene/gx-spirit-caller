#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
/* Ov002_ResolveEdgeHammer: same df38/de94/764c/e2b3c/de4d8/e2c5c gate chain as
 * Ov002_ResolveStampingDestruction, but on success looks up a slot's id (table indexed
 * by byte0&1, byte1) and classifies it via Card_GetAttack before posting
 * Ov002_DealEffectDamage(self, 1-self->player, classified). */
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *self, int a, int *b);
extern int Ov002_TryDestroySlot(Ov002Effect *self, int a, int b);
extern int Ov002_DealEffectDamage(Ov002Effect *self, int a, int b);
extern int Card_GetAttack(int id);

int Ov002_ResolveEdgeHammer(Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((void *)self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(self, byte0, byte1) != 0) {
                Ov002CardWord *slot = (Ov002CardWord *)((char *)gOv002_Duel
                    + (byte0 & 1) * 0x868 + byte1 * 0x14 + 0x30);
                int classified = Card_GetAttack(slot->id);
                Ov002_DealEffectDamage(self, 1 - self->player, classified);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveEdgeHammer)
