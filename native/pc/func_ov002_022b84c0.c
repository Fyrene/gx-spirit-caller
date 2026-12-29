#include <string.h>
typedef struct {
    unsigned short side : 1, slot : 5, index : 8, rest : 2;
} Card;
typedef union {
    Card b;
    unsigned short raw;
} CardValue;
extern char data_ov002_022d1910[];
extern char gOv002_BoardView[];
extern short gOv002_PictureIndexByArea[][3];
int pc_focus_kind(void) {
    CardValue c;
    int kind;
    char *base = gOv002_BoardView;
    memcpy(&c.raw, data_ov002_022d1910 + 0x90, sizeof c.raw);
    if (c.b.slot == 11) {
        int first;
        memcpy(&first, base + c.b.side * 0xcc + 0x488, sizeof first);
        kind = (c.b.index - first) % 3;
    } else {
        kind = gOv002_PictureIndexByArea[c.b.slot][0];
    }
    return kind;
}

int Ov002_GetCardPictureOffsets(void *p, int *x, int *y) {
    (void)p;
    switch (pc_focus_kind()) {
    case 0:
    default:
        *x = 0x17000;
        *y = 0;
        break;
    case 1:
        *x = 0x16000;
        *y = 0x1500;
        break;
    case 2:
        *x = 0x15000;
        *y = 0xeb00;
        break;
    }
    return 1;
}
