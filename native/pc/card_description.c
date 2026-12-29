#include "text_scratch.h"
#include "card_text.h"
#include <stdio.h>
#include <stdlib.h>
extern unsigned char host_io[];
extern int Link_GetKind(void), Link_GetSignalStrength(void);
extern int Layer_GetPlaneBit(int), Layer_IsOnSubEngine(int);
extern void *func_0201d4b4(int), *func_0201d530(int);
extern char *Card_GetTypeName(int), *Card_GetKindName(int), *DialogText_Get(int);
extern unsigned Card_GetType(int), Card_GetKind(int);
extern int Card_IsMonster(int);
extern char gCardUnknownTypeName[], gCardTextTypeLineFormat[];
extern void *Card_ReadText(int);
int gTextReadBuffer[256];

/* EUR CardText_Draw. The original text object starts at gCardText+0x30.
 * Its Y endpoint, flags and remaining string are the page state itself. */
int CardText_Draw(void) {
    PcCardText *card = &gCardText;
    if (!card->active)
        return 0;
    u16 *map = func_0201d4b4(card->background);
    if (Link_GetKind()) {
        int tile = (Link_GetSignalStrength() * 4 + 1) | 0x5000;
        map[30] = tile;
        map[31] = tile + 1;
        map[62] = tile + 2;
        map[63] = tile + 3;
    }
    u8 *planes = host_io + (Layer_IsOnSubEngine(card->background) ? 4096 : 0) + 1;
    int bg = Layer_GetPlaneBit(card->background), fg = Layer_GetPlaneBit(card->foreground);
    if (!card->enabled) {
        *planes = (*planes & ~fg) | bg;
        return 0;
    }
    *planes |= bg | fg;
    if (card->width > card->start) {
        int end = card->end <= card->width ? card->end : card->width;
        end = end - card->start + 7;
        if (end < 0)
            end = 0;
        int tile = end / 8 + 17;
        for (int row = 0; row < 3; row++, tile += 64)
            for (int x = 0; x < card->start / 8; x++)
                map[row * 32 + x] = x + tile;
    }
    char *tiles = (char *)func_0201d530(card->foreground) + 0x24e0;
    TextState *text = &card->description;
    switch (card->phase) {
    case 1:
        card->phase++;
        break;
    case 2: {
        char *rest = card->more ? text->rest : NULL;
        Text_InitArea(text, 19, 19);
        text->y = 4;
        if (rest && *rest) {
            text->flags |= TEXT_ONE_LINE;
            text->rest = rest;
        } else {
            if (Card_IsMonster(card->id)) {
                unsigned type = Card_GetType(card->id), kind = Card_GetKind(card->id);
                char line[64];
                int n = snprintf(line, sizeof line, gCardTextTypeLineFormat, DialogText_Get(0x20d),
                                 type ? Card_GetTypeName(type) : gCardUnknownTypeName, Card_GetKindName(kind),
                                 DialogText_Get(0x20e));
                if ((unsigned)n >= sizeof line)
                    abort();
                Text_DrawWithOutline(text, line, tiles, 2, 4, 12);
            }
            text->flags |= TEXT_ONE_LINE;
            text->rest = Card_ReadText(card->id);
        }
        u16 *fgmap = func_0201d4b4(card->foreground);
        Text_WriteMap(text, fgmap + 0x6c, 0x127, 1);
        card->phase++;
        break;
    }
    case 3:
        Text_DrawWithOutline(text, text->rest, tiles, 2, text->y, 12);
        if (Text_IsFinished(text))
            card->phase = 0;
        else if (text->y > 140) {
            card->more = 1;
            card->phase = 0;
        }
        break;
    }
    CardText_DrawPageIndicator(card->more);
    return 1;
}
