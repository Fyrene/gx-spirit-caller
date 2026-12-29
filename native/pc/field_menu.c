#include "field_menu.h"
extern int Sound_PlayEffect(int id, int b, int c, int d);

void Ov002_StartAttackArrow(PcFieldMenu *menu, int a, int b) {
    menu->phase = 4;
    menu->unk630 = a;
    menu->unk634 = b;
    Sound_PlayEffect(0x31, -1, 0, 1);
}

void Ov002_AddChainLinkDisplay(PcFieldMenu *menu, int side, int kind, int count) {
    pc_chain_mark_add(menu, side, kind, count, Sound_PlayEffect);
}
void Ov002_StartResolvingLinkDisplay(PcFieldMenu *menu, int count) {
    pc_chain_mark_remove(menu, count, Sound_PlayEffect);
}
