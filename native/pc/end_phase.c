#include "game/ov002_duel.h"

extern int gOv002_PlayerTypes[];
extern struct Other { char pad[0x488]; int flag; } gOv002_Chain;
extern int (*gOv002_EndPhaseSteps[])(int);
extern int (*gOv002_EndPhaseRepeatedHandlers[])(int);
extern int (*gOv002_EndPhaseStep20Handlers[])(int);
extern int Ov002_CheckLastTurnLoneSide(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_RecordEvent(int,u32);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_CanIncreaseSlotCounter(int,int);
extern void Ov002_QueueIncrementOrResetSlotCounter(int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void pc_end_phase_question(int id);
extern void Ov002_RequestDiscard(int,int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern int Ov002_GetEquippedSlot(int,int);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_IsUnaffectedByTrap(int,int,int);
extern void Ov002_QueueChangeCountersByEffect(int,int,int,int);
extern int Ov002_GetSlotCounterBelowLimit(int,int);
extern int Card_GetSlotCounterLimit(int);
extern int Ov002_CanOpposingCardDestroySlot(int,int,u16,int,int);
extern int Ov002_ReturnSlotToHandByCardId(int,int,int,u16);
extern int Ov002_GetLowestSteelScorpionValue(int,int);
int Ov002_RunEndPhase(void) {
 int player=gOv002_Duel.turnPlayer;
 int side;
 int flag=(gOv002_Duel.players[player&1].slots[11].flags>>24)&1;
 if(gOv002_Duel.stepState!=0 && Ov002_CheckLastTurnLoneSide(player)==0) return 0;
 switch(gOv002_Duel.stepState) {
 case 0:
  if(flag==0) Ov002_QueueCommand((player?0x8000:0)|0x11,0,0,0);
  gOv002_Duel.stepState++;
  gOv002_Duel.unk1d24=0;
  gOv002_Duel.scanIndex=0;
  return 0;
 case 1:
  if(flag==0) { Ov002_RecordEvent(5,0); gOv002_Chain.flag=0; }
  gOv002_Duel.stepState++;
  return 0;
 case 2:
  if(gOv002_Chain.flag!=0) { gOv002_Duel.stepState--; return 0; }
  gOv002_Duel.stepState++;
  gOv002_Duel.unk1d24=0;
  gOv002_Duel.scanIndex=0;
  /* fall through */
 case 3:
  { u32 i;
  for(i=gOv002_Duel.scanIndex;i<10;i=++gOv002_Duel.scanIndex) {
   int id=Ov002_GetSlotCardId(player,i);
   if(id!=0 && gOv002_Duel.players[player&1].slots[i].active!=0) {
    switch(id) {
    case 0xfee:
     if(gOv002_Duel.scanIndex>=5 && !((gOv002_Duel.players[player&1].slots[i].flags>>6)&1) && Ov002_CanIncreaseSlotCounter(player,i)!=0) {
      Ov002_QueueIncrementOrResetSlotCounter(player,i,1); gOv002_Duel.scanIndex++; return 0;
     } break;
    case 0x150e:
     if(gOv002_Duel.scanIndex>=5) {
      switch(gOv002_Duel.unk1d24) {
      case 0:
       Ov002_QueueCardActivation(player,gOv002_Duel.scanIndex,gOv002_Duel.players[player&1].slots[gOv002_Duel.scanIndex].card.index*2+gOv002_Duel.players[player&1].slots[gOv002_Duel.scanIndex].card.player);
       gOv002_Duel.unk1d24++; break;
      case 1:
       if(gOv002_Duel.players[player&1].handCount!=0) {
        if(gOv002_PlayerTypes[player]==1) gOv002_Duel.dialogResult=1;
        else pc_end_phase_question(id);
       } else gOv002_Duel.dialogResult=0;
       gOv002_Duel.unk1d24++; break;
      case 2:
       if(gOv002_Duel.dialogResult) Ov002_RequestDiscard(player,1,0,0);
       else Ov002_DestroySlotByCardId(player,i,0,0);
       gOv002_Duel.unk1d24=0; gOv002_Duel.scanIndex++; break;
      }
      return 0;
     } break;
    case 0x1a9c:
     if(gOv002_Duel.scanIndex>=5 && !((gOv002_Duel.players[player&1].slots[i].flags>>6)&1)) {
      int pair=Ov002_GetEquippedSlot(player,i);
      if(pair!=0xffff) {
       if(Ov002_CountCounters1A90(pair&0xff,(pair>>8)&0xff)!=0 && Ov002_IsUnaffectedByTrap(pair&0xff,(pair>>8)&0xff,(pair&0xff)!=player)==0) {
        Ov002_QueueChangeCountersByEffect(pair&0xff,(pair>>8)&0xff,-1,0x1a90); gOv002_Duel.scanIndex++; return 0;
       }
      }
     } break;
    }
   }
  }
  }
  gOv002_Duel.stepState++; gOv002_Duel.scanIndex=5;
  /* fall through */
 case 4:
  { u32 i;
   for(i=gOv002_Duel.scanIndex;i<10;i=++gOv002_Duel.scanIndex) {
    if(gOv002_Duel.players[(1-player)&1].slots[i].card.id && gOv002_Duel.players[(1-player)&1].slots[i].active && Ov002_CanIncreaseSlotCounter((1-player),i)) {
     int id=gOv002_Duel.players[(1-player)&1].slots[i].card.id;
     if(id==0x1102 || id==0x1400 || id==0x1aa3) {
      Ov002_QueueIncrementOrResetSlotCounter((1-player),i,1);
      if(!flag) { int n=Ov002_GetSlotCounterBelowLimit((1-player),i); if(n+1==Card_GetSlotCounterLimit(id)) Ov002_DestroySlotByCardId((1-player),i,0,0); }
      gOv002_Duel.scanIndex++; return 0;
     }
    }
   }
  }
  gOv002_Duel.stepState++; return 0;
 case 5:
  {
   for(side=0;side<2;side++) {
    int other=player^side; int i; int p,slot;
    for(i=5;i<10;i++) {
     if(gOv002_Duel.players[other&1].slots[i].card.id==0x149d && gOv002_Duel.players[other&1].slots[i].active && Ov002_CanIncreaseSlotCounter(other,i)) {
      int pair=Ov002_GetEquippedSlot(other,i);
      p=(unsigned char)pair;
      slot=(unsigned char)(pair>>8);
      if(p==player) {
       Ov002_QueueIncrementOrResetSlotCounter(other,i,1);
       if(!flag && !((gOv002_Duel.players[other&1].slots[i].flags>>6)&1) && Ov002_GetSlotCounterBelowLimit(other,i)+1==2) {
        int result=0;
        Ov002_QueueCardActivation(other,i,gOv002_Duel.players[other&1].slots[i].card.index*2+gOv002_Duel.players[other&1].slots[i].card.player);
        gOv002_Duel.players[other&1].slots[i].card.id=0;
        if(Ov002_CanOpposingCardDestroySlot(p,slot,0x149d,i,1)) result=Ov002_DestroySlotByCardId(p,slot,other!=p,0x149d);
        gOv002_Duel.players[other&1].slots[i].card.id=0x149d;
        if(result) Ov002_ReturnSlotToHandByCardId(other,i,0,0);
       }
      }
     }
    }
   }
  }
  gOv002_Duel.stepState++; gOv002_Duel.scanIndex=0;
  /* fall through */
 case 6:
  { u32 i;
   for(i=gOv002_Duel.scanIndex;i<5;i=++gOv002_Duel.scanIndex) {
    if(gOv002_Duel.players[player&1].slots[i].card.id) {
     int n=Ov002_GetLowestSteelScorpionValue(player,i);
     if(n>0) {
      Ov002_QueueCommand((player?0x8000:0)|0x47,i,n-1,0);
      if(!flag && n-1==0) { Ov002_DestroySlotByCardId(player,i,1,0); gOv002_Duel.scanIndex++; return 0; }
     }
    }
   }
  }
  gOv002_Duel.stepState++; gOv002_Duel.scanIndex=0;
  /* fall through */
 case 7:
  if(flag) { gOv002_Duel.stepState=20; return 0; }
  gOv002_Duel.stepState=10;
  /* fall through */
 case 10:
  gOv002_Duel.stepState++; gOv002_Duel.unk1d24=0; gOv002_Duel.scanIndex=0;
  /* fall through */
 case 11:
  while(gOv002_Duel.unk1d24<42) {
   if(gOv002_EndPhaseSteps[gOv002_Duel.unk1d24](player)==0) return 0;
   gOv002_Duel.scanIndex=0; gOv002_Duel.unk1d24++;
  }
  gOv002_Duel.stepState++; gOv002_Duel.unk1d24=0; gOv002_Duel.scanIndex=0;
  return 0;
 case 12:
  { u32 i;
   gOv002_Duel.scanIndex=0;
   for(i=0;i<35;i++) {
    if(gOv002_EndPhaseRepeatedHandlers[i](player)==0) return 0;
    gOv002_Duel.scanIndex=0;
   }
  }
  gOv002_Duel.stepState=20; gOv002_Duel.unk1d24=0; gOv002_Duel.scanIndex=0; return 0;
 case 20:
  while(gOv002_Duel.unk1d24<5) {
   if(gOv002_EndPhaseStep20Handlers[gOv002_Duel.unk1d24](player)==0) return 0;
   gOv002_Duel.scanIndex=0; gOv002_Duel.unk1d24++;
  }
  gOv002_Duel.stepState++; gOv002_Duel.unk1d24=0; gOv002_Duel.scanIndex=0; return 0;
 }
 return 1;
}
