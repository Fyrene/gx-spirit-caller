#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, index, count; };
struct State { char pad[0x5a8]; int phase, total; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int,int,int,int);
extern u32 *Ov002_GetListCardByOrder(int id);
extern u32 Ov002_CountSetBits(u32 x);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(void *a,int b);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern int Ov002_GetFittingSlots(void *self);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveBigWaveSmallWave(struct Self *self) {
 int n;
 switch(gOv002_Chain.phase) {
 case 0x80:
  n=Ov002_GetFittingSlots(self);
  n=Ov002_CountSetBits(n & Ov002_DestroySlots(self,n));
  if(n==0) return 0;
  if(Ov002_CanSpecialSummon(self->side)==0) return 0;
  self->count=n;
  return 0x7f;
 case 0x7f:
  n=Ov002_ListCards(self->side,self->id,0);
  if(n>=Ov002_CountFreeMonsterZones(self->side)) n=Ov002_CountFreeMonsterZones(self->side);
  if(n!=0) {
   int count=self->count;
   if(count>=n) count=n;
   self->count=count;
   if(gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=1;
   else Ov002_AskYesNo(0x2f);
   return 0x7e;
  }
  Ov002_ShowPrompt(self->side,0x122);
  return 0;
 case 0x7e:
  if(gOv002_Duel.dialogResult==0) return 0;
  Ov002_ShowPrompt(self->side,0x11d);
  return 0x7d;
 case 0x7d:
  Ov002_OpenCardList(self->side,(self->count>=0x20?0x20:self->count)+0x27,self->id,0);
  return 0x7c;
 case 0x7c:
  Ov002_BeginEventGroup();
  gOv002_Chain.total=gOv002_Duel.dialogResult;
  self->index=0;
  /* fall through */
 case 0x7b:
  if(self->index<gOv002_Chain.total) {
   u32 *p=Ov002_GetListCardByOrder(self->index+1);
   Ov002_StartSpecialSummonAskPosition(self->side,p,1,self->id<<16);
   self->index++;
   return 0x7b;
  }
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveBigWaveSmallWave)
