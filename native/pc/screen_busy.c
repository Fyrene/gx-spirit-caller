#include "field_draw.h"
#include "board_message.h"
#include "life_hud.h"
extern int Ov002_IsDialogBlocking(int *p);
extern int Ov002_IsDuelBannerActive(int *p);
extern int Ov002_IsBoardBusy(char *self);
extern int Ov002_AreBoardCardsMoving(char *self);
extern int Ov002_IsDuelStatusBusy(void *arg0);
extern char gOv002_BoardView[];
extern BoardMessage gOv002_DuelEffects;
extern unsigned short gOv002_ActionMenu;
extern int gOv002_Dialog[];

int Ov002_IsScreenCommandBusy(int arg) {
    switch (arg) {
    case 0: case 18: case 21: case 25:
        return Ov002_AreBoardCardsMoving(gOv002_BoardView);
    case 16:
        return Ov002_AreBoardCardsMoving(gOv002_BoardView) || gOv002_DuelEffects.mode == 0x15;
    case 3:
        return gOv002_ActionMenu;
    case 49: case 50:
        return Ov002_IsDialogBlocking(gOv002_Dialog);
    case 13: case 14:
        return Ov002_IsDuelStatusBusy(&gOv002_DuelStatus);
    case 4: case 5:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || Ov002_IsDuelStatusBusy(&gOv002_DuelStatus);
    case 1:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || gOv002_DuelEffects.mode == 0x1a;
    case 2:
        return Ov002_IsDuelStatusBusy(&gOv002_DuelStatus) || gOv002_DuelEffects.mode == 0x1b;
    case 32:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || gOv002_DuelEffects.mode == 5;
    case 29:
        return gOv002_DuelEffects.mode == 0xa;
    case 30:
        return gOv002_DuelEffects.mode == 3;
    case 28:
        return gOv002_DuelEffects.mode == 4;
    case 34:
        return gOv002_DuelEffects.mode == 6;
    case 33:
        return gOv002_DuelEffects.mode == 8;
    case 31:
        return gOv002_DuelEffects.mode == 9;
    case 26:
        return Ov002_AreBoardCardsMoving(gOv002_BoardView) || gOv002_DuelEffects.mode == 0xb;
    case 24:
        return Ov002_AreBoardCardsMoving(gOv002_BoardView) || gOv002_DuelEffects.mode == 0xc;
    case 35:
        return gOv002_DuelEffects.mode == 0xe;
    case 37:
        return gOv002_DuelEffects.mode == 0xd;
    case 19:
        return gOv002_DuelEffects.mode == 0x14;
    case 39:
        return gOv002_DuelEffects.mode == 0x16;
    case 12:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || gOv002_DuelEffects.mode == 2;
    case 51: case 52:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || gOv002_DuelEffects.mode == 1;
    case 53:
        return gOv002_DuelEffects.mode == 0x10;
    case 48: case 61:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state);
    case 55:
        return gOv002_DuelEffects.mode == 0x18;
    case 56:
        return gOv002_DuelEffects.mode == 0x17;
    case 57:
        return gOv002_DuelEffects.mode == 0x19;
    case 58:
        return gOv002_DuelEffects.mode == 0x11;
    case 59:
        return gOv002_DuelEffects.mode == 0x12;
    case 60:
        return gOv002_DuelEffects.mode == 0x13;
    case 6:
        return gOv002_DuelEffects.mode == 0xf;
    case 47:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner.state) || Ov002_IsBoardBusy(gOv002_BoardView);
    case 42: case 45:
        return gOv002_DuelEffects.mode == 7;
    default:
        return Ov002_IsBoardBusy(gOv002_BoardView);
    }
}
