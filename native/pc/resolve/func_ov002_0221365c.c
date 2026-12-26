#include "game/ov002_duel.h"

typedef struct Ov002Self { u16 f0; u16 b0:1; u16 rest:15; } Card021c1e44;
struct State { char pad[0x5a8]; int state; unsigned index; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern int Card_GetAttack(int);
extern int Card_GetAttackOrUnknown(int);
extern int Card_IsMonster(int);
extern void Ov002_QueueFlipCardDisplay(int,int,int);
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern void Ov002_DestroyHandCard(int, int, void *, int);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void Ov002_QueueSetHandOpen(int,int);
extern void Ov002_QueueWait(int);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
#include "fits/fits.h"
extern int func_ov002_021f1e94(void *, int, int);
extern int pc_request_reference(int (*)(int, int, int));
extern int func_ov002_02213654(int, int, int);
extern unsigned func_ov002_02257750(void *,int (*)(void *,int,int));
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void func_ov002_022592ec(int);
int func_ov002_0221365c(Card021c1e44 *self) {
 int other = 1-self->b0;
 int i;
 switch(data_ov002_022ce288.state) {
 case 0x80:
  Ov002_QueueSetHandOpen(other,1);
  for(i=0;i<=10;i++) {
   if(fit_func_ov002_021e8b34(self,other,i)) Ov002_QueueFlipCardDisplay(other,i,1);
  }
  return 0x7f;
 case 0x7f:
  func_ov002_021e2b3c();
  Ov002_DestroySlots(self,
                     func_ov002_02257750(self, func_ov002_021f1e94));
  data_ov002_022ce288.index=0;
  return 0x7e;
 case 0x7e: {
  if(data_ov002_022ce288.index < data_ov002_022cf16c.players[other&1].handCount) {
  int id;
  do {
   id=data_ov002_022cf16c.players[other&1].hand[data_ov002_022ce288.index].id;
   if(Card_IsMonster(id)) {
    int yes=0;
    switch(self->f0) {
    case 0x123b: yes=Card_GetAttack(id)>=1500; break;
    case 0x188c: yes=Card_GetAttackOrUnknown(id)<=1500; break;
    }
    if(yes) {
     Ov002_DestroyHandCard(other,data_ov002_022ce288.index,&data_ov002_022cf16c.players[other&1].hand[data_ov002_022ce288.index],1);
     return 0x7e;
    }
   }
   data_ov002_022ce288.index++;
  } while(data_ov002_022ce288.index < data_ov002_022cf16c.players[other&1].handCount); }
  return 0x7d;
 }
 case 0x7d: {
  int player;
  func_ov002_021e2c5c();
  player=self->b0;
  Ov002_AddPlayerEffect(1-player,self->f0,(u16)(((u8)((data_ov002_022cf16c.turnPlayer==player)+4)<<4)|1),0);
  return 0x7c;
 }
 case 0x7c:
  if(data_ov002_022cf16c.players[other&1].handCount==0) {
   if(!Ov002_CountSlotsWhere(self,fit_func_ov002_021e8b34)) return 0;
  }
  if(data_ov002_022cd744[self->b0]==1) Ov002_QueueWait(30);
  else func_ov002_022592ec(pc_request_reference(func_ov002_02213654));
  return 0x7b;
 case 0x7b:
  for(i=0;i<=10;i++) {
   if(fit_func_ov002_021e8b34(self,other,i)) Ov002_QueueFlipCardDisplay(other,i,0);
  }
  Ov002_QueueSetHandOpen(1-self->b0,0);
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(func_ov002_0221365c)
