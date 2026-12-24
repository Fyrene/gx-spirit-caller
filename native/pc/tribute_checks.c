/* Ov002_CountUnusedInGraveWithoutPlayerEffect, 0226e80c and 02270184. */
#include "duel.h"
extern int Ov002_SlotHasEffectValue(int, int, int, int);

int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int id)
{
    const Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
    int count = 0;
    for (u32 i = 0; i < p->graveCount; ++i) {
        const Ov002CardWord *card = &p->grave[i];
        if (id == card->id && !card->used &&
            !Ov002_SlotHasEffectValue(player, 11, id, card->player + 2 * card->index))
            ++count;
    }
    return count;
}

#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTributeForSummon(int a, int b, int c);
extern int Ov002_CountsAsTwoTributes(int a, int b, int c, int d);
extern int Ov002_GetSlotType(int player, int slot);
int func_ov002_0226e80c(int player, int card) {
    int i;
    int count = 0;
    int bonus = 0;
    int flag = 0;
    Ov002Slot *slot;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    slot = data_ov002_022cf16c.players[player & 1].slots;
    for (i = 0; i < 5; i++, slot++) {
        if (slot->card.id != 0 && Ov002_CanTributeForSummon(player, player, i) != 0) {
            int value = Ov002_GetSlotType(player, i);
            if ((unsigned)value == Card_GetType(card)) {
                count++;
                if (Ov002_CountsAsTwoTributes(player, card, player, i) != 0) bonus++;
                if (Ov002_IsZoneUsable(player, i) != 0) flag = 1;
            }
        }
    }
    if (flag == 0 && Ov002_FindFreeMonsterZone(player) == 0) return 0;
    return count + bonus >= 3;
}
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"


extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_0202f500(int x);
extern int func_02031838(int x);
extern int func_ov002_021b34f4(int row_sel,int col_idx,int lo_want,int hi_want);
extern int Ov002_GetSlotCardId(int player,int idx);
extern int Ov002_IsZoneUsable(int player,int idx);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTributeForSummon(int a0,int a1,int a2);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int a,int b,int bit);
int func_ov002_02270184(int player,int index,int offset) {
 int slot=index+offset;
 unsigned int id;
 int count;
 if(slot>4) return 0;
 if(data_ov002_022cd300.flag1) {
  if(Ov002_CanTribute(data_ov002_022cd300.player,player,slot)==0) return 0;
 } else {
  id=data_ov002_022cd300.card;
  switch(id) {
  case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
   if(data_ov002_022cd300.active) {
    int found=0;
    for(count=5;count<10;count++) {
     int side=data_ov002_022cd300.player;
     const Ov002Slot *item = &data_ov002_022cf16c.players[side&1].slots[count];
     if(func_02031838(data_ov002_022cd300.card)==item->card.id && item->active) {
      if(func_ov002_021b34f4(player,slot,side,count)==0) found=1;
     }
    }
    if(!found) return 0;
   }
   break;
  case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
   if(player!=data_ov002_022cd300.player) return 0;
   {int v=Ov002_GetSlotType(player,slot); if((unsigned)v!=Card_GetType(id)) return 0;}
   break;
  case 0x194c:
   if(player!=data_ov002_022cd300.player) {
    if(data_ov002_022cf16c.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_GetSlotAttack(player,slot)<2000) return 0;
   break;
  case 0x1a40:
   if(player!=data_ov002_022cd300.player) {
    if(data_ov002_022cf16c.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_SlotHasAttribute(player,slot,Card_GetAttribute(id))==0) return 0;
   break;
  case 0x1a96:
   if(data_ov002_022cd300.savedCard==id) {
    int side=data_ov002_022cd300.player;
    if(player!=side) return 0;
    if(side==data_ov002_022cf16c.players[player&1].slots[slot].card.player) return 0;
   }
   break;
  case 0x1b2d:
   if(data_ov002_022cd300.savedCard==id) {
    if(player!=data_ov002_022cd300.player) {
     if(data_ov002_022cf16c.players[player&1].slots[slot].active==0) return 0;
    }
    if(func_0202f500(Ov002_GetSlotCardId(player,slot))==0) return 0;
   }
   break;
  }
  if(Ov002_CanTributeForSummon(data_ov002_022cd300.player,player,slot)==0) return 0;
 }
 {
 count=data_ov002_022cd300.count;
 if(count==0) {
  if(Ov002_CountFreeMonsterZones(data_ov002_022cd300.player)==0) {
   if(player!=data_ov002_022cd300.player || Ov002_IsZoneUsable(player,slot)==0) return 0;
  }
 } else {
  int i;
  for(i=0;i<count;i++) if((u16)((u8)player|((u8)slot<<8))==data_ov002_022cd300.list[i]) return 0;
 }
 }
 return 0x800;
}
