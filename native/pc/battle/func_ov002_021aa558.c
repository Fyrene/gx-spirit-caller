#include "../attack/stats.h"
#include "game/ov002_duel.h"

struct Summary { int player, slot, mode, packed, id, f14, f18, f1c, f20, type, attr, f2c, f30, f34; };
struct State { int player, other, direct, f0c, f10, f14, f18, slot, otherslot; int pad24[2]; struct Summary result[2]; struct { int value; int pad[4]; } status[2]; };
extern struct State gOv002_Battle;
extern struct Summary gOv002_BattleSides[];
extern int gOv002_DuelInfo[];

extern int Card_IsElementalHero(int);
extern int Card_IsDestinyHero(int);
extern int Card_IsInSet1A90(int);
extern void Ov002_DestroyMatchingEquips(unsigned,int,int,int);
extern void Ov002_UpdateDuelRecordMax(int,int);
extern int Ov002_CountSlotLinksById(int,int,int);
extern int Ov002_CountEnabledSlotLinksById(int,int,int);
extern int Ov002_CountEffectiveSlotLinksById(int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern int Ov002_SumSlotEffectValues(int,int,int);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_GetSlotCardIdBeforeAliases(int,int);
extern int Ov002_IsCardActiveAt(int,int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountActiveCardsExceptSides(int,int,int);
extern int Ov002_CountMonsters(int);
extern int Ov002_GetSpellImmunityMask(int,int);
extern int Ov002_CountEnabledMonsters1A90(void);
extern int Ov002_CountInHandByType(int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern int Ov002_GetBattleStatModifier(int,int);
struct Pair { int attacker, defender; };
void Ov002_ComputeBattleStats(int apply,int cached) {
 Ov002CardStats stats[2];
 int b;
 int a=gOv002_Battle.player;
 struct Summary *mine=&gOv002_BattleSides[a];
 struct Summary *other=&gOv002_BattleSides[1-a];
 b=gOv002_Battle.other;
 struct Pair halves;
 int i,p,s,id;
 int multiplier,boost,onone;
 int bonus,defbonus,totalhalf,basehalf,noadd;
 int sign,obasehalf,ototalhalf,obonus,odefbonus;
 u32 flags,h;
 unsigned head;
 Ov002Node *node;
 struct Summary *out=gOv002_BattleSides;
 Ov002CardStats *st=stats;
 for(i=0;i<2;i++) {
  p=i==a ? gOv002_Battle.player : gOv002_Battle.other;
  s=i==a ? gOv002_Battle.slot : gOv002_Battle.otherslot;
  if(cached) { *st=*pc_battle_stats(p,s); id=st->id; }
  else { Ov002_ComputeCardStats(p,s,st); id=Ov002_GetSlotCardIdBeforeAliases(p,s); }
  out->player=p;
  out->slot=s;
  out->mode=gOv002_Duel.players[p&1].slots[s].value;
  out->packed=gOv002_Duel.players[p&1].slots[s].card.index*2+gOv002_Duel.players[p&1].slots[s].card.player;
  out->id=id;
  out->f14=0;
  out->f18=0;
  out->f1c=0;
  out->f20=0;
  out->type=st->kind;
  out->attr=st->unk10;
  out->f2c=0;
  out->f30=0;
  out->f34=0;
  gOv002_Battle.status[i].value=0;
  st++; out++;
 }
 if(gOv002_Battle.direct) { other->id=0;other->f1c=0;other->f20=0; }
 bonus=0; defbonus=0;
 basehalf=Ov002_CountSlotLinksById(a,gOv002_Battle.slot,0x1381);
 totalhalf=Ov002_CountActiveCardsOf(1-a,0x1905,-1);
 totalhalf+=Ov002_CountActiveCardsOf(a,0x1905,gOv002_Battle.slot);
 halves.attacker=basehalf+totalhalf;
 noadd=0;
 if((stats[a].kind==4 || (stats[a].flags&16)) ? 1 : 0) {
  if(Ov002_CountActiveCards(0x1951)) noadd=1;
 }
 if(Ov002_IsCardActiveAt(a,gOv002_Battle.slot,0x1955)) {
  if(Ov002_CountMonsters(1-a)==2) halves.attacker--;
 }
 flags=gOv002_Duel.players[a&1].slots[gOv002_Battle.slot].flags;
 h=gOv002_Duel.players[a&1].slots[gOv002_Battle.slot].active;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
  switch(mine->id) {
  case 0x13a7: if(cached && gOv002_Duel.players[a&1].lifePoints>2000) bonus+=3000; break;
  case 0x14d7: if(cached) bonus+=Ov002_CountInHandByType(a,1)*1000; break;
  case 0x13aa: if(!gOv002_Battle.direct && cached && other->type==15) {bonus+=2000;defbonus+=2000;} break;
  case 0x14cc: if(!gOv002_Battle.direct && cached && other->type && (u32)other->type==gOv002_Duel.players[a&1].slots[gOv002_Battle.slot].counter) bonus+=1000; break;
  case 0x1643: if(!gOv002_Battle.direct) bonus+=stats[1-a].baseAttack; break;
  case 0x1956: if(mine->mode) {halves.attacker++;stats[a].attack/=2;} break;
  case 0x1aaf: if(Ov002_SlotHasEffect(a,11,mine->id)) {halves.attacker++;stats[a].attack/=2;} break;
  }
  if(cached && !(gOv002_Duel.flags&1)) {
   int n=Ov002_GetBattleStatModifier(mine->id,1);
   if(n!=-1 && n) bonus+=n;
  }
 }
 if(Ov002_SlotHasEffect(a,11,0x1846)) bonus+=Ov002_CountEffectiveSlotLinksById(a,gOv002_Battle.slot,0x1846)*1500;
 if(!gOv002_Battle.direct && Card_IsInSet1A90(other->id)) {
  int n=Ov002_CountCounters1A90(a,gOv002_Battle.slot);
  n=n*Ov002_CountEnabledMonsters1A90()*300;
  bonus-=n;defbonus-=n;
 }
 head=gOv002_Duel.players[a&1].slots[gOv002_Battle.slot].chain;
 if(head) do {
  int kind;
  node=&gOv002_Duel.nodes[head];
  kind=node->pair;head=node->next;
  switch(kind) {
  case 0x1119: if(node->kind==4) {stats[a].attack=0;bonus=0;} break;
  case 0x13a7: if(node->value==1) bonus+=3000; break;
  case 0x13aa: bonus+=2000;defbonus+=2000;break;
  case 0x14cc: bonus+=1000;break;
  case 0x152d: stats[a].attack=2400;noadd=1;break;
  }
 }while(head);
 if(Ov002_SlotHasEffect(0,11,0x1257)) {bonus=-bonus;defbonus=-defbonus;}
 for(i=0;i< -halves.attacker;i++) bonus<<=1;
 for(i=0;i<halves.attacker;i++) bonus=(bonus+1)>>1;
 for(i=0;i<totalhalf;i++) defbonus=(defbonus+1)>>1;
 if(noadd) bonus=0;
 stats[a].attack+=bonus;stats[a].defense+=defbonus;
 if(!gOv002_Battle.direct) {
  obonus=0; odefbonus=0;
  sign=Ov002_SlotHasEffect(0,11,0x1257) ? -1:1;
  obasehalf=Ov002_CountSlotLinksById(b,gOv002_Battle.otherslot,0x1381);
  ototalhalf=Ov002_CountActiveCardsOf(1-b,0x1905,-1);
  ototalhalf+=Ov002_CountActiveCardsOf(b,0x1905,gOv002_Battle.otherslot);
  halves.defender=obasehalf+ototalhalf;
  onone=0;
  if(stats[a].kind==4 || (stats[a].flags&16)) {
   if(Ov002_CountActiveCards(0x1951)) onone=1;
  }
  if(Ov002_IsCardActiveAt(b,gOv002_Battle.otherslot,0x1955)) {
   if(Ov002_CountMonsters(1-b)==2) halves.defender--;
  }
  flags=gOv002_Duel.players[b&1].slots[gOv002_Battle.otherslot].flags;
  h=gOv002_Duel.players[b&1].slots[gOv002_Battle.otherslot].active;
  h &= ~((flags>>6)&1);
  if(h & ~(((flags>>1)|(flags>>2))&1)) {
   switch(other->id) {
   case 0x13a7: if((cached && gOv002_Duel.players[b&1].lifePoints>2000) || Ov002_SlotHasEffectValue(b,gOv002_Battle.otherslot,other->id,1)) obonus+=3000;break;
   case 0x13aa: if((cached && mine->type==15) || Ov002_SlotHasEffect(b,gOv002_Battle.otherslot,other->id)) {obonus+=2000;odefbonus+=2000;}break;
   case 0x14cc: if((cached && mine->type && (u32)mine->type==gOv002_Duel.players[b&1].slots[gOv002_Battle.otherslot].counter) || Ov002_SlotHasEffect(b,gOv002_Battle.otherslot,other->id)) obonus+=1000;break;
   case 0x1643: if(!gOv002_Battle.direct) obonus+=stats[a].baseAttack;break;
   case 0x1a78: if(cached) other->mode=1;break;
   }
   if(cached && !(gOv002_Duel.flags&1)) {
    int n=Ov002_GetBattleStatModifier(other->id,0);
    if(n!=-1 && n) {
     switch(other->id) {
     case 0x10c6: ototalhalf++;break;
     case 0x1621: stats[a].attack+=200-stats[a].baseAttack;break;
     default: obonus+=n;break;
     }
    }
   }
  }
  obonus+=Ov002_SumSlotEffectValues(b,gOv002_Battle.otherslot,0x1853);
  if(Card_IsInSet1A90(mine->id)) {
   int n=Ov002_CountCounters1A90(b,gOv002_Battle.otherslot);
   n=n*Ov002_CountEnabledMonsters1A90()*300;
   obonus-=n;odefbonus-=n;
  }
  for(i=0;i< -halves.defender;i++) obonus<<=1;
  for(i=0;i<halves.defender;i++) obonus=(obonus+1)>>1;
  for(i=0;i<ototalhalf;i++) odefbonus=(odefbonus+1)>>1;
  if(onone) obonus=0;
  stats[1-a].attack+=sign*obonus;stats[1-a].defense+=sign*odefbonus;
  multiplier=Ov002_CountEffectiveSlotLinksById(a,gOv002_Battle.slot,0x1238);
  multiplier+=Ov002_IsCardActiveAt(a,gOv002_Battle.slot,0x1ac8);
  boost=0;
  {
   int n=multiplier*((stats[1-a].attack+1)>>1);
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].attack+=n;
  }
  if(apply>1) {
   head=gOv002_Duel.players[a&1].slots[gOv002_Battle.slot].chain;
   if(head) do {
    node=&gOv002_Duel.nodes[head];head=node->next;
    if(node->kind==10) {
     int lo=node->pair&255,hi=(node->pair>>8)&255;
     if(Ov002_IsCardActiveAt(lo,hi,0x1238)) {
      Ov002_QueueCardActivation(lo,hi,gOv002_Duel.players[lo&1].slots[hi].card.index*2+gOv002_Duel.players[lo&1].slots[hi].card.player);
     }
    }
   }while(head);
  }
  if(Card_IsElementalHero(mine->id)) {
   int n=Ov002_GetSpellImmunityMask(a,gOv002_Battle.slot);
   if(Ov002_CountActiveCardsExceptSides(0x18ff,a,n)) boost=1;
  }
  if(Card_IsDestinyHero(mine->id)) {
   int n=Ov002_GetSpellImmunityMask(a,gOv002_Battle.slot);
   if(Ov002_CountActiveCardsExceptSides(0x1a66,a,n)) boost=1;
  }
  if(boost && stats[a].attack<stats[1-a].attack) {
   int n=1000;
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].attack+=sign*n;boost=0;
  }
  {
   int n=Ov002_CountEnabledSlotLinksById(b,gOv002_Battle.otherslot,0x159e);
   if(n) {
    if(stats[1-a].attack>1000) {
     if(apply) Ov002_DestroyMatchingEquips(b,gOv002_Battle.otherslot,0x159e,1);
    } else if((mine->mode ? stats[a].defense:stats[a].attack)>=2500) {
     if(n>1 && apply) Ov002_DestroyMatchingEquips(b,gOv002_Battle.otherslot,0x159e,0);
     if(Ov002_CountEffectiveSlotLinksById(b,gOv002_Battle.otherslot,0x159e)) {
      int m;
      n=2500;
      for(i=0;i< -halves.defender;i++) n<<=1;
      for(i=0;i<halves.defender;i++) n=(n+1)>>1;
      stats[1-a].attack+=sign*n;
      m=((n+1)>>1)*multiplier;
      for(i=0;i< -halves.attacker;i++) m<<=1;
      for(i=0;i<halves.attacker;i++) m=(m+1)>>1;
      stats[a].attack+=sign*m;
     }
    }
   }
  }
  if(boost && stats[a].attack<stats[1-a].attack) {
   int n=1000;
   for(i=0;i< -halves.attacker;i++) n<<=1;
   for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
   stats[a].attack+=sign*n;
  }
  {
   int n=Ov002_CountEnabledSlotLinksById(a,gOv002_Battle.slot,0x159e);
   if(n) {
    if(stats[a].attack>1000) {
     if(apply) Ov002_DestroyMatchingEquips(a,gOv002_Battle.slot,0x159e,1);
    } else if((other->mode ? stats[1-a].defense:stats[1-a].attack)>=2500) {
     if(n>1 && apply) Ov002_DestroyMatchingEquips(a,gOv002_Battle.slot,0x159e,0);
     if(Ov002_CountEffectiveSlotLinksById(a,gOv002_Battle.slot,0x159e)) {
      n=2500;
      for(i=0;i< -halves.attacker;i++) n<<=1;
      for(i=0;i<halves.attacker;i++) n=(n+1)>>1;
      stats[a].attack+=sign*n;
     }
    }
   }
  }
 }
 if(stats[a].attack>=1300 && apply) Ov002_DestroyMatchingEquips(a,gOv002_Battle.slot,0x150a,1);
 if(!gOv002_Battle.direct && stats[1-a].attack>=1300 && apply) Ov002_DestroyMatchingEquips(b,gOv002_Battle.otherslot,0x150a,1);
 for(i=0;i<2;i++) {
  gOv002_Battle.result[i].f14=stats[i].baseAttack<0 ? 0:stats[i].baseAttack;
  gOv002_Battle.result[i].f18=stats[i].baseDefense<0 ? 0:stats[i].baseDefense;
  gOv002_Battle.result[i].f1c=stats[i].attack<0 ? 0:stats[i].attack;
  gOv002_Battle.result[i].f20=stats[i].defense<0 ? 0:stats[i].defense;
  if(apply && !cached && gOv002_DuelInfo[1]==gOv002_Battle.result[i].player) Ov002_UpdateDuelRecordMax(0,stats[i].attack);
 }
}
