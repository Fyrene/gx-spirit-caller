typedef unsigned short u16;
typedef unsigned char u8;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 prefix[2]; u16 low:2; u16 blocked:1; u16 high:13; struct {u16 lo:8; u16 hi:8;} count; struct Slot slots[5]; u16 start; };
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CanRetargetEquip(int a,int b,int c,int d);
extern int Ov002_GetEquippedSlot(int player,int idx);
extern void Ov002_ChangeEquipTarget(u16 arg0,u16 arg1);
int Ov002_ResolveTailorOfTheFickle(struct Node *self) {
 int b,a;
 int x,y,z,w;
 if(self->blocked) return 0;
 if(Ov002_IsTargetStillThere(self,0,&a) && Ov002_IsTargetStillThere(self,1,&b)) {
  x=(u8)a; y=(u8)((u16)a>>8); z=(u8)b; w=(u8)((u16)b>>8);
  if(!Ov002_EffectStillFitsSlot(self,x,y)) return 0;
  if(!Ov002_CanRetargetEquip(x,y,z,w)) return 0;
  if(Ov002_GetEquippedSlot(x,y)==b) return 0;
  if(Ov002_GetEquippedSlot(x,y)!=0xffff) Ov002_ChangeEquipTarget((u16)a,(u16)b);
 }
 return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTailorOfTheFickle)
