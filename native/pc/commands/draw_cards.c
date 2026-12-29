#include "screen.h"
typedef unsigned short u16;
typedef unsigned int u32;
struct Packed { u16 player:1; u16 kind:5; u16 index:8; u16 flag14:1; u16 flag15:1; };
struct Card { u32 id:13; u32 side:1; u32 other:8; u32 pos:8; u32 top:2; };
struct State { u16 f0,f2,f4,f6; char pad[0x804]; int active,phase,count; struct Card card; };
struct PlayerWord { int value; char pad[0x864]; };
struct Player { char pad[0x260]; int card; char tail[0x604]; };
extern struct State gOv002_CommandQueue;
extern struct PlayerWord gOv002_Duel_DeckCount[], gOv002_Duel_FailedDraw[], gOv002_HandCounts[];
extern struct Player gOv002_Duel[];
extern int gOv002_MovingCard;
extern u32 data_ov002_022d016c[];
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern int Ov002_MoveDeckTopToHand(int arg0);
extern int Ov002_IsCardVisible(int player,int kind,int extra);
extern void Ov002_SetPlayerFlag(int arg0,int arg1,int arg2);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandDrawCards(void) {
 int player, f2, offset;
 struct Packed b,a;
 player=(gOv002_CommandQueue.f0&0x8000)?1:0;
 f2=gOv002_CommandQueue.f2;
 switch(gOv002_CommandQueue.phase) {
 case 0:
  if(gOv002_CommandQueue.f4==0) {gOv002_CommandQueue.active=0;return;}
  offset=(player&1)*0x868;
  if(*(int *)((char *)gOv002_Duel_DeckCount+offset)==0) {
   *(int *)((char *)gOv002_Duel_FailedDraw+offset)=1;
   gOv002_CommandQueue.active=0;return;
  }
  gOv002_CommandQueue.phase++;
  if(data_ov002_022d016c[0x33e]==7 && f2==0) return;
  Ov002_StartScreenCommand(0x3f,player,gOv002_CommandQueue.f4,f2);
  break;
 case 1:
  if(Ov002_IsScreenCommandBusy(0x3f)) return;
  offset=(player&1)*0x868;
  if(*(int *)((char *)gOv002_Duel_DeckCount+offset)==0) {
   *(int *)((char *)gOv002_Duel_FailedDraw+offset)=1;
   gOv002_CommandQueue.active=0;return;
  }
  Ov002_CopyCardWord(&gOv002_MovingCard,(int *)((char *)gOv002_Duel+offset+0x260));
  Ov002_MoveDeckTopToHand(player);
  b.player=(u16)player;
  a.player=(u16)player;
  b.kind=13;
  a.kind=11;
  b.index=0;
  a.index=(u16)(*(int *)((char *)gOv002_HandCounts+offset)-1);
  a.flag15=0;
  b.flag15=0;
  b.flag14=0;
  a.flag14=(u16)Ov002_IsCardVisible(a.player,a.kind,a.index);
  Ov002_StartScreenCommand(0x18,(u16)(gOv002_CommandQueue.card.pos*2+gOv002_CommandQueue.card.side),*(u16 *)&b,*(u16 *)&a);
  gOv002_CommandQueue.phase++;
  break;
 case 2:
  if(--gOv002_CommandQueue.f4) {gOv002_CommandQueue.phase--;return;}
  if((data_ov002_022d016c[0x34]>>2)&1) Ov002_SetPlayerFlag(player,2,1);
  gOv002_CommandQueue.active=0;
  break;
 }
}
