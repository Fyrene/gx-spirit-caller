#include "game/ov006_core.h"

int Ov006_InitPopup(Popup *popup) {
    (void)popup;
    Fill32(0, &gOv006_Popup, sizeof(Popup));
    return 1;
}
