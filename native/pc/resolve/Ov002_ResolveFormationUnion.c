#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; char pad[8]; u16 mode; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct State { char pad[0x5a8]; int state, slot, flag; };
struct Player { int pad, side; };
extern struct State gOv002_Chain;
extern struct Player gOv002_DuelInfo;

extern void Ov002_AddToDuelRecord(int self, int arg1);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueLinkSlots(int, unsigned short, unsigned short, int);
extern int Ov002_MoveSlotByEffect(void *arg0, int arg1, int arg2, int arg3,
			       int arg4);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_StartSpecialSummon(int a, Ov002CardWord *b, int c, int d, unsigned e);
int Ov002_ResolveFormationUnion(struct Self *self) {
    int pair, a, b, c, d;
    switch (gOv002_Chain.state) {
    case 0x80:
        switch (self->mode) {
        case 1:
        case 3:
            if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0 &&
                Ov002_IsTargetStillThere((struct Node *)self, 1, 0) != 0) {
                pair = Ov002_GetTargetSlot((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                pair = Ov002_GetTargetSlot((struct node *)self, 1);
                c = (u8)pair;
                d = ((int)(u16)pair >> 8) & 0xff;
                self->mode = 1;
                if (Ov002_EffectStillFitsSlot(self, a, b) == 0) return 0;
                self->mode = 3;
                if (Ov002_EffectStillFitsSlot(self, c, d) == 0) return 0;
                gOv002_Chain.flag = Ov002_SlotHasEffect(a, b, 0xfb6);
                gOv002_Chain.slot = Ov002_FindFreeSpellZone(self->side);
                if (gOv002_Chain.slot >= 0) {
                    Ov002_MoveSlotByEffect(self, a, b, a,
                                        gOv002_Chain.slot);
                    Ov002_QueueLinkSlots(self->side, (u16)((u8)a | ((u8)gOv002_Chain.slot << 8)), (u16)((u8)c | ((u8)d << 8)), 11);
                    if (self->side == gOv002_DuelInfo.side) Ov002_AddToDuelRecord(0x30, 1);
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
                pair = Ov002_GetTargetSlot((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                if (Ov002_EffectStillFitsSlot(self, a, b) != 0) {
                    gOv002_Chain.flag = Ov002_SlotHasEffect(a, b, 0xfb6);
                    gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->side);
                    if (gOv002_Chain.slot >= 0 && Ov002_CanSpecialSummon(self->side) != 0) {
                        Ov002_StartSpecialSummon(self->side, &gOv002_Duel.players[a & 1].slots[b].card, 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (gOv002_Chain.flag != 0) Ov002_QueueAddSlotEffect(self->side, gOv002_Chain.slot, 0xfb6, 2, 0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFormationUnion)
