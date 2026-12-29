#pragma once
#include "menu.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

union Sprite {
    struct { u32 attr; u16 tile, pad; };
    u32 raw[2];
};

struct CardTiles { int cards[53], tiles[53]; };

extern "C" int NNS_G2dEntryOamManagerOam(void *queue, const void *sprite, int count);
extern "C" u8 gOv002_BoardOamManager[];
static inline void setPosition(Sprite *s, int x, int y) {
    s->attr = (s->attr & 0xfe00ff00) | (y & 255) | ((u32)(x & 511) << 16);
}
static inline void setTile(Sprite *s, int offset) { s->tile = (s->tile & ~0x3ff) | (offset / 128); }
static inline void setAttr(Sprite *s, int x, int y, u32 attr) { s->attr = attr | (y & 255) | ((u32)(x & 511) << 16); }
static inline void setSprite(Sprite *s, int x, int y, u32 attr, int palette, int offset) {
    s->attr = attr | (y & 255) | ((u32)(x & 511) << 16);
    s->tile = palette | (offset / 128);
}
static inline void drawSprite(Sprite *s) { NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, s, 1); }
