#include "card_stats.h"
/* Ov002_PassesAttackRestrictions, retained with typed slot access. */
#include "duel.h"
extern int gOv002_DuelInfo[];
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_IsSlotProhibited(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_GetSpellImmunityMask(int,int);
extern int Ov002_GetTrapImmunityMask(int,int);
extern int Ov002_CountEffectiveSlotLinksById(int,int,int);
extern int Ov002_CountEnabledSlotLinksById(int,int,int);
extern int Ov002_CountEnabledSpellTrapsCounterAtLeast(int,int,int);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int,int);
extern int Ov002_CountActiveCardsExceptSides(int,int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_GetSlotEffectValue(int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern int Ov002_SlotHasEffectKind(int,int,int,int);
extern int Ov002_CountFieldCardsIncludingBattle(int);
extern int Ov002_HasDirectAttackBlocker(int);
extern int Ov002_PassesDirectAttackRestrictions(int,int);
extern int Ov002_CountEnabledCardsWithCounter(int,int,int);
extern int Ov002_SlotHasCurrentTurnEffect(int,int,int);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int,int,int);
extern int Ov002_CountTributableMonstersExcept(int,int);
#define FLAGS (slot->flags)
#define BLOCKED (((FLAGS >> 16)&1) || ((FLAGS >> 17)&1) || ((FLAGS >> 18)&1))
#define FAIL { goto cannot_use; }
int Ov002_PassesAttackRestrictions(int a,int b,int mode) {
 int id,face,kind,level,attack,m1,m2,other,b1,b2,c2;
 _Alignas(16) Ov002CardStats card;
 id=Ov002_GetSlotCardId(a,b);
 const Ov002Player *self = &gOv002_Duel.players[a & 1];
 const Ov002Slot *slot = &self->slots[b];
 face=!((FLAGS>>6)&1);
 if ((FLAGS>>24)&1) FAIL;
 if (Ov002_IsSlotProhibited(a,b)) {
  if (a==gOv002_DuelInfo[1]) gOv002_Duel.unk1d80=0x10;
  return 0;
 }
 if (Ov002_CountActiveCardsOf(a,0x1a79,-1)) {
  if(id!=0x1a79 || slot->counter==0) {
   int i;
   for(i=0;i<=4;i++) {
    if(i!=b && Ov002_GetSlotCardId(a,i)==0x1a79 && self->slots[i].counter!=0) FAIL;
   }
  }
 }
 Ov002_ComputeCardStats(a,b,&card);
 kind=card.kind; level=card.unk10; attack=card.attack;
 m1=Ov002_GetSpellImmunityMask(a,b); m2=Ov002_GetTrapImmunityMask(a,b);
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x149d)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x13f3)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1842)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1103)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1243)) FAIL;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x14b2)) FAIL;
 c2=m2&2;
 if(c2<=0 && Ov002_CountEnabledSpellTrapsCounterAtLeast(1-a,0x1766,attack)) FAIL;
 b1=m1&1;
 if(b1<=0 && Ov002_CountSpellTrapsBelowCounterLimit(a,0x1400)) FAIL;
 b2=m1&2;
 if(b2<=0 && Ov002_CountSpellTrapsBelowCounterLimit(1-a,0x1400)) FAIL;
 if(Ov002_CountActiveCardsExceptSides(0x14a1,a,m1) && BLOCKED) FAIL;
 if(level>=4 && Ov002_CountActiveCardsExceptSides(0x140e,a,m2)) FAIL;
 if(Ov002_CountActiveCards(0x1469)) {
  int v=Ov002_GetSlotEffectValue(a,11,0x1469);
  if(v>=0 && v!=slot->card.index*2+slot->card.player) FAIL;
 }
 if(Ov002_CountEnabledSlotLinksById(a,b,0x1280)) FAIL;
 if(Ov002_CountEnabledSlotLinksById(a,b,0x128a)) FAIL;
 if(Ov002_CountEnabledSlotLinksById(a,b,0x1743)) FAIL;
 if(Ov002_CountActiveCards(0x1284)-(id==0x1284)>0) FAIL;
 other=1-a;
 if(Ov002_CountActiveCardsOf(other,0x1865,-1) && BLOCKED) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1944)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1208)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x15ed)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x156a)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1900)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x14f7)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1a7b)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1af4)) FAIL;
 if(Ov002_SlotHasEffect(a,b,0x1af5)) FAIL;
 if(Ov002_SlotHasEffectValue(a,b,0x1819,0)) FAIL;
 if(Ov002_SlotHasEffectValue(a,b,0x1890,1)) FAIL;
 if(Ov002_SlotHasEffect(a,11,0x15ff) && !Ov002_SlotHasEffect(a,b,0x15ff)) FAIL;
 if(Ov002_SlotHasEffect(a,11,0x195b)) {
  if(slot->card.index*2+slot->card.player!=Ov002_GetSlotEffectValue(a,11,0x195b)) FAIL;
 }
 if(Ov002_SlotHasEffectKind(a,11,0x1a02,2)) FAIL;
 if(b1<=0 && Ov002_SlotHasEffect(a,11,0x1a0d)) FAIL;
 switch(id) {
 case 0xfa6: case 0xfa7:
  if(!Ov002_SlotHasEffect(a,b,0x175b) && Ov002_SlotHasEffect(a,11,0x175b)) FAIL;
  if(Ov002_SlotHasEffect(a,11,0x15e0) == 0) break;
  FAIL;
 case 0xff8:
  if(Ov002_SlotHasEffect(a,11,0x17f6) == 0) break;
  FAIL;
 case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x1563: case 0x1564: case 0x1565: case 0x1566:
  if(face && BLOCKED) FAIL;
  break;
 case 0x1622:
  if(face) {
   if(Ov002_CountFieldCardsIncludingBattle(a)>1) FAIL;
   if(self->handCount == 0) break;
   FAIL;
  }
  break;
 case 0x1636: case 0x1639:
  if(id==slot->card.id) FAIL;
  break;
 case 0x16c9: case 0x16cb: case 0x19c8:
  if(Ov002_SlotHasEffect(a,b,0xfb6) == 0) break;
  FAIL;
 case 0x161b:
  if(face && BLOCKED) FAIL;
  break;
 case 0x17c7: case 0x17c8:
  if(face && (((FLAGS>>16)&1) || ((FLAGS>>18)&1))) FAIL;
  break;
 }
 if(!Ov002_HasDirectAttackBlocker(other) && !Ov002_PassesDirectAttackRestrictions(a,b)) FAIL;
 if(mode) {
  if(b2<=0 && Ov002_CountSpellTrapsBelowCounterLimit(other,0x1102)) FAIL;
  if(kind!=7 && Ov002_CountEffectiveSlotLinksById(a,b,0x130e)) FAIL;
  if(attack>=0x5dc && Ov002_CountActiveCardsExceptSides(0x134a,a,m1)) FAIL;
  if(kind==10 && b2<=0 && Ov002_CountActiveCardsOf(other,0x12e0,-1)) FAIL;
  if(Ov002_SlotHasEffect(a,b,0x12d1)) FAIL;
  if(Ov002_CountActiveCardsExceptSides(0x14d1,a,m1) && BLOCKED) {
   if(kind==(int)self->slots[10].counter) FAIL;
   if(kind==(int)gOv002_Duel.players[other&1].slots[10].counter) FAIL;
  }
  if((m2&1)<=0 && Ov002_CountEnabledCardsWithCounter(a,0x1358,kind)) FAIL;
  if(c2<=0 && Ov002_CountEnabledCardsWithCounter(other,0x1358,kind)) FAIL;
  if(c2<=0 && Ov002_CountActiveCardsOf(other,0x1a19,-1)) {
   int i;
   for(i=1;i<=6;i++) {
    if(((card.flags>>i)&1u) && Ov002_CountEnabledCardsWithCounter(other,0x1a19,i)) FAIL;
   }
  }
  if(attack>=0x76c && Ov002_CountActiveCards(0x1523)) FAIL;
  if(Ov002_SlotHasEffect(a,b,0x182c)) FAIL;
  if(Ov002_SlotHasEffect(a,11,0x1886)) FAIL;
  if(Ov002_SlotHasCurrentTurnEffect(a,11,0x172d)) FAIL;
  switch(id) {
  case 0x1441: if(face == 0) break; FAIL;
  case 0x14db: if(!face) break; if(Ov002_CountFaceUpMonstersOfTypeExcept(a,1,b) != 0) break; FAIL;
  case 0x1813: case 0x1815: case 0x195a: FAIL;
  case 0x1aa0: if(Ov002_SlotHasEffect(a,b,0xfb6) != 0) FAIL; break;
  }
 }
 if(mode) {
  int cost=0;
  if(face) {
   switch(id) {
   case 0x11cd: case 0x18a4: cost=1000; break;
   case 0x127d: case 0x127e: case 0x127f: case 0x12a5: cost=500; break;
   case 0x128f: case 0x12a0:
    if(!Ov002_CountTributableMonstersExcept(a,(unsigned short)((unsigned char)a|((unsigned char)b<<8)))) return 0;
    break;
   }
  }
  if(b2<=0) {
   int count=Ov002_CountActiveCardsOf(other,0x131d,-1);
   if(self->deckCount < (u32)count) FAIL;
  }
  {
   int v=Ov002_CountActiveCardsExceptSides(0x1320,a,m1);
   int threshold=v*500+cost;
   if(self->lifePoints<=threshold) FAIL;
  }
 }
 return 1;
cannot_use:
 if (a == gOv002_DuelInfo[1]) gOv002_Duel.unk1d80=0x13;
 return 0;
}
