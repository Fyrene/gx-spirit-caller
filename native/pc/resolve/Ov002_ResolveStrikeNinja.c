#include "game/ov002_duel_bytes.h"
#include "../../../src/overlay002/ov002_core.h"

struct F2_518 {
    unsigned short bit0 : 1;   /* bit 0: player */
    unsigned short idx  : 5;   /* bits 1-5 */
    unsigned short mid  : 6;   /* bits 6-11 (unused) */
    unsigned short tag2 : 2;   /* bits 12-13 */
    unsigned short top  : 2;   /* bits 14-15 (unused) */
};

struct F4_518 {
    unsigned short pad6   : 6;   /* bits 0-5 */
    unsigned short field9 : 9;   /* bits 6-14 */
    unsigned short top    : 1;   /* bit 15 */
};

struct Node518 {
    u16 f0;             /* +0x0 */
    struct F2_518 f2;   /* +0x2 */
    struct F4_518 f4;   /* +0x4 */
};

struct Slot518 {
    unsigned int id     : 13;  /* bits 0-12 */
    unsigned int flag13 : 1;   /* bit 13 */
    unsigned int _pad   : 8;   /* bits 14-21 */
    unsigned int sub    : 8;   /* bits 22-29 */
    unsigned int _pad2  : 2;   /* bits 30-31 */
};

extern unsigned short gOv002_Duel_BattlePosition[];

extern int Ov002_RemoveSlotFromPlay(void *a, int b, int c, int d);
extern int Ov002_GetSlotController(int a, int b, int c);
extern void Ov002_AddPlayerEffect(int bit, int f0, int k, int fld);

int Ov002_ResolveStrikeNinja(struct Node518 *self) {
    struct Slot518 *slot;
    int playerOff, idx, field9, r;
    u16 v;

    if (self->f2.tag2 != 3)
        goto end;

    playerOff = (self->f2.bit0 & 1) * 0x868;
    idx = self->f2.idx;
    field9 = self->f4.field9;

    slot = (struct Slot518 *)((char *)gOv002_Duel + playerOff + 0x30 + idx * 20);

    if (field9 != slot->sub * 2 + slot->flag13)
        return 0;

    if (*(u16 *)((char *)gOv002_Duel_SlotActive + playerOff + idx * 20) == 0)
        return 0;

    if (Ov002_RemoveSlotFromPlay(self, self->f2.bit0, self->f2.idx, 0) == 0)
        goto end;

    v = *(u16 *)((char *)gOv002_Duel_BattlePosition + (self->f2.bit0 & 1) * 0x868 + self->f2.idx * 20);
    r = Ov002_GetSlotController(self->f2.bit0, self->f2.idx, 1);

    Ov002_AddPlayerEffect(self->f2.bit0, self->f0, 1,
                         (u16)((self->f4.field9 << 3) + (r << 2) + (v << 1) + 1));

end:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveStrikeNinja)
