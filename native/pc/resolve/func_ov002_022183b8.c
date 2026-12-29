#include "game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1; u16 pad2:15;
 u16 pad3:6; u16 value:9; u16 pad4:1;
} Card;
struct Ctrl { char pad[0x5a8]; int state; int count; };
extern struct Ctrl gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_StartSpecialSummon(int a, Ov002CardWord *b, int c, int d, u32 e);
int Ov002_ResolveSummonCopiesAfterLifeChange(Card *card) {
 switch (gOv002_Chain.state) {
 case 0x80:
  switch(card->id) {
  case 0x1339: Ov002_DealEffectDamage(card,1-card->side,500); break;
  case 0x133a: Ov002_QueueGainLifePoints(card->side,1000); break;
  }
  return 0x7f;
 case 0x7f:
  gOv002_Chain.count=0;
  if(Ov002_CountFreeMonsterZones(card->side)==0) return 0;
  if(Ov002_CanSpecialSummon(card->side)==0) return 0;
  if(card->id==0x133a || card->id==0x136a) {
   if(Ov002_LacksPlayerEffect1A1B(card->side)==0) return 0;
  }
  if(Ov002_ListCards(card->side,card->id,0)==0) return 0;
        /* fall through */
 case 0x7e:
  if(Ov002_CountFreeMonsterZones(card->side)==0 || Ov002_ListCards(card->side,card->id,0)==0) return 0x64;
  if(card->id==0x136a && gOv002_Chain.count!=0) return 0x64;
  if(gOv002_PlayerTypes[card->side]==1) gOv002_Duel.dialogResult=1;
  else {
   switch(card->id) {
   case 0x1339: Ov002_AskYesNoAboutCard(0x35,card->value); break;
   case 0x133a: case 0x136a: Ov002_AskYesNoAboutCard(0x34,card->value); break;
   }
  }
  return 0x7d;
 case 0x7d:
  if(gOv002_Duel.dialogResult==0) return 0x64;
  if(gOv002_Chain.count++==0) Ov002_BeginEventGroup();
  switch(card->id) {
  case 0x1339: {
   int side=card->side;
   int index=Ov002_FindInDeckById(side,card->id);
   Ov002_StartSpecialSummon(side,&gOv002_Duel.players[side&1].deck[index],1,0,0);
   break;
  }
  case 0x133a: case 0x136a: {
   int side=card->side;
   int index=Ov002_FindInDeckById(side,card->id);
   Ov002_StartSpecialSummon(side,&gOv002_Duel.players[side&1].deck[index],0,1,0);
   break;
  }
  }
  return 0x7e;
 case 0x64:
  Ov002_QueueDeckShuffle(card->side);
  if(gOv002_Chain.count!=0) Ov002_EndEventGroup();
  return 0;
 default: return 0;
 }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSummonCopiesAfterLifeChange)
