#include "request/request.h"
#include "list_owner.h"
extern int data_ov002_022cd744[];
extern int Ov002_IsTargetPicked(void);
extern u16 Ov002_GetTargetSlot(void *, int);
extern void func_ov002_021ae400(int, int);

struct Node794 {
    u16 f0;      /* +0x0 */
    u16 b0 : 1;  /* +0x2 */
    char _pad[8];
    u16 fc;      /* +0xc */
};

extern int Ov002_IsTargetStillThere(void *self, int a, int *b);
extern int func_ov002_0225764c(void *a, int b, int c);
extern int Ov002_ReturnSlotToHand(void *a, int b, int c);
extern int Ov002_FindInHand(int a, int b);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ff46c(void *self, int arg1);
extern int func_ov002_022107b4(int a, int b, int c);
extern void func_ov002_022592ec(int arg0);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);

int Ov002_ResolveBeastSoulSwap(struct Node794 *self, int arg1) {
    int bit, field;

    switch (data_ov002_022ce288.result) {
    case 0x80:
        if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
            goto case80_fail;

        {
            int v = Ov002_GetTargetSlot(self, 0);
            bit = (u8)v;
            field = (u8)((u16)v >> 8);
        }

        if (func_ov002_0225764c(self, bit, field) == 0)
            goto case80_fail;

        {
            Ov002CardWord *slot = &data_ov002_022cf16c.players[bit & 1].slots[field].card;
            data_ov002_022ce288.target = slot->index * 2 + slot->player;
        }

        Ov002_ReturnSlotToHand(self, bit, field);
        return 0x7f;

    case80_fail:
        return 0;

    case 0x7f: {
        int r = Ov002_FindInHand(self->b0, data_ov002_022ce288.target);
        if (r < 0)
            return 0;
        self->fc = (u16)Card_GetLevel(data_ov002_022cf16c.records[data_ov002_022ce288.target].id);
        if (func_ov002_021ff46c(self, arg1) != 0)
            return 0x7d;
        return 0;
    }

    case 0x7d:
        if (data_ov002_022cd744[self->b0] == 1) {
            Ov002_AiPickTarget(self->b0, self->f0, func_ov002_022107b4);
        } else {
            func_ov002_021ae400(self->b0, 0x11e);
            func_ov002_022592ec(pc_request_reference(func_ov002_022107b4));
        }
        return 0x7c;

    case 0x7c:
        if (Ov002_IsTargetPicked() == 0)
            return 0x7d;
        func_ov002_0227adb8(self->b0,
            &data_ov002_022cf16c.players[self->b0 & 1].hand[data_ov002_022cf16c.selectedIndex],
            1, self->f0 << 16);
        return 0;

    case 0x7e:
    default:
        return 0;
    }
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveBeastSoulSwap)
