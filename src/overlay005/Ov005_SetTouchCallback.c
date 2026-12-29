#include "game/ov005_core.h"

void Ov005_SetTouchCallback(TreeList *list, void (*onTouch)(int id, ScrollBarArea *row)) {
    list->onTouch = onTouch;
}

struct SoundEntry;
#ifdef GX_DIRECT
void Ov005_SetScrollCallback(TreeList *list, int (*onScrolled)(void)) {
#else
void Ov005_SetScrollCallback(TreeList *list, struct SoundEntry *(*onScrolled)(void)) {
#endif
    list->onScrolled = onScrolled;
}
