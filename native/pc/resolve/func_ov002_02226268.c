#include "game/ov002_duel.h"

struct Input { u16 code; u16 side:1; u16 kind:5; u16 pad:10; u16 skip:6; u16 number:9; u16 rest:1; };
struct State { char pad[0x5a8]; int state; int count; };
struct node; struct Node;
extern struct State gOv002_Chain;

extern int gOv002_DuelInfo[];
extern void Ov002_AddToDuelRecord(int,int);
extern int Ov002_FindFreeMonsterZone(int);
extern int Ov002_FindFreeSpellZone(int);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueLinkSlots(int, u16, u16, int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern int Ov002_MoveSlotByEffect(void *, int, int, int, int);
extern int Ov002_MeetsEquipRules(struct Input *,int,int);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_IsTargetStillThere(struct Node *,int,int *);
extern void Ov002_StartSpecialSummon(int,Ov002CardWord *,int,int,unsigned);
int Ov002_ResolveUnionEquipOrSummon(struct Input *self, int unused1) {
    (void)unused1;
    switch (gOv002_Chain.state) {
    case 0x80: {
        unsigned kind = self->kind; unsigned side = self->side;
        int number = self->number;
        Ov002Slot *row = gOv002_Duel.players[side & 1].slots;
        if (number != row[kind].card.index * 2 + row[kind].card.player) return 0;
        if (kind <= 4) {
            if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
                int pair = Ov002_GetTargetSlot((struct node *)self,0);
                int low = (u8)pair;
                int high = (u8)((u16)pair >> 8);
                gOv002_Chain.count = Ov002_FindFreeSpellZone(self->side);
                if (Ov002_MeetsEquipRules(self,low,high) == 1 && gOv002_Chain.count >= 0) {
                    Ov002_MoveSlotByEffect(self, self->side, self->kind, self->side, gOv002_Chain.count);
                    Ov002_QueueLinkSlots(self->side,(u16)((u8)self->side | ((u8)gOv002_Chain.count << 8)),(u16)((u8)low | ((u8)high << 8)),11);
                    return 0x7f;
                }
            }
        } else {
            gOv002_Chain.count = Ov002_FindFreeMonsterZone(side);
            if (Ov002_CanSpecialSummon(self->side)) {
                if (gOv002_Chain.count >= 0) {
                    Ov002_StartSpecialSummon(self->side,&gOv002_Duel.players[self->side & 1].slots[self->kind].card,1,0,0);
                } else {
                    Ov002_DestroySlotByCardId(self->side,self->kind,0,0);
                }
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        Ov002_QueueAddSlotEffect(self->side,gOv002_Chain.count,0xfb6,2,0);
        if (self->code != gOv002_Duel.records[self->number].id) {
            Ov002_DestroySlotByCardId(self->side,gOv002_Chain.count,0,0);
        }
        if (self->side == gOv002_DuelInfo[1]) {
            if (gOv002_Chain.count >= 5) Ov002_AddToDuelRecord(0x30,1);
            Ov002_AddToDuelRecord(0x31,1);
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveUnionEquipOrSummon)
