#include "field_status.h"
#include "board_message.h"
#include "field_draw.h"
#include "life_hud.h"
#include "commands/screen.h"
#include "field_menu.h"
#include <stdint.h>
typedef struct { int values[3]; } Args;
typedef unsigned short u16;
typedef struct { u16 a:1,b:5,c:8,d:1,e:1; } Bits;
typedef struct { u16 side:1, zone:5, slot:8, flags:2; } Position;
typedef struct { u16 value:13,rest:3; u16 other; } Card;
typedef struct { signed char f0,p1,p2,p3; short f4,f6,f8; Bits fa; int fc,f10; } Entry;
typedef struct { Entry first,second; Bits bits; short count; } state_t;
typedef struct { char pad[0xa4]; int count; } Obj;
struct state_ov002_022b3720_t;
struct AEObj;
struct TextState;
extern state_t gOv002_PileViews[][4];
extern PcFieldMenu gOv002_BoardView;
extern struct { char pad[0x90]; Bits pos; char tail[0x5a]; u16 id; } data_ov002_022d1910;
extern char gSharedState[],gOv002_Battle[],gOv002_CommandQueue[],data_ov002_022d016c[],gOv002_DuelScene[],gOv002_Dialog[],gOv002_HandViews[],gOv002_ActionMenu[],gOv002_PhaseBar[];
extern struct { int mode, player; } gOv002_DuelInfo;
extern Card gOv002_DuelCardRecords[];
extern void Card_SetDuelUseMark(int,int);
extern int Card_IsMonster(int),Card_IsPlacedByEffectOnly(int),Sound_PlayMusic(int,int,int,int);
extern unsigned int Ov002_FindCard(u16);
extern int Ov002_GetSlotSpellCounterCount(int,int),Ov002_GetUncappedSlotCounterCount(int,int);
extern int Ov002_CountMagicReflectorCounters(int, int);
/* Original passes 32-bit int in case 32 without u16 narrowing; Ov002_IsCurrentSpiritCard.c uses unsigned short. */
extern int Ov002_GetRawCardIdAt(int,int,int),Ov002_ChooseDuelMusic(void),Ov002_IsCurrentSpiritCard(int);
extern void Ov002_SetCardTextView(int),Ov002_RecordDuelResult(int,int);
extern void Ov002_RevealHandView(Obj *,int),Ov002_RefreshPileView(state_t *);
#include "menu/menu.h"
extern void Ov002_SetBoardCursor(char *,int,int,int);
extern void *Ov002_FetchBoardCardEntry(char *,int,int,int);
extern void Ov002_AddBoardCard(char *,int,Bits *),Ov002_ChangeBoardCardPosition(void *,Bits *),Ov002_MoveBoardCard(char *,int,Bits *,Bits *),Ov002_MoveBoardCardImmediately(char *,int,Bits *,Bits *),Ov002_SwapBoardCards(char *,Bits *,Bits *);
extern void Ov002_ShowBoardCardBriefly(Obj *,int,int,int);
extern void Ov002_RefreshSelectableCards(char *,int);
extern void Ov002_SetActionMenuActive(struct AEObj *,u16),Ov002_SetPhaseBar(void *,int,int);
extern void Ov002_SetStatusPhase(struct state_ov002_022b3720_t *,int,int),Ov002_SetDisplayedLifePoints(int *,int,int);
static BoardCard message_card(Bits b) {
    return (BoardCard){b.a,b.b,b.c,b.d|(b.e<<1)};
}
#define I(s,o) (*(int *)((s)+(o)))
#define H(s,o) (*(u16 *)((s)+(o)))
#define BOARD gOv002_BoardView
#define BASE ((char *)&BOARD)
#define MSG (&gOv002_DuelEffects)
#define ROOT gOv002_DuelScene
#define GUI ((char *)&gOv002_DuelStatus)
#define SELECT(a,b,c) Ov002_SetBoardCursor(BASE,a,b,c)
#define MESSAGE(a,b) Ov002_StartDuelEffect(MSG,a,b)
#define SETCARD(a) Ov002_SetDuelEffectCard(MSG,a)
#define MODE(a,b) Ov002_StartDuelBannerMode(&gOv002_DuelBanner,a,b)
#define SETPOS(pos,x,y,z) (pos).a=(x); (pos).b=(y); (pos).c=(z); (pos).d=0; (pos).e=0
int Ov002_StartScreenCommand(int command, int first, int second, int third) {
 Args args = {{first, second, third}};
 Bits b24s,b24d,b25s,b25d,b27s,b27d,b26,b21,b17,b32,b52,b42s,commonDst,b29s,b34s,b34d,b31s,b23;
 switch(command) {
 case 1: I(ROOT,0xdc)=0x2a30; return 1;
 case 24: {
  unsigned int v=(unsigned int)args.values[0]; int card=gOv002_DuelCardRecords[(u16)v].value;
  b24s=*(Bits *)&args.values[1];b24d=*(Bits *)&args.values[2];
  switch((u16)(v>>16)) {
   case 0: case 1: case 3: case 4:
    if(b24d.b!=15) { Ov002_SetDuelEffectLocations(MSG,message_card(b24s),message_card(b24d)); MESSAGE(12,0); SETCARD(card); Ov002_MoveBoardCard(BASE,card,&b24s,&b24d); break; }
    /* fall through */
   case 2: case 5: case 6: case 7: case 8:
    Ov002_MoveBoardCardImmediately(BASE,card,&b24s,&b24d); break;
  }
  if(Card_IsPlacedByEffectOnly(card) && b24d.b>=5 && b24d.b<=9) Card_SetDuelUseMark(card,1);
  return 1;
 }
 case 25: {  { b25s=*(Bits *)&args.values[1];b25d=*(Bits *)&args.values[2]; Ov002_SwapBoardCards(BASE,&b25s,&b25d); } return 1; }
 case 27: {
  b27s=*(Bits *)&args.values[0]; int *value=&args.values[1]; int b,c,a; c=b27s.c; b=b27s.b; a=b27s.a;
  Entry *p=Ov002_FetchBoardCardEntry(BASE,a,b,c);
  if(p && p->f0) p->fc=*value;
  else {  int d=b27s.d,e=b27s.e; b27d.a=(u16)a; b27d.b=(u16)b; b27d.c=(u16)c; b27d.d=(u16)d; b27d.e=(u16)e; Ov002_AddBoardCard(BASE,*value,&b27d); }
  return 1;
 }
 case 26: { b26=*(Bits *)&args.values[0]; int flag=(int)args.values[1]; Ov002_ChangeBoardCardPosition(BASE,&b26);
  if(b26.b<=4 && b26.d && flag) { Entry *p; MESSAGE(11,0); p=Ov002_FetchBoardCardEntry(BASE,b26.a,b26.b,0); if(p && p->f0) Card_SetDuelUseMark(p->fc,1); } return 1; }
 case 20: case 22: { int b=args.values[1],a=args.values[0]; state_t *p; if(b<12) p=0; else p=&gOv002_PileViews[a][b-12]; Ov002_RefreshPileView(p); return 1; }
 case 7: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; SELECT(a,b,c); return 1; }
 case 23: { unsigned a=(unsigned)args.values[0],b=(unsigned)args.values[1]; int x=(unsigned char)a,aa=(unsigned char)((u16)a>>8),y=(unsigned char)b,bb=(unsigned char)((u16)b>>8);
  if(aa) Ov002_ShowBoardCardBriefly((Obj *)BASE,x,y,bb);
  else {  b23.a=x; b23.b=y; b23.c=bb; b23.d=1; b23.e=0; data_ov002_022d1910.pos=b23; BOARD.timer=32; }
  { int delay=I(ROOT,0xd4); I(ROOT,0xd4)=delay<32?32:delay; } return 1; }
 case 5: { int *a=&args.values[0]; MODE(4,a[0]); Ov002_SetStatusPhase((void *)GUI,a[0],7); Ov002_SetPhaseBar(gOv002_PhaseBar,a[0],7); Ov002_PhaseDisplayStub(&BOARD,7); SELECT(a[0],-1,0); I(ROOT,0xdc)=0x2a30; return 1; }
 case 4: { int *x=&args.values[0],*y=&args.values[1]; if(args.values[1]==3) { BOARD.player=*x; BOARD.phase=1; BOARD.slot=-1; } else if(I(data_ov002_022d016c,0xcf8)==3) BOARD.phase=0;
  Ov002_SetStatusPhase((void *)GUI,*x,*y); Ov002_SetPhaseBar(gOv002_PhaseBar,*x,*y); MODE(3,*y); SELECT(*x,-1,0); return 1; }
 case 9: { int a=(int)args.values[0]; BOARD.player=a; BOARD.phase=1; BOARD.slot=-1; return 1; }
 case 12: { int *x=&args.values[0],*y=&args.values[1]; int mode=BOARD.unk634>4?2:1; SELECT(I(gOv002_Battle,0),I(gOv002_Battle,0x1c),0); MODE(5,mode); MESSAGE(2,(u16)*x|((unsigned)(u16)*y<<16)); return 1; }
 case 10: BOARD.phase=3; return 1;
 case 11: { int a=args.values[0]; int *b=&args.values[1],*c=&args.values[2]; BOARD.phase=2; if(BOARD.slot<0) BOARD.ticks=0; { int t=BOARD.ticks; BOARD.ticks=t>=128?128:t; } BOARD.slot=a; SELECT(BOARD.player,BOARD.slot,0); if(*c>=0) Ov002_StartAttackArrow(&BOARD,*b,*c); return 1; }
 case 3: Ov002_SetActionMenuActive((void *)gOv002_ActionMenu,1); Ov002_LoadSelectionCursor(BASE); Ov002_RefreshSelectableCards(BASE,1); return 1;
 case 40: case 43: { int *x=&args.values[0],*y=&args.values[1]; unsigned int packed=args.values[2]; u16 value=packed>>16; u16 result=Ov002_FindCard((u16)packed)>>16; if(command!=43)value=result; Ov002_MarkTributeOrFusionMaterial(&BOARD.marks,*x,*y,value,command==43); return 1; }
 case 41: case 44: I(BASE,0x5b4)=0; return 1;
 case 42: case 45: { int *x=&args.values[0],*y=&args.values[1]; unsigned int packed=args.values[2]; int value=(u16)(packed>>16); int result=(u16)(Ov002_FindCard((u16)packed)>>16);
  if(command!=45)value=result;
  Ov002_ConsumeMaterialMark(&BOARD.marks,*x,*y,value,command==45); SELECT(*x,*y,result);
  int side=*x,slot=*y; SETPOS(commonDst,0,0,0); SETPOS(b42s,side,slot,result); Ov002_SetDuelEffectLocations(MSG,message_card(b42s),message_card(commonDst)); MESSAGE(7,command==45); return 1; }
 case 39: { int *x=&args.values[0],*y=&args.values[1]; int i; for(i=0;i<5;i++) if((*y>>i)&1) { Entry *p=Ov002_FetchBoardCardEntry(BASE,*x,0,i); if(p && p->f0) { p->fc=Ov002_GetRawCardIdAt(*x,i,0); p->f10=32; } } SELECT(*x,2,0); MESSAGE(22,(u16)*x|((unsigned)(u16)*y<<16)); return 1; }
 case 49: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; Ov002_OpenDialog(pc_menu_state(),a,(uint32_t)b,c); return 1; }
 case 50: { int *a=&args.values[0]; Ov002_OpenCardListDialog(pc_menu_state(),a[1]); return 1; }
 case 46: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; Ov002_AddChainLinkDisplay(&BOARD,a,b,c); return 1; }
 case 47: { int *x=&args.values[0],*y=&args.values[1]; SELECT(*x,*y,0); Ov002_StartResolvingLinkDisplay(&BOARD,args.values[2]); MODE(5,5); return 1; }
 case 19: { int a=(int)args.values[0]; SELECT(a,13,0); MESSAGE(20,0); return 1; }
 case 21: { int a=(int)args.values[0],b=(int)args.values[1]; Entry *p=Ov002_FetchBoardCardEntry(BASE,a,b,0); b21=p->fa; Bits *pos=&b21; pos->d^=1; Ov002_ChangeBoardCardPosition(BASE,pos); return 1; }
 case 16: { int a=(int)args.values[0]; I(gOv002_HandViews+a*0xcc,0xb4)=16; MESSAGE(21,a); return 1; }
 case 17: { int *x=&args.values[0],*y=&args.values[1]; Entry *p=Ov002_FetchBoardCardEntry(BASE,args.values[0],11,args.values[1]); if(p) { b17=p->fa; b17.d=1; p->fa=b17; p->f4=8; Ov002_ShowBoardCardBriefly((Obj *)BASE,*x,11,*y); } return 1; }
 case 18: { int *a=&args.values[0]; int *b=&args.values[1]; int flag; if(a[0]==gOv002_DuelInfo.player || *b) flag=1; else flag=0; Ov002_RevealHandView((Obj *)(gOv002_HandViews+a[0]*0xcc),flag); return 1; }
 case 13: { int a=(int)args.values[0],b=(int)args.values[1]; Ov002_SetDisplayedLifePoints((int *)GUI,a,b); return 1; }
 case 14: { int *a=&args.values[0]; int *b=&args.values[1]; unsigned int v=a[2]; unsigned char mode=(u16)v>>8; if(!(v&255)) { switch(mode) {case 0:mode=1;break;case 1:mode=2;break;case 2:case 3:mode=3;break;case 4:mode=0;break;} Ov002_StartLifePointChange(&gOv002_DuelStatus,a[0],*b,mode); } return 1; }
 case 2: { int *x=&args.values[0],*y=&args.values[1]; Ov002_SetDuelistExpression(&gOv002_DuelStatus,gOv002_DuelInfo.player,*x==1?1:2); Ov002_SetDuelistExpression(&gOv002_DuelStatus,gOv002_DuelInfo.player^1,*x==2?1:2); gOv002_DuelStatus.timer[1]=-1; gOv002_DuelStatus.timer[0]=-1; MESSAGE(27,*x); Ov002_RecordDuelResult(*x,*y); return 1; }
 case 32: { b32=*(Bits *)&args.values[0]; int card=args.values[1]; if(b32.b==13)b32.b=31; SELECT(b32.a,b32.b,b32.c); MODE(5,0); MESSAGE(5,0); SETCARD(card); if(Card_IsMonster(card)) { if(((Position *)&b32)->zone<16)Card_SetDuelUseMark(card,1); } else Card_SetDuelUseMark(card,1); if(((Position *)&b32)->side==gOv002_DuelInfo.player && Ov002_IsCurrentSpiritCard(card))I(ROOT,0xcc)=1; return 1; }
 case 29: { int *a=&args.values[0]; int y=(unsigned char)a[1],z=(unsigned char)((u16)a[1]>>8); int card=gOv002_DuelCardRecords[a[2]].value; SELECT(a[0],y,z); int side=a[0]; int slot=y, sub=z; SETPOS(commonDst,0,0,0); SETPOS(b29s,(u16)side,(unsigned char)slot,(unsigned char)sub); Ov002_SetDuelEffectLocations(MSG,message_card(b29s),message_card(commonDst)); MESSAGE(10,0);SETCARD(card);return 1; }
 case 30: { int *a=&args.values[0]; int card=gOv002_DuelCardRecords[a[2]].value;SELECT(a[0],a[1],0);MESSAGE(3,0);SETCARD(card);return 1; }
 case 28: { int a=(int)args.values[0],b=(int)args.values[1]; SELECT(a,b,0); MESSAGE(4,0); return 1; }
 case 34: { int a=args.values[0]; int x=(unsigned char)a,y=(unsigned char)((u16)a>>8),z,w=args.values[1]; z=(unsigned char)w; w=(unsigned char)((u16)w>>8); SELECT(x,y,0);MESSAGE(6,0);int x1=x,y1=y,z1=z,w1=w; SETPOS(b34d,(unsigned char)z1,(unsigned char)w1,0); SETPOS(b34s,(unsigned char)x1,(unsigned char)y1,0); Ov002_SetDuelEffectLocations(MSG,message_card(b34s),message_card(b34d));return 1; }
 case 33: { int a=(int)args.values[0],b=(int)args.values[1],c=(int)args.values[2]; SELECT(a,b,c);MESSAGE(8,0);return 1; }
 case 31: { int *a=&args.values[0]; int y=(unsigned char)a[1],z=(unsigned char)((u16)a[1]>>8); int card=gOv002_DuelCardRecords[a[2]].value; SELECT(a[0],y,z); int side=a[0]; unsigned char slot=y, sub=z; SETPOS(commonDst,0,0,0); SETPOS(b31s,(u16)side,(unsigned char)slot,(unsigned char)sub); Ov002_SetDuelEffectLocations(MSG,message_card(b31s),message_card(commonDst)); MESSAGE(9,0);SETCARD(card);return 1; }
 case 36: gOv002_CardInfo.flag=1; data_ov002_022d1910.id=65535; BOARD.first=-1;BOARD.second=-1;return 1;
 case 35: { int *a=&args.values[0]; int card=gOv002_DuelCardRecords[a[2]].value; SELECT((unsigned char)a[0],(unsigned char)((u16)a[0]>>8),0);MESSAGE(14,a[1]);SETCARD(card);return 1; }
 case 37: { unsigned int a=(unsigned)args.values[0]; int delta=(int)args.values[1]; int x=(unsigned char)a,y=(unsigned char)((u16)a>>8); int magnitude=delta>=0?delta:-delta;int sign=delta<0?1:0; int count=0,type=0;
  switch(H(gOv002_CommandQueue,6)) { case 0:count=Ov002_GetSlotSpellCounterCount(x,y);break;case 1:count=Ov002_GetUncappedSlotCounterCount(x,y);type=1;break;case 0x1513:count=Ov002_CountMagicReflectorCounters(x,y);type=2;break; }
  if(magnitude>=256)magnitude=255;
  if(count>=256)count=255;
  SELECT(x,y,0);MESSAGE(13,(u16)((unsigned char)magnitude|((unsigned char)sign<<8))|((unsigned)(u16)((unsigned char)count|((unsigned char)type<<8))<<16));return 1; }
 case 51: { int *a=&args.values[0]; u16 card=gOv002_DuelCardRecords[a[2]].value; SELECT(a[0],a[1],0); MODE(5,3);MESSAGE(1,0);Card_SetDuelUseMark(card,1);if(a[0]==gOv002_DuelInfo.player&&Ov002_IsCurrentSpiritCard(card))I(ROOT,0xcc)=1;return 1; }
 case 52: { b52=*(Bits *)&args.values[0]; u16 card=gOv002_DuelCardRecords[args.values[1]].value; int a=b52.a; SELECT(a,b52.b,0);MODE(5,4);MESSAGE(1,b52.d?1:2);Card_SetDuelUseMark(card,1);if(a==gOv002_DuelInfo.player&&Ov002_IsCurrentSpiritCard(card))I(ROOT,0xcc)=1;if(a==(gOv002_DuelInfo.player^1)) { if (card==0x19a3 || (unsigned int)card==0x19a4 || card==0x19a5) I(gSharedState,0xbb8)=1; }return 1; }
 case 53: { int *a=&args.values[0];int card=gOv002_DuelCardRecords[a[1]].value;MESSAGE(16,a[2]);SETCARD(card);return 1; }
 case 48: { int a=(int)args.values[0];MODE(6,a);return 1; }
 case 55: { int *a=&args.values[0]; unsigned int b=a[1],c=a[2]; MESSAGE(24,(u16)(int)(unsigned char)b|((unsigned)(u16)((unsigned char)((u16)b>>8)|((unsigned char)c<<8))<<16));return 1; }
 case 56: { int *a=&args.values[0];MESSAGE(23,a[2]);return 1; }
 case 57: { int *a=&args.values[0];MESSAGE(25,a[1]);return 1; }
 case 58: MESSAGE(17,0);return 1;
 case 59: { int *a=&args.values[0];unsigned int v=a[2];int val=(unsigned char)v; if((unsigned char)((u16)v>>8))val=5; MESSAGE(18,val);return 1; }
 case 60: MESSAGE(19,0);return 1;
 case 6: { int *a=&args.values[0];MESSAGE(15,0);SETCARD(a[0]);Ov002_LoadFieldSpellBackground(BASE,a[0]);return 1; }
 case 61: { int a=(int)args.values[0];int mode=-1; switch(a) {case 0:if(I(gSharedState,0xbb4)>0){I(gSharedState,0xbb4)=0;mode=7;}break;case 1:mode=8;break;case 2:mode=9;break;}if(mode>=0){if(I(ROOT,0xc8))Ov002_SetCardTextView(0);MODE(mode,0);} }
 /* fall through */
 case 8: { int v=Ov002_ChooseDuelMusic();pc_set_board_music(v);Sound_PlayMusic(v,1,0,-1);return 1; }
 default:return 0;
 }
}
