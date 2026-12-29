#include "links/trigger_actions.h"
#include "adapter.h"

struct node;
/* EUR f8 is the target, f10 and f12 are the two destruction masks.
 * The resolver tests bit 2 at offset 4, not the low blocked bit. */
_Static_assert(offsetof(PcTrigger, target_slots) == 8, "EUR equip target");
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern u16 Ov002_GetTargetSlot(struct node *self,int idx);
extern int Ov002_IsEquipCardAt(int side,int slot,int id);
extern int Ov002_GetSlotLinkKind(int row_sel,int col_idx,int lo_want,int hi_want);
extern int Ov002_CanRetargetEquip(int a,int b,int c,int d);
extern void Ov002_ChangeEquipTarget(u16 arg0,u16 arg1);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveCollectedPower(PcTrigger *self,PcTrigger *other) {
 int pair,lo,hi,i,side,j;
 if(self->flag2) return 0;
 if(Ov002_IsTargetStillThere(self,0,0)) {
  pair=Ov002_GetTargetSlot((struct node *)self,0);
  lo=pair&0xff;
  hi=((int)(u16)pair>>8)&0xff;
  switch(gOv002_Chain.state) {
  case 0x80:
   self->target_slots[1] = 0;
   self->target_slots[2] = 0;
   Ov002_BeginEventGroup();
   return 0x7f;
  case 0x7f:
   for(i=0;i<2;i++) {
    side=gOv002_Duel.turnPlayer^i;
    for(j=5;j<10;j++) {
     if(gOv002_Duel.players[side&1].slots[j].card.id && Ov002_IsEquipCardAt(side,j,gOv002_Duel.players[side&1].slots[j].card.id) && !Ov002_GetSlotLinkKind(lo,hi,side,j)) {
      if(Ov002_CanRetargetEquip(side,j,lo,hi)) {
       unsigned flags=gOv002_Duel.players[side&1].slots[j].flags;
       if(((flags>>1)|(flags>>2))&1) {
        /* A pending equip can only redirect its own preceding link.
         * At chain depth one there is no such target to update. */
        if(other && side==other->side && j==other->slot)
         other->target_slots[0]=self->target_slots[0];
       } else {
        Ov002_ChangeEquipTarget((u16)((u8)side|((u8)j<<8)),pair & 0xffff);
        return 0x7f;
       }
      } else self->target_slots[1 + side] |= 1u << j;
     }
    }
   }
   return 0x7e;
  case 0x7e:
   Ov002_DestroySlots(self, self->target_slots[1] | ((u32)self->target_slots[2] << 16));
   Ov002_EndEventGroup();
   return 0;
  }
 }
 return 0;
}

GX_RECORDS(Ov002_ResolveCollectedPower, 0)
