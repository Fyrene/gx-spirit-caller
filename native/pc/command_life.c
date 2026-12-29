/* Original life change command, both signs share the same queue. */
#include "command_queue.h"
extern PcCommandQueue gOv002_CommandQueue;
extern struct { int a,b,c; } gOv002_Battle;
extern struct { int a,player; } gOv002_DuelInfo;
extern int Card_IsToon(int unused0);
extern int Ov002_GetDuelRecord(int arg0);
extern void Ov002_SetDuelRecord(int id,int value);
extern void Ov002_UpdateDuelRecordMax(int self,int arg);
extern void Ov002_AddToDuelRecord(int self,int arg1);
extern void Ov002_AppendSlotEffect(int,int,int,int,int);
extern int Ov002_StartScreenCommand(int,int,int,int);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_ChangeLifePoints(int arg) {
 int side;
 int kind,card,delta;
 side = (gOv002_CommandQueue.current.number & 0x8000) ? 1:0;
 if(arg) delta=gOv002_CommandQueue.current.kind; else delta=-gOv002_CommandQueue.current.kind;
 kind=gOv002_CommandQueue.current.id;
 card=gOv002_CommandQueue.current.flags;
 switch(gOv002_CommandQueue.next) {
 case 0: {

  Ov002_StartScreenCommand(14,side,delta,(u16)(((unsigned char)kind<<8)|1));
  if(gOv002_Duel.players[side&1].lifePoints>0 && gOv002_Duel.players[side&1].lifePoints<=-delta) {
   gOv002_Duel.lethalCard=card;
   switch(card) {
   case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
    if(gOv002_Battle.c) gOv002_Duel.players[(1-side)&1].matchWinCard=card;
    break;
   }
  }
  if(side==(gOv002_DuelInfo.player^1) && delta<0) {
   if(kind==1) {
    int amount=-delta;
    Ov002_UpdateDuelRecordMax(3,amount);
    Ov002_AddToDuelRecord(4,amount);
    Ov002_AddToDuelRecord(10,amount);
    Ov002_UpdateDuelRecordMax(9,Ov002_GetDuelRecord(10));
    if(gOv002_Battle.c) {
     Ov002_AddToDuelRecord(7,amount);
     if(Card_IsToon(card)) Ov002_AddToDuelRecord(11,amount);
    }
    if(gOv002_Duel.turnPlayer==(gOv002_DuelInfo.player^1)) {
     Ov002_UpdateDuelRecordMax(5,amount);
     Ov002_AddToDuelRecord(6,amount);
    }
    if(gOv002_Duel.players[side&1].lifePoints>0 && gOv002_Duel.players[side&1].lifePoints<=amount && side==(gOv002_DuelInfo.player^1)) Ov002_SetDuelRecord(8,amount);
   } else if(kind==0) {
    int amount=-delta;
    Ov002_UpdateDuelRecordMax(1,amount);
    Ov002_AddToDuelRecord(2,amount);
    Ov002_AddToDuelRecord(10,amount);
    Ov002_UpdateDuelRecordMax(9,Ov002_GetDuelRecord(10));
    if(gOv002_Duel.players[side&1].lifePoints>0 && gOv002_Duel.players[side&1].lifePoints<=amount && side==(gOv002_DuelInfo.player^1)) Ov002_SetDuelRecord(8,amount);
   }
   Ov002_SetDuelRecord(55,-delta==gOv002_Duel.players[side&1].lifePoints);
  }
  if(side==gOv002_DuelInfo.player && delta<0) Ov002_SetDuelRecord(54,1);
  if(side==gOv002_DuelInfo.player && delta>0) Ov002_AddToDuelRecord(18,delta);
  gOv002_CommandQueue.next++;
  break;
 }
 case 1:
  if(Ov002_IsScreenCommandBusy(14)) return;
  Ov002_StartScreenCommand(73,side,delta,kind);
  gOv002_CommandQueue.next++;
  gOv002_CommandQueue.other=0;
  break;
 case 2:
  if(Ov002_IsScreenCommandBusy(73)) return;
  if(++gOv002_CommandQueue.other>10) gOv002_CommandQueue.next++;
  break;
 case 3:
  Ov002_StartScreenCommand(14,side,delta,(u16)((unsigned char)kind<<8));
  gOv002_CommandQueue.next++;
  break;
 case 4:
  if(Ov002_IsScreenCommandBusy(14)) return;
  if(delta<0) {
   int life=gOv002_Duel.players[side&1].lifePoints;
   life+=delta;
   if(life<0) life=0;
   gOv002_Duel.players[side&1].lifePoints=life;
  } else if(gOv002_Duel.players[side&1].lifePoints!=0) gOv002_Duel.players[side&1].lifePoints+=delta;
  if(kind==2 && side==gOv002_Duel.turnPlayer) Ov002_AppendSlotEffect(side,11,33,0x14c0,-delta);
  Ov002_UpdateDuelRecordMax(19,gOv002_Duel.players[gOv002_DuelInfo.player&1].lifePoints);
  Ov002_UpdateDuelRecordMax(20,gOv002_Duel.players[(gOv002_DuelInfo.player^1)&1].lifePoints-gOv002_Duel.players[gOv002_DuelInfo.player&1].lifePoints);
  Ov002_StartScreenCommand(8,0,0,0);
  gOv002_CommandQueue.active=0;
  break;
 }
}
