#include "menu.h"
#include "card_focus.h"

void Ov002_RequestDialogClose(void *menu) {
    pc_close_menu(menu, Ov002_SetCardTextView);
}
