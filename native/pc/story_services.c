#include "game/ov000_story.h"
#include <nitro/std.h>
#include <string.h>

char *STD_CopyString(char *dst, const char *src) { return strcpy(dst, src); }
char *STD_ConcatenateString(char *dst, const char *src) { return strcat(dst, src); }

extern int story_file_exists(const char *);
int File_Exists(const char *path) { return story_file_exists(path); }

u16 gOv000_BackgroundColours[256], gOv000_ShiftedColours[256];
/* Relocated filename formats from the EUR background tables. */
const char gOv000_BlackBackground[] = "bg2d/blackBG.LZ5bg";
const SpecialBackgroundFormats gOv000_SpecialBackgroundFormats = {{
    "", "BustupBG/map_gools_bg.LZ5bg", "BustupBG/map_mariku_bg.LZ5bg", "BustupBG/map03_02e.LZ5bg",
    "BustupBG/map03_%02de%d.LZ5bg", "BustupBG/b_bg%02d.LZ5bg"
}};
const BackgroundFormats gOv000_BackgroundFormats = {{
    "BustupBG/b_bg%02d_%x.LZ5bg", "BustupBG/b_bg%03d_%x.LZ5bg",
    "BustupBG/b_bg%02d.LZ5bg", "BustupBG/b_bg%03d.LZ5bg",
    "BustupBG/b_bg%02d_%02d_%x.LZ5bg", "BustupBG/b_bg%03d_%02d_%x.LZ5bg",
    "BustupBG/b_bg%02d_%02d.LZ5bg", "BustupBG/b_bg%03d_%02d.LZ5bg",
    "BustupBG/map03_%02d.LZ5bg", "BustupBG/map%02d_%02d%x%d.LZ5bg",
    "BustupBG/map%02d_%02d%x.5pl", "BustupBG/map03_%02d.5pl", "BustupBG/map%02d_%02d%x%d.5pl"
}};

/* Text_StartTyping and Text_UpdateTyping, with native text, tile and
 * callback pointers. The callback owns both cursor advancement and rest. */
void Text_StartTyping(TextState *t, char *text, char *tiles, int x, int y, int size, TextDraw draw) {
    t->rest = text;
    t->startX = x;
    t->y = y;
    t->startY = y;
    t->tiles = tiles;
    t->size = size;
    t->draw = draw;
}
int Text_UpdateTyping(TextState *t) {
    if (!t->rest)
        return 1;
    if (t->timer-- == 0) {
        t->timer = t->delay;
        if (t->draw) {
            t->draw(t, t->rest, t->tiles, t->startX, t->y, t->size);
            t->cursor = t->x - t->startX;
            if (t->rest && !*t->rest)
                t->rest = NULL;
        }
    }
    return 0;
}
