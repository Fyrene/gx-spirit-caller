struct RowFields { unsigned int id:13; unsigned int bit13:1; unsigned int pad:8; unsigned int fieldA:8; unsigned int pad2:2; };
struct Self { unsigned short f0; unsigned short b0:1; unsigned short p5:5; unsigned short pad1:10; unsigned short pad2:6; unsigned short nine:9; unsigned short pad3:1; unsigned short rest[3]; unsigned short mode; };
struct Card { unsigned int id:13; unsigned int side:1; unsigned int rest:18; };
struct State { char pad[0x5a8]; int mode; int slot; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_ResolveApplySelfSlotEffect(void *self);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveMarkSelfDestroyOrSummon(struct Self *self) {
    switch (self->mode) {
    case 1: return Ov002_ResolveApplySelfSlotEffect(self);
    case 2: Ov002_TryDestroyFirstTarget(self); return 0;
    case 3:
        switch (gOv002_Chain.mode) {
        case 0x80: {
            char *rowBase = gOv002_Duel + (self->b0 & 1) * 0x868 + 0x30;
            struct RowFields *row = (struct RowFields *)(rowBase + self->p5 * 20);

            if (self->nine != row->fieldA * 2 + row->bit13) return 0;
            if (*(unsigned short *)(gOv002_Duel_SlotActive + (self->b0 & 1) * 0x868 + self->p5 * 20) == 0) return 0;
            if (Ov002_CountFreeMonsterZones(self->b0) == 0) return 0;
            if (Ov002_CanSpecialSummon(self->b0) == 0) return 0;
            if (Ov002_IsSummonTypeAndAttributeAllowed(self->b0, 0x19ed) == 0) return 0;

            {
            struct Card card = {0};
            card.id = 0x19ed;
            card.side = self->b0;
            gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->b0);
            Ov002_StartSpecialSummonAskPosition(self->b0, &card, 1, (self->f0 << 16) | 1);
            return 0x7f;
            }
        }
        case 0x7f:
            Ov002_QueueAddSlotEffect(self->b0, self->p5, (unsigned short)((unsigned char)self->b0 | ((unsigned char)gOv002_Chain.slot << 8)), 6, 0);
            break;
        }
        return 0;
    }
    return 0;
}






#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMarkSelfDestroyOrSummon)
