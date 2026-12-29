#include "duel.h"
extern unsigned int Card_GetType(int), Card_GetAttribute(int);
extern int Card_IsToon(int), Card_IsArchfiend(int), Card_IsAmazoness(int), Card_IsThreePartMonsterGroup(int), Card_IsHarpie(int), Card_IsInSet1AD6_1AD7_1AD8(int);
extern int Ov002_GetSlotCardId(int,int), Ov002_GetSpellImmunityMask(int,int), Ov002_GetTrapImmunityMask(int,int);
extern int Ov002_SlotHasEffect(int,int,int), Ov002_GetSlotEffectValue(int,int,int), Ov002_SlotHasEffectValue(int,int,int,int), Ov002_GetSlotLinkKind(int,int,int,int);
extern int Ov002_CountEffectiveSlotLinksById(int,int,int), Ov002_CountEnabledSlotLinksById(int,int,int);
extern int Ov002_CountFaceUpMonstersLinkedToId(int,int), Ov002_CountEffectiveLinksFromPlayer(int,int,int,int), Ov002_IsNormalMonsterInSlot(int,int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int,int,int), Ov002_CountFaceUpMonstersOfAttributeExcept(int,int,int), Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountEnabledLinksFromPlayer(int,int,int,int), Ov002_GetSlotAttack(int,int), Ov002_HasFaceUpToon(int), Ov002_CountMonsters(int), Ov002_IsFieldSpell(int);
extern int Ov002_CountMonstersByFaceAndPosition(int,u16,u16);
#define ACTIVE(f,h) ((h) & ~(((f)>>6)&1) & ~((((f)>>1)|((f)>>2))&1))
int Ov002_CanAttackMonster(int a,int b,int c,int d,int mode) {
 int id1,id2,m1,m2,bit2,bit1;
 int i,count;
 int j;
 int k,l;
 id1=Ov002_GetSlotCardId(a,b);
 id2=Ov002_GetSlotCardId(c,d);
 m1=Ov002_GetSpellImmunityMask(a,b);
 m2=Ov002_GetTrapImmunityMask(a,b);
 if(id2==0) return 0;
 if(Ov002_SlotHasEffect(a,11,0x15ff)) {
  if(!Ov002_GetSlotEffectValue(1-a,11,0x15ff)) return 0;
  if(Ov002_SlotHasEffectValue(c,d,0x15ff,0)) return 0;
 }
 const Ov002Slot *attacker = &gOv002_Duel.players[a&1].slots[b];
 const Ov002Slot *opposing = gOv002_Duel.players[c&1].slots;
 const Ov002Slot *target = &opposing[d];
 if(ACTIVE(attacker->flags,attacker->active)) {
  switch(id1) {
  case 0x14fe: return 0;
  case 0x1505: case 0x1644: case 0x1958:
   if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
   if(Ov002_GetSlotLinkKind(c,d,a,b)) return 0;
   break;
  case 0x1a4e:
   if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
   break;
  case 0x1a79:
   if(attacker->counter) {
    if(!Ov002_GetSlotEffectValue(a,b,0x1505)) return 0;
    if(Ov002_GetSlotLinkKind(c,d,a,b)) return 0;
   }
   break;
  }
 }
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1561)) return 0;
 if(Ov002_CountEffectiveSlotLinksById(a,b,0x1852)) return 0;
 if(Ov002_SlotHasEffect(a,11,0x1669)) return Ov002_SlotHasEffect(c,d,0x1669);
 bit1=m1&2;
 if(bit1<=0 && Ov002_CountFaceUpMonstersLinkedToId(c,0x1318)>0) return Ov002_CountEnabledSlotLinksById(c,d,0x1318);
 bit2=m2&2;
 if(bit2<=0) {
  count=0;
  for(i=0;i<=4;i++) {
   if(opposing[i].card.id && Ov002_SlotHasEffect(c,i,0x17fc)) {
    if(i==d) {count=0; break;}
    count++;
   }
  }
  if(count) return 0;
  if(Ov002_SlotHasEffect(a,11,0x17fd)) return 0;
 }
 {
  for(j=0;j<=4;j++) {
   if(j!=d && opposing[j].card.id && Ov002_CountEffectiveLinksFromPlayer(c,j,0x15ea,c)) return 0;
  }
 }
 if(ACTIVE(target->flags,target->active)) {
  switch(id2) {
  case 0x1753:
   if(Ov002_CountFaceUpMonstersOfType(c,13)) return 0;
   break;
  case 0x1744: case 0x1755: case 0x1756: case 0x1863:
   if(Ov002_CountFaceUpMonstersOfTypeExcept(c,Card_GetType(id2),d)) return 0;
   break;
  case 0x179d: {
   for(k=0;k<=4;k++) {
    if(opposing[k].card.id && opposing[k].active && Ov002_IsNormalMonsterInSlot(c,k) && Ov002_GetSlotLevel(c,k)<=3) return 0;
   }
   break;
  }
  case 0x1b7e:
   if(Ov002_CountFaceUpMonstersOfAttributeExcept(c,Card_GetAttribute(id2),d)) return 0;
   break;
  }
 }
 if(target->active) {
  if(Ov002_GetSlotType(c,d)==10 && Ov002_CountActiveCardsOf(c,0x1703,-1)) return 0;
  if(Card_IsAmazoness(id2) && id2!=0x160f && Ov002_CountActiveCardsOf(c,0x160f,-1)) return 0;
  if(Card_IsArchfiend(id2) && id2!=0x168c && Ov002_CountActiveCardsOf(c,0x168c,-1)) return 0;
  if(Card_IsThreePartMonsterGroup(id2) && id2!=0x18a0 && Ov002_CountActiveCardsOf(c,0x18a0,-1)) return 0;
  if(Ov002_CountEnabledLinksFromPlayer(c,d,0x1980,1-a) && bit2<=0 && Ov002_GetSlotAttack(a,b)>=0x76c) return 0;
  if(Card_IsInSet1AD6_1AD7_1AD8(id2) && Ov002_CountActiveCardsOf(c,0x1aeb,-1)) return 0;
 }
 if(mode) {
  if(ACTIVE(attacker->flags,attacker->active)) {
   switch(id1) {
   case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
    if(Ov002_HasFaceUpToon(c)) {
     if(!target->active || !Card_IsToon(target->card.id)) return 0;
    }
    break;
   }
  }
  if(ACTIVE(target->flags,target->active)) {
   switch(id2) {
   case 0x1399: if(Ov002_CountMonsters(c)>1) return 0; break;
   case 0x13cd: if(Ov002_IsFieldSpell(0x10f4)) return 0; break;
   case 0x164e: return 0;
   case 0x18b6: if(Ov002_CountMonstersByFaceAndPosition(c,0,1)) return 0; break;
   }
  }
  if(target->active) {
   switch(Ov002_GetSlotType(c,d)) {
   case 18: if(Ov002_CountActiveCardsOf(c,0x16ed,d)) return 0; break;
   case 15: if(Ov002_CountActiveCardsOf(c,0x14c6,d)) return 0; break;
   case 19: if(id2!=0x1a2f && Ov002_CountActiveCardsOf(c,0x1a2f,d)) return 0; break;
   }
   if(id2!=0x1a1e && Card_IsHarpie(id2) && Ov002_CountActiveCardsOf(c,0x1a1e,d)) return 0;
   if(id2!=0x1a56 && Ov002_CountActiveCardsOf(c,0x1a56,d)) return 0;
  }
  if(bit1<=0 && Ov002_CountActiveCardsOf(c,0x1777,-1) && Ov002_CountFaceUpCardsOf(c,0x1770)) {
   if(!target->active) return 0;
   if(id2!=0x1770) return 0;
  }
  if(Ov002_CountActiveCardsOf(c,0x18b1,-1) && !target->active && target->value) return 0;
  {
   for(l=0;l<5;l++) {
    if(l!=d && Ov002_GetSlotCardId(c,l)==0x19a4) {
     u32 f=opposing[l].flags;
     if(ACTIVE(f,opposing[l].active) && opposing[l].value) return 0;
    }
   }
  }
  if(bit2<=0 && Ov002_SlotHasEffect(a,11,0x14d4) && !target->active) return 0;
 }
 return 1;
}