#include "screen.h"
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 player:1, kind:5, index:8, b14:1, b15:1; } Loc;
typedef struct { u32 id:13, flag13:1, b14:1, mode:2, b17:1, b18:1, b19:1, b20:1, b21:1, hi:8, top:2; } Card;
typedef struct { Card card; char pad[16]; } Entry;
typedef struct { char pad[48]; Entry cards[12]; char tail[0x748]; } Player;
typedef struct { u16 a,src,dst,id; char pad[0x804]; int active,state,unused; Card card; } State;
extern State gOv002_CommandQueue;
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotFlags[], gOv002_Duel_BattlePosition[], gOv002_Duel_SlotActive[];
extern void Ov002_AddToDuelRecord(int self,int arg1);
extern void Ov002_RetargetSlotLinks(int from,u16 to);
static inline void copyEntry(const Entry *src, Entry *dst) {
 Ov002_CopyDuelBytes(dst,src,sizeof(Entry));
}
void Ov002_CommandSwapSlots(void) {
 int a=gOv002_CommandQueue.src & 0xff;
 int b=(gOv002_CommandQueue.src >> 8) & 0xff;
 int c=gOv002_CommandQueue.dst & 0xff;
 int d=(gOv002_CommandQueue.dst >> 8) & 0xff;
 Entry tmp;
 Loc from,to;
 switch(gOv002_CommandQueue.state) {
 case 0:
  if (!((Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20))->card.id) {gOv002_CommandQueue.active=0; return;}
  if (!((Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20))->card.id) {gOv002_CommandQueue.active=0; return;}
  copyEntry((Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20),&tmp);
  copyEntry((Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20),(Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20));
  copyEntry(&tmp,(Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20));
  ((Card *)(gOv002_Duel_SlotFlags+(a&1)*0x868+b*20))->b21=0;
  ((Card *)(gOv002_Duel_SlotFlags+(c&1)*0x868+d*20))->b21=0;
  Ov002_RetargetSlotLinks((u16)((u8)a | ((u8)b<<8)),(u16)((u8)(c+2) | ((u8)d<<8)));
  Ov002_RetargetSlotLinks((u16)((u8)c | ((u8)d<<8)),(u16)((u8)a | ((u8)b<<8)));
  Ov002_RetargetSlotLinks((u16)((u8)(c+2) | ((u8)d<<8)),(u16)((u8)c | ((u8)d<<8)));
  gOv002_CommandQueue.id=((Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20))->card.id;
  gOv002_CommandQueue.card.id=((Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20))->card.id;
  ((Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20))->card.id=0;
  ((Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20))->card.id=0;
  gOv002_CommandQueue.state++;
  return;
 case 1:
  if (b<=4 && d<=4) Ov002_AddToDuelRecord(0x2d,1);
  from.player=(u16)a;
  from.kind=(u16)b;
  from.index=0;
  from.b15=*(u16 *)(gOv002_Duel_BattlePosition+(a&1)*0x868+b*20);
  from.b14=*(u16 *)(gOv002_Duel_SlotActive+(a&1)*0x868+b*20);
  to.player=(u16)c;
  to.kind=(u16)d;
  to.index=0;
  to.b15=*(u16 *)(gOv002_Duel_BattlePosition+(c&1)*0x868+d*20);
  to.b14=*(u16 *)(gOv002_Duel_SlotActive+(c&1)*0x868+d*20);
  Ov002_StartScreenCommand(0x19,0,*(u16 *)&from,*(u16 *)&to);
  gOv002_CommandQueue.state++;
  return;
 case 2:
  ((Entry *)(gOv002_Duel+(a&1)*0x868+0x30+b*20))->card.id=gOv002_CommandQueue.id;
  ((Entry *)(gOv002_Duel+(c&1)*0x868+0x30+d*20))->card.id=gOv002_CommandQueue.card.id;
  break;
 }
 gOv002_CommandQueue.active=0;
}
