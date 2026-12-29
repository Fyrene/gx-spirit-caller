#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Obj {
 u16 id;
 u16 side:1; u16 index:5; u16 rest:10;
 u16 pad4:2; u16 disabled:1; u16 flagged:1; u16 pad4a:2; u16 value:9; u16 pad4b:1;
 u16 pad6:8; u16 kind:8;
};
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;

extern char gOv002_Chain[];
extern unsigned int Card_GetIcon(int id);
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_CanSpecialSummonFromGrave(int a,int b,int c);
extern int Ov002_CanSpecialSummonFromRemoved(int a,int b,int c);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
/* The thunk takes only three inputs here and overwrites r3. */
extern void Ov002_QueueEquipLink(int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p,int unused1);
extern void Ov002_StartSpecialSummon(int a,Ov002CardWord *b,int c,int d,u32 e);
int Ov002_ResolveSummonAndLinkTarget(struct Obj *self,int unused1) {
 int side = self->side;
 int index = self->index;
 Ov002CardWord *rec = &gOv002_Duel.players[side & 1].slots[index].card;
 int key, mode, ok;
 u32 packed;
 int high, a;
 if (self->value != rec->index*2+rec->player) return 0;
 switch (*(int *)(gOv002_Chain+0x5a8)) {
 case 0x80:
  if (!self->disabled && Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self,unused1) && self->kind == 1) {
   key = Ov002_GetTargetCopy((void *)self,0);
   packed = Ov002_FindCard(key);
   a = (u8)packed;
   high = (u16)(packed >> 16);

   if (self->id != 0x1a36) ok = (u8)((u16)packed >> 8) == 14 && Ov002_CanSpecialSummonFromGrave(self->side,a,high);
   else ok = (u8)((u16)packed >> 8) == 15 && Ov002_CanSpecialSummonFromRemoved(self->side,a,high);
   if (ok) {
    mode = 2;
    Ov002_BeginEventGroup();
    switch (self->id) {
    case 0x1366: case 0x137d: case 0x15e6: case 0x1b65: mode = 0; break;
    case 0x17b7: mode = 1; break;
    }
    Ov002_StartSpecialSummon(self->side,Ov002_GetCardWordByCopy(key),1,mode,0);
    return 0x7f;
   }
  }
  if (Card_GetIcon(self->id) == 3) self->flagged = 1;
  return 0;
 case 0x7f:
  switch (self->id) {
  case 0x137d: case 0x17b7: case 0x1a36: case 0x1a9b: case 0x1b65:
   Ov002_QueueAddSlotEffect(self->side,gOv002_Selection.slot,(u16)((u8)self->side | ((u8)self->index << 8)),0x17,0);
   break;
  case 0x1366: case 0x15e6: case 0x1880: case 0x1881: case 0x19d7:
   Ov002_QueueEquipLink(self->side,(u16)((u8)self->side | ((u8)self->index << 8)),(u16)((u8)self->side | ((u8)gOv002_Selection.slot << 8)));
   break;
  }
  return 0x64;
 case 0x64:
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSummonAndLinkTarget)
