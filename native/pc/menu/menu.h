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
int Ov002_HandleSliderTouch(PcSliderState *);
void Ov002_HandleDialogTouch(PcMenu *);
void Ov002_HandleDialogKeys(PcMenu *);
void Ov002_OpenCardListDialog(PcMenu *,int);
void pc_open_list(PcMenu *,int);
int pc_sprite_label(char *,unsigned,int,unsigned);
void Ov002_OpenDialog(PcMenu *,int,uintptr_t,unsigned);
void Ov002_RequestDialogClose(void *);
void pc_close_menu(PcMenu *,void (*switch_focus)(int));
void Ov002_InitDuelResults(PcMenu *);
void Ov002_InitDialogButton(PcMenuButton *,int,int,int,int,int);
void Ov002_DrawDialogFrame(PcMenu *,int);
void Ov002_DrawPhaseChoices(PcMenu *);
void Ov002_DrawTypeChoices(PcMenu *);
void Ov002_DrawAttributeChoices(PcMenu *);
void Ov002_BuildCardListIndices(PcMenu *);
void Ov002_MergeSortCardList(PcMenu *,int,int);
void Ov002_SortCardList(PcMenu *,int);
void Ov002_DrawListCardDetails(PcMenu *);
void Ov002_DrawDialogChoice(PcMenu *,int);
int Ov002_IsDialogChoiceEnabled(PcMenu *,int);
void Ov002_DrawDieFaceChoices(PcMenu *);
void Ov002_DrawReplyFrame(PcMenu *,int);
void Ov002_DrawDialogText(PcMenu *,uintptr_t);
int Ov002_MeasureLongestReply(PcMenu *);
void pc_menu_plain_text(char *,size_t,const char *);
PcMenu *pc_menu_state(void);
PcSliderState *pc_menu_slider(PcMenu *menu);
void pc_draw_menu_slider(PcMenu *menu);
void Ov002_DrawDialog(PcMenu *);
void Ov002_DrawDialogCursor(PcMenu *);
void Ov002_LoadDialogCursor(PcMenu *);
void Ov002_DrawDialogButton(PcMenuButton *);
void Ov002_GetDialogButtonCentre(PcMenuPoint *, PcMenuButton *);
void Ov002_DrawCardListStrip(PcMenu *menu);
void Ov002_GetDialogChoicePosition(PcMenuPoint *out, PcMenu *menu, int index);
int Ov002_GetDisplayedListCardId(PcMenu *menu, int index);
int Ov002_GetDisplayedListCardFlags(PcMenu *menu, int index);
int Ov002_GetDisplayedListCardArea(PcMenu *menu, int index);
int Ov002_GetDisplayedListSelectionOrder(PcMenu *menu, int index);
void Ov002_LoadCardListSprites(PcMenu *menu);
#ifdef __cplusplus
}
#endif
