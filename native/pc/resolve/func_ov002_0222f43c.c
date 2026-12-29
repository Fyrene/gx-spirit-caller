#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, f8; };
struct State { char pad[0x5a8]; int phase; };
extern struct State gOv002_Chain;

extern int Card_HasSameName(int a, int b);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_CountInHand(int arg0, int arg1);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_RunCanActivateTest(void *arg0, void *arg1);
extern void Ov002_RequestRandomDiscard(int arg0, int arg1, int arg2);
int Ov002_ResolveDiscardDeclaredNameOrRandom(struct Self *self, void *arg1) {
 u32 i;
 int id = self->f8;
 switch(gOv002_Chain.phase) {
 case 0x80:
  if(Ov002_RunCanActivateTest(self,arg1)==0) return 0;
  Ov002_QueueSetHandOpen(1-self->side,1);
  if(Ov002_CountInHand(1-self->side,(u16)id)==0) return 0x78;
  Ov002_ShowPrompt(self->side,0x106);
  return 0x7f;
 case 0x7f:
  Ov002_BeginEventGroup();
  i=0;
  if(i<gOv002_Duel.players[(1-self->side)&1].handCount) do {
   if(Card_HasSameName(gOv002_Duel.players[(1-self->side)&1].hand[i].id,id)!=0)
    Ov002_DiscardHandCard((1 - self->side),i,1);
   i++;
  } while(i<gOv002_Duel.players[(1-self->side)&1].handCount);
  Ov002_EndEventGroup();
  return 0x64;
 case 0x78:
  Ov002_ShowPrompt(self->side,0x11);
  return 0x77;
 case 0x77:
  if(self->id==0x1803) Ov002_RequestRandomDiscard(self->side,0,1);
  return 0x64;
 case 0x64:
  Ov002_QueueSetHandOpen(1-self->side,0);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveDiscardDeclaredNameOrRandom, 0)
