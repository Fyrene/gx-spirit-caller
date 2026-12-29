typedef unsigned short u16;
struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 pad4;
 u16 pad6;
 u16 pad8;
 u16 fa;
};
struct Self { u16 code; struct { u16 side:1; u16 rest:15; } flags; };
struct S0223f684 { u16 f0; u16 bit0:1; u16 b1_13:13; u16 bit14:1; u16 b15:1; };
struct G { char pad[0x5b8]; int state; };
extern struct G gOv002_Chain;
struct Battle { int player; int other; };
extern struct Battle gOv002_Battle;
extern int gOv002_PlayerTypes[];
extern struct { char pad[0xd44]; int v; } data_ov002_022d016c;
extern int Ov002_AskYesNo(int x);
extern int Ov002_CanActivateRedirectAttackOrEffect(struct node *self, struct node *other);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_ChooseReplacementEffectTarget(void *self, void *arg);
extern int Ov002_ChooseFieldTarget(struct S0223f684 *self, void *arg1);
int Ov002_ChooseShift(struct node *self, struct node *other) {
 int a, b;
 switch (gOv002_Chain.state) {
 case 0:
  a = Ov002_CanActivateRedirectAttackOrEffect(self, other) == 2;
  b = self->category == 0x12 && gOv002_Battle.player != self->owner && gOv002_Battle.other == self->owner && Ov002_CountFittingSlots(self) != 0;
  if (a && b) {
   gOv002_Chain.state = 10;
   return 0;
  }
  if (a) self->fa = 1; else self->fa = 2;
  break;
 case 10:
  if (gOv002_PlayerTypes[self->owner] == 1) data_ov002_022d016c.v = 2;
  else Ov002_AskYesNo(0x109);
  gOv002_Chain.state++;
  return 0;
 case 11:
  self->fa = data_ov002_022d016c.v + 1;
  gOv002_Chain.state = 0;
  break;
 }
 switch (self->fa) {
 case 1: return Ov002_ChooseReplacementEffectTarget(self, other);
 case 2: return Ov002_ChooseFieldTarget((struct S0223f684 *)self, other);
 }
 return 1;
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseShift, 0)
