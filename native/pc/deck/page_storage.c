#include "game/ov006_core.h"
#include "game/ov006_tables.h"
#include "card.h"
#include <string.h>

ModelView gOv006_ModelView;
CardInfo gOv006_CardInfo;
Dialog gOv006_Dialog;
Drag gOv006_Drag;
Glyphs gOv006_Glyphs;

#define PATH(type, name, address, value) type gOv006_##name[] = value;
#include "paths.inc"
#undef PATH

int pc_check_deck_paths(void) {
    unsigned char bytes[32];
#define PATH(type, name, address, value) \
    if (!card_overlay_data(6, address - 0x021b2280, bytes, sizeof(value)) || \
        memcmp(bytes, gOv006_##name, sizeof(value))) return 0;
#include "paths.inc"
#undef PATH
    return 1;
}

/* Same pack mask written by Store_ChooseScripts. */
_Static_assert(offsetof(Save, collectedPacks) == 0x1864, "EUR pack flags");
int Save_TestPackFlag(u32 bit) {
    return bit < 32 ? (int)((u32)gSave.collectedPacks & (1u << bit)) : 0;
}
