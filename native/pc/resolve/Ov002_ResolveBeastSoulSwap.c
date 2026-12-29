#include "request/request.h"
#include "list_owner.h"
extern int gOv002_PlayerTypes[];
extern int Ov002_IsTargetPicked(void);
extern u16 Ov002_GetTargetSlot(void *, int);
extern void Ov002_ShowPrompt(int, int);

struct Node794 {
    u16 f0;      /* +0x0 */
    u16 b0 : 1;  /* +0x2 */
    char _pad[8];
    u16 fc;      /* +0xc */
};

extern int Ov002_IsTargetStillThere(void *self, int a, int *b);
extern int Ov002_EffectStillFitsSlot(void *a, int b, int c);
extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
extern int Ov002_FindInHand(int a, int b);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanActivateSummonFromHandList(void *self, int arg1);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);

int Ov002_ResolveBeastSoulSwap(struct Node794 *self, int arg1) {
    int bit, field;

    switch (gOv002_Chain.result) {
    case 0x80:
        if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
            goto case80_fail;

        {
            int v = Ov002_GetTargetSlot(self, 0);
            bit = (u8)v;
            field = (u8)((u16)v >> 8);
        }

        if (Ov002_EffectStillFitsSlot(self, bit, field) == 0)
            goto case80_fail;

        {
            Ov002CardWord *slot = &gOv002_Duel.players[bit & 1].slots[field].card;
            gOv002_Chain.target = slot->index * 2 + slot->player;
        }

        Ov002_ReturnSlotToHand(self, bit, field);
        return 0x7f;

    case80_fail:
        return 0;

    case 0x7f: {
        int r = Ov002_FindInHand(self->b0, gOv002_Chain.target);
        if (r < 0)
            return 0;
        self->fc = (u16)Card_GetLevel(gOv002_Duel.records[gOv002_Chain.target].id);
        if (Ov002_CanActivateSummonFromHandList(self, arg1) != 0)
            return 0x7d;
        return 0;
    }

    case 0x7d:
        if (gOv002_PlayerTypes[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0, self->f0, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(self->b0, 0x11e);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        }
        return 0x7c;

    case 0x7c:
        if (Ov002_IsTargetPicked() == 0)
            return 0x7d;
        Ov002_StartSpecialSummonAskPosition(self->b0,
            &gOv002_Duel.players[self->b0 & 1].hand[gOv002_Duel.selectedIndex],
            1, self->f0 << 16);
        return 0;

    case 0x7e:
    default:
        return 0;
    }
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveBeastSoulSwap)
