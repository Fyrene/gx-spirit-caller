#pragma once
#include <stdint.h>
#include <stddef.h>

typedef struct {
    int f0, f4, kind, x, y, offset, state, value;
} PcMenuButton;

/* 022d11bc. The two arrays are native pointers. Keep everything after
 * them in the same typed prefix in update, hit testing and drawing. */
typedef struct {
    int active, mode;
    uint32_t bits;
    int mask, choice, selection, invalid, cancel, index, count;
    int scroll, f2c, row, f34, fade, f3c, f40, closing, redraw;
    int total, f50, f54, f58, f5c, cursor, sort;
    int *entries;
    int *scratch;
    int *ids;
    uint16_t palette[16];
    union {
        char work[256];
        uint16_t icons[128];
    };
    int options;
    PcMenuButton buttons[3];
} PcMenu;

typedef struct {
    int x, y;
    int unkC, choice, mode, value, selected, unk20;
    uint8_t active, reserved[3];
    int extent, offset, min, max;
    uint8_t enabled, padding[3];
    int position, start, end, page;

} PcSliderState;
typedef struct {
    int x, y;
} PcMenuPoint;

#ifdef __cplusplus
extern "C" {
#endif
int func_ov002_022afcf0(PcSliderState *);
void func_ov002_022a19a8(PcMenu *);
void func_ov002_022a1e60(PcMenu *);
void func_ov002_022ac2fc(PcMenu *,int);
void pc_open_list(PcMenu *,int);
int pc_sprite_label(char *,unsigned,int,unsigned);
void func_ov002_0229f9a4(PcMenu *,int,uintptr_t,unsigned);
void func_ov002_0229f788(void *);
void pc_close_menu(PcMenu *,void (*switch_focus)(int));
void func_ov002_022b1570(PcMenu *);
void func_ov002_0229f088(PcMenuButton *,int,int,int,int,int);
void func_ov002_022a04b0(PcMenu *,int);
void func_ov002_022a0654(PcMenu *);
void func_ov002_022a07f4(PcMenu *);
void func_ov002_022a096c(PcMenu *);
void func_ov002_022ac0c0(PcMenu *);
void func_ov002_022ac8f0(PcMenu *,int,int);
void func_ov002_022ac9ec(PcMenu *,int);
void func_ov002_022ac67c(PcMenu *);
void func_ov002_022a10fc(PcMenu *,int);
int func_ov002_022a0f8c(PcMenu *,int);
void func_ov002_022a0ac4(PcMenu *);
void func_ov002_022a0d10(PcMenu *,int);
void func_ov002_022a0e60(PcMenu *,uintptr_t);
int func_ov002_022a0c1c(PcMenu *);
void pc_menu_plain_text(char *,size_t,const char *);
PcMenu *pc_menu_state(void);
PcSliderState *pc_menu_slider(PcMenu *menu);
void pc_draw_menu_slider(PcMenu *menu);
void func_ov002_022a2f58(PcMenu *);
void func_ov002_022a2b2c(PcMenu *);
void func_ov002_0229f7e8(PcMenu *);
void func_ov002_0229f41c(PcMenuButton *);
void func_ov002_0229f354(PcMenuPoint *, PcMenuButton *);
void func_ov002_022ad7e4(PcMenu *menu);
void func_ov002_022a2a40(PcMenuPoint *out, PcMenu *menu, int index);
int func_ov002_022abf88(PcMenu *menu, int index);
int func_ov002_022abfc0(PcMenu *menu, int index);
int func_ov002_022abff4(PcMenu *menu, int index);
int func_ov002_022ac028(PcMenu *menu, int index);
void func_ov002_022ac03c(PcMenu *menu);
#ifdef __cplusplus
}
#endif
