#include "screen.h"
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u32 id:13; u32 flag13:1; u32 rest:8; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a,src,dst,flags; char pad[0x804]; int active,state,unused; Card card; } State;
typedef struct { Card card; u16 f4; u16 f6; u16 f8; u16 fa; u32 fc; u32 f10; } Slot;
typedef struct { char pad[0x30]; Slot cards[12]; char tail[0x748]; } Player;
struct Ov002B2240Arg;
extern State gOv002_CommandQueue;
extern int gOv002_MovingCard;
extern Player gOv002_Duel[];
extern int gOv002_DuelInfo[];
typedef struct { char pad[0xd4]; u32 mask; } Field;
extern Field data_ov002_022d016c;
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern void Ov002_AddToDuelRecord(int self,int arg1);
extern void Ov002_ClearDuelBytes(void *dst, int size);
extern void Ov002_RetargetSlotLinks(int from,u16 to);
extern void Ov002_ClearMoveEffectsExcept164F(struct Ov002B2240Arg *self);
void Ov002_CommandMoveSlot(void) {
 int src=gOv002_CommandQueue.src;
 int a=(u8)src;
 int b=(u8)(src>>8);
 int dst=gOv002_CommandQueue.dst;
 int c=(u8)dst;
 int d=(u8)(dst>>8);
 Loc from,to;
 switch(gOv002_CommandQueue.state) {
 case 0:
  if(b<=10 && d<=10) { gOv002_CommandQueue.state++; return; }
  gOv002_CommandQueue.active=0; return;
 case 1:
  Ov002_CopyCardWord(&gOv002_MovingCard,Ov002_GetCardWord(a,b,0));
  if(c==gOv002_DuelInfo[1] && b<=4 && d<=4) Ov002_AddToDuelRecord(0x2d,1);
  from.player=(u16)a;
  from.kind=(u16)b;
  from.index=0;
  from.b15=gOv002_Duel[a&1].cards[b].f6;
  from.b14=gOv002_Duel[a&1].cards[b].f8;
  to.player=(u16)c;
  to.kind=(u16)d;
  to.index=0;
  to.b15=from.b15;
  to.b14=from.b14;
  if(d>=5) to.b15=0;
  Ov002_CopyDuelBytes(&gOv002_Duel[c&1].cards[d],(&gOv002_Duel[a&1].cards[b]),20);
  Ov002_CopyCardWord((int *)&gOv002_Duel[c&1].cards[d],&gOv002_MovingCard);
  Ov002_ClearDuelBytes(&gOv002_Duel[a&1].cards[b],20);
  data_ov002_022d016c.mask&=~(1<<(b+(a<<4)));
  if(a!=c) gOv002_Duel[c&1].cards[d].f10&=~0x200000;
  Ov002_RetargetSlotLinks((u16)((u8)a|((u8)b<<8)),(u16)((u8)c|((u8)d<<8)));
  if(d>=5) {
   Ov002_ClearMoveEffectsExcept164F((struct Ov002B2240Arg *)&gOv002_Duel[c&1].cards[d]);
   gOv002_Duel[c&1].cards[d].f6 = 0;
   gOv002_Duel[c&1].cards[d].fc = 0;
  }
  Ov002_StartScreenCommand(0x18,(u16)(gOv002_CommandQueue.card.hi*2+gOv002_CommandQueue.card.flag13),*(u16 *)&from,*(u16 *)&to);
  gOv002_CommandQueue.state++; return;
 default: gOv002_CommandQueue.active=0; return;
 }
}
