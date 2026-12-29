/* Ov002_CountUnusedInGraveWithoutPlayerEffect, 0226e80c and 02270184. */
#include "duel.h"
extern int Ov002_SlotHasEffectValue(int, int, int, int);

int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int id)
{
    const Ov002Player *p = &gOv002_Duel.players[player & 1];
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
int Ov002_HasThreeSameTypeTributes(int player, int card) {
    int i;
    int count = 0;
    int bonus = 0;
    int flag = 0;
    Ov002Slot *slot;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    slot = gOv002_Duel.players[player & 1].slots;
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
extern int Card_IsPhantomBeast(int x);
extern int Card_GetCardNeededForSummon(int x);
extern int Ov002_GetSlotLinkKind(int row_sel,int col_idx,int lo_want,int hi_want);
extern int Ov002_GetSlotCardId(int player,int idx);
extern int Ov002_IsZoneUsable(int player,int idx);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTributeForSummon(int a0,int a1,int a2);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int a,int b,int bit);
int Ov002_FilterSummonTribute(int player,int index,int offset) {
 int slot=index+offset;
 unsigned int id;
 int count;
 if(slot>4) return 0;
 if(gOv002_Selection.flag1) {
  if(Ov002_CanTribute(gOv002_Selection.player,player,slot)==0) return 0;
 } else {
  id=gOv002_Selection.card;
  switch(id) {
  case 0x164a: case 0x164b: case 0x164c: case 0x164d: case 0x164e: case 0x164f:
   if(gOv002_Selection.active) {
    int found=0;
    for(count=5;count<10;count++) {
     int side=gOv002_Selection.player;
     const Ov002Slot *item = &gOv002_Duel.players[side&1].slots[count];
     if(Card_GetCardNeededForSummon(gOv002_Selection.card)==item->card.id && item->active) {
      if(Ov002_GetSlotLinkKind(player,slot,side,count)==0) found=1;
     }
    }
    if(!found) return 0;
   }
   break;
  case 0x16ec: case 0x1725: case 0x1729: case 0x1985: case 0x1986: case 0x1b2e: case 0x1b2f:
   if(player!=gOv002_Selection.player) return 0;
   {int v=Ov002_GetSlotType(player,slot); if((unsigned)v!=Card_GetType(id)) return 0;}
   break;
  case 0x194c:
   if(player!=gOv002_Selection.player) {
    if(gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_GetSlotAttack(player,slot)<2000) return 0;
   break;
  case 0x1a40:
   if(player!=gOv002_Selection.player) {
    if(gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
   }
   if(Ov002_SlotHasAttribute(player,slot,Card_GetAttribute(id))==0) return 0;
   break;
  case 0x1a96:
   if(gOv002_Selection.savedCard==id) {
    int side=gOv002_Selection.player;
    if(player!=side) return 0;
    if(side==gOv002_Duel.players[player&1].slots[slot].card.player) return 0;
   }
   break;
  case 0x1b2d:
   if(gOv002_Selection.savedCard==id) {
    if(player!=gOv002_Selection.player) {
     if(gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
    }
    if(Card_IsPhantomBeast(Ov002_GetSlotCardId(player,slot))==0) return 0;
   }
   break;
  }
  if(Ov002_CanTributeForSummon(gOv002_Selection.player,player,slot)==0) return 0;
 }
 {
 count=gOv002_Selection.count;
 if(count==0) {
  if(Ov002_CountFreeMonsterZones(gOv002_Selection.player)==0) {
   if(player!=gOv002_Selection.player || Ov002_IsZoneUsable(player,slot)==0) return 0;
  }
 } else {
  int i;
  for(i=0;i<count;i++) if((u16)((u8)player|((u8)slot<<8))==gOv002_Selection.list[i]) return 0;
 }
 }
 return 0x800;
}
