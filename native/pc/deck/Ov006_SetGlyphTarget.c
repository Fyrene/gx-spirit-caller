#include "game/ov006_core.h"

/* The DS copy spanned thirteen words. The host text includes three
 * native pointers, including the drawing callback. */
int Ov006_SetGlyphTarget(Glyphs *glyphs, TextState *text, char *tiles) {
    glyphs->text = *text;
    glyphs->tiles = tiles;
    return 1;
}
