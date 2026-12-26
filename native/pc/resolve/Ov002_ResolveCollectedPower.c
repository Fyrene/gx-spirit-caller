#include "game/ov002_duel.h"

struct Node; struct node;
#include "adapter.h"
struct Self {
    u16 id;
    u16 side:1, slot:5, rest2:10;
    u16 a:2, blocked:1, rest4:13;
    u16 f6, f8, masks[2];
};
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;

extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern u16 Ov002_GetTargetSlot(struct node *self,int idx);
extern int Ov002_IsEquipCardAt(int side,int slot,int id);
extern int func_ov002_021b34f4(int row_sel,int col_idx,int lo_want,int hi_want);
extern int func_ov002_021b3ac0(int a,int b,int c,int d);
extern void Ov002_ChangeEquipTarget(int arg0,int arg1);
extern int Ov002_DestroySlots(void *a,int b);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
int Ov002_ResolveCollectedPower(struct Self *self,struct Self *other) {
 int pair,lo,hi,i,side,j;
 if(self->blocked) return 0;
 if(Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
  pair=Ov002_GetTargetSlot((struct node *)self,0);
  lo=pair&0xff;
  hi=((int)(u16)pair>>8)&0xff;
  switch(data_ov002_022ce288.state) {
  case 0x80:
   self->masks[0] = self->masks[1] = 0;
   func_ov002_021e2b3c();
   return 0x7f;
  case 0x7f:
   for(i=0;i<2;i++) {
    side=data_ov002_022cf16c.turnPlayer^i;
    for(j=5;j<10;j++) {
     if(data_ov002_022cf16c.players[side&1].slots[j].card.id && Ov002_IsEquipCardAt(side,j,data_ov002_022cf16c.players[side&1].slots[j].card.id) && !func_ov002_021b34f4(lo,hi,side,j)) {
      if(func_ov002_021b3ac0(side,j,lo,hi)) {
       unsigned flags=data_ov002_022cf16c.players[side&1].slots[j].flags;
       if(((flags>>1)|(flags>>2))&1) {
        if (!other) pc_missing_link(__func__);
        if(side==other->side && j==other->slot) other->f8=self->f8;
       } else {
        Ov002_ChangeEquipTarget((u16)((u8)side|((u8)j<<8)),pair & 0xffff);
        return 0x7f;
       }
      } else self->masks[side] |= 1u << j;
     }
    }
   }
   return 0x7e;
  case 0x7e:
   Ov002_DestroySlots(self, self->masks[0] | ((u32)self->masks[1] << 16));
   func_ov002_021e2c5c();
   return 0;
  }
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveCollectedPower, 0)
