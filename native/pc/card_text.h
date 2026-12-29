#pragma once
#include <stdint.h>
#include "game/scene2d.h"

/* Shared by the text engine and the duel HUD. Keep the scalar prefix
 * compatible with the remaining layer and tile adapters. The text cursor
 * is native, never embedded in a serialized record. */
typedef struct {
    int active, id, width, start, end, phase, more, x, y;
    int enabled, mode, dirty;
    TextState description;
    int ticks, background, foreground;
} PcCardText;
int CardText_Draw(void);
extern PcCardText gCardText;
PcCardText *CardText_GetState(void);
void CardText_Init(int background, int foreground);
void CardText_SetVisible(int active);
void CardText_SetView(int mode);
int CardText_IsEnabled(void);
int CardText_HasMore(void);
int CardText_Update(void);
void CardText_StartPage(int next);
void CardText_TurnPage(void);
void pc_start_page(PcCardText *state, unsigned char *tiles, int next);

typedef struct {
    void *(*map)(int layer);
    void (*language)(int);
    void (*draw_name)(void);
    void (*draw_data)(void);
    void (*start_page)(int);
} PcCardTextRender;
void pc_set_card(PcCardText *state, int card, int language, const PcCardTextRender *render);
void pc_card_indicator(uint16_t *map, int ticks, int enabled);
void CardText_SetCard(int card);
void CardText_DrawPageIndicator(int enabled);
const unsigned short *pc_text_palette(void);
void CardText_DrawData(void);
void CardText_DrawName(void);
char *Card_GetRubyName(int);
void CardText_LoadAttributePicture(int);
void CardText_LoadIconPicture(int);
void CardText_LoadEffectPicture(int,int);
