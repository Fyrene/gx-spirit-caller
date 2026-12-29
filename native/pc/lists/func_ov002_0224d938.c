#include "game/ov002_duel.h"

struct Command {
 u16 id;
 u16 side:1; u16 slot:5; u16 pad1:6; u16 mode:2; u16 pad2:2;
 u16 pad3:6; u16 value:9; u16 pad4:1;
 int rest[4];
};

extern unsigned int Card_GetIcon(int id);
extern int Ov002_MeetsEquipRules(void *self, int player, int idx);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForGraveEquipsForSlot(int player, int unused, int idx) {
    (void)unused;
 struct Command cmd;
 int *z = (int *)&cmd;
 unsigned int i = 0;
 int id;
 z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
 cmd.side=(u16)player;
 cmd.slot=11;
 cmd.mode=0;
 if (i < gOv002_Duel.players[player & 1].graveCount) {
  do {
   id=gOv002_Duel.players[player & 1].grave[i].id;
   if (Card_GetIcon(id)==3) {
    cmd.id=id;
    cmd.value=(u16)(gOv002_Duel.players[player & 1].grave[i].index*2+gOv002_Duel.players[player & 1].grave[i].player);
    if (Ov002_MeetsEquipRules(&cmd,player,idx)==1)
     Ov002_AddToCardList(player,14,i);
   }
   i++;
  } while (i<gOv002_Duel.players[player & 1].graveCount);
 }
}
