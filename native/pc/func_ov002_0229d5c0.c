#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef struct {
    int keys[0x35];
    int vals[0x35];
} Tbl;
typedef struct {
    signed char active, pad, angle, view;
    short status, x, y;
    unsigned short flags;
    int key, fade;
} Node;
typedef struct {
    unsigned int attr;
    unsigned short tile, pad;
} Sprite;
#include "rotation.h"
#include <nitro/fx_mtx.h>
extern unsigned char host_io[8192];
extern int gOv002_CardRotationAffines[];
extern char gOv002_BoardOamManager[];
extern Tbl gOv002_SmallCardCache;
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern int Ov002_AcquireSmallCardTiles(Tbl *tbl, int key);
extern int Ov002_GetCardAnimationDelay(void *arg0);

static inline void set_sprite(Sprite *sprite, int x, int y, unsigned flags, int affine, int tile,
                              int priority) {
    switch (flags) {
    case 0x100:
    case 0x300:
        sprite->attr =
            (y & 255) | (((unsigned)affine << 25) | 0x2000) | 0x80000000 | ((x & 511) << 16) | flags;
        break;
    default:
        sprite->attr = ((x & 511) << 16) | ((y & 255) | 0x2000 | 0x80000000) | flags;
    }
    priority <<= 10;
    sprite->tile = ((unsigned)tile >> 7) | priority;
}

void Ov002_DrawBoardCard(void *ptr) {
    Node *p = ptr;
    unsigned long flags;
    int tile, affine, x, y, priority;
    struct Mtx22 matrix;
    int scaled[4];
    Sprite sprite;
    if (p->active == 0)
        return;
    if (p->view % 8 == 4)
        return;
    x = p->x - 16;
    y = p->y - 16;
    flags = 0;
    affine = 0;
    if (p->angle % 8 == 0 && p->view == (int)((p->flags >> 14) & 1) * 8) {
        switch (p->angle) {
        case 16:
            flags |= 0x30000000;
            break;
        case 8:
            flags |= 0x100;
            x--;
            affine = gOv002_CardRotationAffines[0];
            break;
        case 24:
            flags |= 0x100;
            y--;
            affine = gOv002_CardRotationAffines[1];
            break;
        }
    } else {
        int c;
        unsigned angle = (unsigned)p->angle * 128u;
        MTX_Rot22_(&matrix, pc_sine(angle), pc_cosine(angle));
        c = pc_cosine((p->view & 7) * 256);
        if (c < 0)
            c = -c;
        MTX_ScaleApply22(matrix.m, scaled, 0x1000000 / c, 0x1000);
        flags |= 0x100;
        affine = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, scaled);
    }
    tile = Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, (p->view + 4) % 16 < 8 ? 0 : p->key);
    priority = 2 - (Ov002_GetCardAnimationDelay(p) > 0);
    set_sprite(&sprite, x, y, flags, affine, tile, priority);
    if (p->fade != 0) {
        int a = p->fade - 16;
        if (a < 0)
            a = -a;
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        sprite.tile &= ~0xf000;
        G2x_SetBlendAlpha_(host_io + 0x1050, 0, 0x3f, a, 16 - a);
    }
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
}
