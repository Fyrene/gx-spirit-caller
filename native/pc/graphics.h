#pragma once
#include "game/scene2d.h"
void pc_upload_field_sprite(const char *path, int tile, int palette, int extended);
#include <stddef.h>
/* 0201e4cc returns an interior pointer when the caller requests sprite
 * metadata. A borrowed view is valid only while the file is alive. */
typedef struct {
    const u8 *data;
    u16 count;
    u8 type, subtype, flags;
} PcSpriteView;
int pc_graphics_load(GraphicsLoadRequest *load, PcSpriteView *view);
int upload_text_map(const GraphicsLoadRequest *load, u16 *output, size_t cells);
unsigned char *pc_main_bg_slot(unsigned slot);
