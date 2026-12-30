#pragma once
#include <stddef.h>
/* When A+B contain textures the main engine can switch F+G between
 * its 32 KiB background and OBJ views. Neither view aliases the atlas. */
extern unsigned char host_io[8192], host_obj_tiles[2][0x40000], host_vram[0xa4000];
static inline int pc_fg_background(void) { return host_io[0x245] == 0x81 && host_io[0x246] == 0x89; }
/* A or B at OBJ offset zero can coexist with F+G at BG offset zero.
 * The F+G-only profile reuses OBJ storage when switching their role. */
extern unsigned char host_fg_bg[0x8000];
static inline int pc_main_obj_ab(void) { return host_io[0x240] == 0x82 || host_io[0x241] == 0x82; }
/* VRAMCNT_C selects main BG offset zero while A+B hold textures.
 * The CPU BG aperture and the texture upload aperture must not alias. */
static inline int pc_c_background(void) {
    return host_io[0x242] == 0x81 && host_io[0x240] != 0x81 && host_io[0x241] != 0x81;
}
static inline unsigned char *pc_bg_base(int sub) {
    if (sub)
        return host_vram + 0x80000;
    if (pc_c_background())
        return host_vram + 0x40000;
    if (pc_fg_background())
        return pc_main_obj_ab() ? host_fg_bg : host_obj_tiles[0];
    return host_vram;
}
static inline size_t pc_bg_length(int sub) {
    if (sub || pc_c_background())
        return 0x20000;
    return pc_fg_background() ? 0x8000 : 0x80000;
}
