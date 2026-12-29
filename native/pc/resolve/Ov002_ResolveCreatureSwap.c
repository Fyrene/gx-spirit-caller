#include "game/ov002_duel.h"

typedef struct {
 u16 f0;
 u16 flag0:1; u16 field:5; u16 :10;
} Card021c1e44;
struct State { char pad[0x5a8]; int mode, first, second; };
extern struct State gOv002_Chain;

extern int Ov002_CanActivateEffect(void *p, void *q);
extern void Ov002_RequestChooseEffectTarget(int arg0, int arg1, int arg2);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int a, int b, int c);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueSwapSlots(int a, u16 b, u16 c);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveCreatureSwap(Card021c1e44 *self, void *q) {
 switch (gOv002_Chain.mode) {
 case 0x80:
  return Ov002_CanActivateEffect(self,q) ? 0x7f : 0;
 case 0x7f:
  Ov002_RequestChooseEffectTarget(self->flag0,self->f0,self->flag0);
  return 0x7e;
 case 0x7e:
  gOv002_Chain.first = (gOv002_Duel.replyValues[0] >> 8) & 0xff;
  Ov002_RequestChooseEffectTarget(1-self->flag0,self->f0,self->flag0);
  return 0x7d;
 case 0x7d:
  gOv002_Chain.second = (gOv002_Duel.replyValues[0] >> 8) & 0xff;
  return 0x7c;
 case 0x7c:
  if (Ov002_IsSlotUnaffectedByEffect(self,self->flag0,gOv002_Chain.first)) return 0;
  if (!Ov002_CanChangeControl(self->flag0,gOv002_Chain.first,self->f0)) return 0;
  if (Ov002_IsSlotUnaffectedByEffect(self,1-self->flag0,gOv002_Chain.second)) return 0;
  if (!Ov002_CanChangeControl(1-self->flag0,gOv002_Chain.second,self->f0)) return 0;
  Ov002_QueueAddSlotEffect(self->flag0,gOv002_Chain.first,self->f0,5,(u16)(1-self->flag0));
  Ov002_QueueAddSlotEffect(1-self->flag0,gOv002_Chain.second,self->f0,5,self->flag0);
  Ov002_QueueSwapSlots(self->flag0,(u16)((u8)self->flag0 | ((u8)gOv002_Chain.first << 8)),(u16)((u8)(1-self->flag0) | ((u8)gOv002_Chain.second << 8)));
  return 0x7b;
 case 0x7b:
  Ov002_QueueSetSlotFlag(self->flag0,gOv002_Chain.first,0x15,1);
  Ov002_QueueSetSlotFlag(1-self->flag0,gOv002_Chain.second,0x15,1);
  return 0;
 default: return 0;
 }
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveCreatureSwap, 0)
