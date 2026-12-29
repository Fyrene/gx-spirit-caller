#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; u16 pad4:6; u16 card:9; u16 pad5:1; u16 pad6; u16 masks[2]; u16 count; };
struct State { char pad[0x5a8]; int state; int remaining; };
extern struct State gOv002_Chain;

extern int Card_IsElementalHero(int id);
extern int Card_IsElementalOrDestinyHero(int);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_GetCopyEffectValue(int arg0, int arg1);
extern int Ov002_CountFaceUpSlotMatches(int self, int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetSlot(int arg0, int arg1);
extern unsigned Ov002_DestroySlots(void *, unsigned);
#include "dialog_text.h"
extern void pc_request_number(char out[256], const char *, int);
extern void pc_request_text(int, const char *);
extern void Ov002_ShowPrompt(int, int);
int Ov002_ResolveDestroyCountedTargets(struct Self *self) {
    char buffer[256];
    int count, mode, id;
    id = self->id;
    count = 0;
    mode = 1;
    int n;
    switch (id) {
    case 0x18e0: count = self->count; break;
    case 0x1a11: count = Ov002_CountFaceUpMonstersWhere(self->side, Card_IsElementalHero); break;
    case 0x1a28: count = Ov002_GetCopyEffectValue(self->card, id); mode = 0; break;
    case 0x1a9f:
        count = Ov002_CountFaceUpSlotMatches(0, id);
        count += Ov002_CountFaceUpSlotMatches(1, id);
        break;
    case 0x1a80: {
        n = Ov002_CountFaceUpMonstersWhere(self->side, Card_IsElementalOrDestinyHero);
        count = n;
        if (gOv002_Duel.players[self->side & 1].slots[self->index].card.index * 2 + gOv002_Duel.players[self->side & 1].slots[self->index].card.player == self->card) {
            if (gOv002_Duel.players[self->side & 1].slots[self->index].active) count--;
        }
        mode = 0;
        break;
    }
    }
    switch (gOv002_Chain.state) {
    case 0x80:
        self->masks[1] = 0;
        self->masks[0] = 0;
        if (count <= 0) return 0;
        gOv002_Chain.remaining = count;
        n = Ov002_CountFittingSlots(self);
        if (n == 0) return 0;
        if (mode && n < gOv002_Chain.remaining) return 0;
        if (mode) {
            pc_request_number(buffer, DialogText_Get(0x71), gOv002_Chain.remaining);
            pc_request_text(self->side, buffer);
        } else {
            Ov002_ShowPrompt(self->side, 0x119);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        Ov002_StartSlotSelection(self->side, self->id, Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            int side = gOv002_Duel.selectedPlayer;
            int bit = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            self->masks[side] |= 1 << bit;
            Ov002_QueueShowTargetSlot(side, bit);
            if (--gOv002_Chain.remaining) return 0x7f;
            return 0x7c;
        }
        if (!mode && count != gOv002_Chain.remaining) return 0x7c;
        return 0x7f;
    case 0x7c:
        Ov002_DestroySlots(self, self->masks[0] | self->masks[1] << 16);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyCountedTargets)
