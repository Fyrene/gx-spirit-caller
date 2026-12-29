#include "request/request.h"

struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; int selected; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_RunCanActivateTest(void *arg0, void *arg1);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_QueueRemoveSlotEffectForCopy(int arg0, int arg1, int arg2);
extern void Ov002_QueueAddSlotEffectForCopy(int arg0, int arg1, int arg2, unsigned short arg3);
int Ov002_ResolveLevelConversionLab(struct Self *self, void *arg1) {
    int selected, mode, value;
    Ov002CardWord *slot;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
        if (gOv002_PlayerTypes[self->side] == 1) {
            Ov002_AiPickTarget(self->side, self->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->side, 0x49);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        selected = gOv002_Duel.selectedIndex;
        gOv002_Chain.selected = selected;
        slot = &gOv002_Duel.players[self->side & 1].hand[selected];
        Ov002_QueueShowHandCard(self->side, slot->index * 2 + slot->player);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(self->side, self->index);
        return 0x7d;
    case 0x7d:
        mode = gOv002_Duel.replyValues[0];
        if (mode == 1) {
            Ov002_SendHandCardToGrave(self->side, &gOv002_Duel.players[self->side & 1].hand[gOv002_Chain.selected], 0);
        } else {
            slot = &gOv002_Duel.players[self->side & 1].hand[gOv002_Chain.selected];
            value = slot->index * 2 + slot->player;
            Ov002_QueueRemoveSlotEffectForCopy(value, self->id, 1);
            Ov002_QueueAddSlotEffectForCopy(value, self->id, 1, (u16)mode);
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveLevelConversionLab, 0)
