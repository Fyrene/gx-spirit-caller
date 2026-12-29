#include "game/ov002_duel.h"

struct Event {
    u16 id;
    u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
    u16 pad:6; u16 value:9; u16 rest4:1;
};
struct Arg;
typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct Obj1074c;
struct Self0;
struct Self;
struct Self02221fc0;
struct F0222623c_Self;

extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
extern int Ov002_ResolveDestroyFittingSlots(void *);
extern int Ov002_ResolveLifePointChanges(Self02210104 *self, int unused1);
extern int Ov002_ResolveDrawCards(struct Obj1074c *);
extern int Ov002_ResolveApplyOwnPlayerEffectByTurn(struct Arg *);
extern int Ov002_ResolveApplyOpposingPlayerEffectByTurn(struct Self0 *self);
extern int Ov002_ResolveChangeFittingTargetPosition(struct Self *self);
extern int Ov002_ResolveSetTargetFaceDownDefence(struct Self02221fc0 *);
extern int Ov002_ResolveApplyEffectToOpponent(struct F0222623c_Self *self);
int Ov002_ResolveSpiritReturnOrEffect(struct Event *self, int arg) {
    if (self->mode == 1 && self->category == 5) {
        int side = self->owner;
        int slot = self->slot;
        Ov002Slot *card = &gOv002_Duel.players[side & 1].slots[slot];
        if (self->value != card->card.index * 2 + card->card.player) return 0;
        Ov002_ReturnSlotToHand(self, side, slot);
        return 0;
    }
    switch (self->id) {
    case 0x14fd: return Ov002_ResolveApplyOwnPlayerEffectByTurn((struct Arg *)self);
    case 0x14ff: return Ov002_ResolveApplyOpposingPlayerEffectByTurn((struct Self0 *)self);
    case 0x1501: return Ov002_ResolveDrawCards((struct Obj1074c *)self);
    case 0x1502: return Ov002_ResolveApplyOpposingPlayerEffectByTurn((struct Self0 *)self);
    case 0x1503: return Ov002_ResolveChangeFittingTargetPosition((struct Self *)self);
    case 0x1504: return Ov002_ResolveApplyEffectToOpponent((struct F0222623c_Self *)self);
    case 0x1506: return Ov002_ResolveLifePointChanges((Self02210104 *)self, arg);
    case 0x1526: return Ov002_ResolveDestroyFittingSlots(self);
    case 0x1694: return Ov002_ResolveSetTargetFaceDownDefence((struct Self02221fc0 *)self);
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSpiritReturnOrEffect)
