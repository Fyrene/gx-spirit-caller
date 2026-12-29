#include "game/ov002_duel.h"

struct Card { u16 id; u16 player:1; u16 slot:5; u16 pad:8; u16 other:1; u16 top:1; u16 pad4:6; u16 index:9; u16 top4:1; };
struct S0220ae74;
struct Ov002Self;
struct F0220bcdc_Self;
struct Self0220;
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff500;

extern int Ov002_CountFreeSpellZones(int arg0);
extern int Ov002_StartOptionalActivation(struct Card *self, void *arg);
/* The original keeps r1 live for 021ff500, 0220b7ac and 0220cdd4.
 * Their C definitions only use the first argument. */
extern int Ov002_CanActivateWithListableCard(S021ff500 *p, int unused1);
extern int Ov002_CanActivateSummonWithSameIdInHand(struct S0220ae74 *self, int arg);
extern int Ov002_CanReviveWaterDragonMaterials(struct Ov002Self *self);
extern int Ov002_CanSummonSourceFromHand(struct F0220bcdc_Self *self, int arg1);
extern int Ov002_CanTributeAllOrUseCopyEffect(struct Self0220 *self);
extern int Ov002_CountFittingSlots(void *self);
int Ov002_StartOptionalAfterCardChecks(struct Card *self, void *arg) {
 switch (self->id) {
 case 0x13e3:
  if (Ov002_CountFreeSpellZones(self->player)==0) return -1;
  if (Ov002_CountFittingSlots(self)==0) return -1;
  break;
 case 0x1445:
  if (gOv002_Duel.players[self->player & 1].deckCount==0) return -1;
  break;
 case 0x17cc: case 0x197d:
  if (Ov002_CanSummonSourceFromHand((struct F0220bcdc_Self *)self,arg != 0)==0) return -1;
  break;
 case 0x190a:
  if (Ov002_CanActivateSummonWithSameIdInHand((struct S0220ae74 *)self,arg != 0)==0) return -1;
  break;
 case 0x1951:
  if (Ov002_CanReviveWaterDragonMaterials((struct Ov002Self *)self)==0) return -1;
  break;
 case 0x197c:
  if (Ov002_CanActivateWithListableCard((S021ff500 *)self, arg != 0)==0) return -1;
  break;
 case 0x1a28:
  if (Ov002_CanTributeAllOrUseCopyEffect((struct Self0220 *)self)==0) return -1;
  break;
 }
 return Ov002_StartOptionalActivation(self,arg);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalAfterCardChecks, 0)
