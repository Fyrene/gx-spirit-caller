typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
    u16 pad : 2;
    u16 disabled : 1;
    u16 rest4 : 13;
} Obj;
extern char gOv002_Chain[];
extern char gOv002_HandCounts[];
extern char gOv002_Duel[];
extern int gOv002_PlayerTypes[];
extern char data_ov002_022d016c[];
extern char gOv002_DuelRequestAndReply[];
extern int Ov002_AskYesNo(int x);
extern int Ov002_CanSetSpellOrTrap(int arg0);
extern int Ov002_QueuePlaceSpellOrTrap(int player, int index, int flag);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern void Ov002_RequestChooseHandCard(int arg0, int arg1);
int Ov002_ResolveDustTornado(Obj *self) {
    u32 i;
    int found;
    if (self->disabled) return 0;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        return Ov002_TryDestroyFirstTarget(self) ? 0x7f : 0;
    case 0x7f:
        if (*(u32 *)(gOv002_HandCounts + (self->player & 1) * 0x868) == 0) return 0;
        if (Ov002_CanSetSpellOrTrap(self->player) == 0) return 0;
        found = 0;
        i = 0;
        if (i < *(u32 *)(gOv002_HandCounts + (self->player & 1) * 0x868)) do {
            if (Ov002_CountListableCards(self->player, self->id, i) != 0) {
                found = 1;
                break;
            }
            i++;
        } while (i < *(u32 *)(gOv002_Duel + (self->player & 1) * 0x868 + 0xc));
        if (!found) return 0;
        if (gOv002_PlayerTypes[self->player] == 1) {
            *(int *)(data_ov002_022d016c + 0xd44) = 0;
        } else {
            Ov002_AskYesNo(0x2d);
        }
        return 0x7e;
    case 0x7e:
        if (*(int *)(data_ov002_022d016c + 0xd44) == 0) return 0;
        Ov002_RequestChooseHandCard(self->player, self->id);
        return 0x7d;
    case 0x7d:
        Ov002_QueuePlaceSpellOrTrap(self->player, *(u16 *)(gOv002_DuelRequestAndReply + 0xb0), 0);
        return 0;
    }
    return 0;
}



#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDustTornado)
