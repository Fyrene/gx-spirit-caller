#include "field_menu.h"
extern int Sound_PlayEffect(int id, int b, int c, int d);

void func_ov002_022a8668(PcFieldMenu *menu, int a, int b) {
    menu->phase = 4;
    menu->unk630 = a;
    menu->unk634 = b;
    Sound_PlayEffect(0x31, -1, 0, 1);
}
