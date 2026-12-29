#include "game/ov002_duel.h"
struct S {
    char pad[0x5d8];
    int f;
};
extern struct S gOv002_Chain;

extern void Ov002_PlaceSelectedSpellOrTrap(int a, int b, void *c);
extern void Ov002_PayChainEnergyCost(int a);
extern void Ov002_AppendChainReply(unsigned int a, unsigned int b, int c);
extern void Ov002_QueueEffectForEvent(unsigned int a, unsigned int b);

void Ov002_ActivateSelectedHandMonster(int arg) {
    if ((u32)gOv002_Duel.selectedId == 0xfee) {
        Ov002_PlaceSelectedSpellOrTrap(1, 0, 0);
        return;
    }
    gOv002_Chain.f = 1;
    Ov002_PayChainEnergyCost(gOv002_Duel.selectedPlayer);
    if (arg != 0) {
        Ov002_AppendChainReply((((u32)gOv002_Duel.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                ((u32)gOv002_Duel.selectedId & 0xffff),
                            (u32)gOv002_Duel.selectedCopy & 0xffff, arg);
    } else {
        Ov002_QueueEffectForEvent((((u32)gOv002_Duel.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                ((u32)gOv002_Duel.selectedId & 0xffff),
                            (u32)gOv002_Duel.selectedCopy & 0xffff);
    }
    gOv002_Duel.selectionDone = 0;
}
