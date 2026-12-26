#include "field_menu.h"
extern int Sound_PlayEffect(int id, int b, int c, int d);

void func_ov002_022a8668(PcFieldMenu *menu, int a, int b) {
    menu->phase = 4;
    menu->unk630 = a;
    menu->unk634 = b;
    Sound_PlayEffect(0x31, -1, 0, 1);
}

void func_ov002_022a8084(PcFieldMenu *menu, int side, int kind, int count) {
    pc_chain_mark_add(menu, side, kind, count, Sound_PlayEffect);
}
void func_ov002_022a8190(PcFieldMenu *menu, int count) {
    pc_chain_mark_remove(menu, count, Sound_PlayEffect);
}
