typedef unsigned short u16;
struct Node0223def4 {
 u16 kind;
 u16 owner:1; u16 rest2:15;
 u16 pad4;
 u16 low6:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State gOv002_Chain;
extern int Ov002_FindInGrave(int player, int id);
extern void *Ov002_GetCardWordByCopy(int);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
#include "adapter.h"
int Ov002_ResolveReviveCompleteMaterialGroup(struct Node0223def4 *self) {
 int n;

 switch (self->kind) {
 case 0x138a: n=3; break;
 case 0x156a: n=2; break;
 case 0x18a4: n=3; break;
    default: pc_bad_effect_id(__func__, self->kind);
 }
 switch (gOv002_Chain.state) {
 case 0x80:
  if (Ov002_CountFreeMonsterZones(self->owner)<n) return 0;
  if (Ov002_CanSpecialSummon(self->owner)==0) return 0;
  for(n=0;n<self->count;n++) {
   int slot=Ov002_GetTargetCopy(self,n);
   int index=Ov002_FindInGrave(self->owner,slot);
   if(index<0) return 0;
   if(Ov002_CanSpecialSummonFromGrave(self->owner,self->owner,index)==0) return 0;
  }
  gOv002_Chain.index=0;
  Ov002_BeginEventGroup();
  return 0x7f;
 case 0x7f:
  {
   int slot = Ov002_GetTargetCopy(self, gOv002_Chain.index);
   void *card = Ov002_GetCardWordByCopy(slot);
   Ov002_StartSpecialSummonAskPosition(self->owner, card, 1, self->kind << 16);
  }
  gOv002_Chain.index++;
  return gOv002_Chain.index<n ? 0x7f:0x7e;
 case 0x7e:
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}



#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReviveCompleteMaterialGroup)
