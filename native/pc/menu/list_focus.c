#include "menu.h"
extern void Ov002_ToggleCardText(void *);
extern unsigned short gOv002_ActionMenu[];

void Ov002_OpenCardListDialog(PcMenu *menu, int kind) {
    pc_open_list(menu, kind);
    Ov002_ToggleCardText(gOv002_ActionMenu);
}
