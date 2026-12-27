#include "game/ov006_core.h"
#include "game/ov006_tables.h"
#include "card.h"
#include <string.h>

CardStore gOv006_CardStore;
RecipePageMemory pc_recipe_page;
PackPageMemory pc_pack_page;
short gOv006_SortOrders[LISTS], gOv006_Filters[LISTS][FILTERS];
CardOrder gOv006_Order;
u8 gOv006_CardLimits[TRUNK_SIZE];

static u16 digits[WIDE_MINUS+1], letters[LETTER_COUNT], plain[LETTER_COUNT];
_Alignas(u16) static s8 sections[LETTER_COUNT];
const u16 *gOv006_LetterTables[4] = {digits, letters, plain, (const u16 *)sections};
char gOv006_PathReadingIndex[24], gOv006_PathReadings[24], gOv006_PathGenres[20];

_Static_assert(sizeof(ValueIcon) == 4 && sizeof(short) == 2, "EUR popup units");
short gOv006_TradeCardItems[1], gOv006_FusionCardItems[1]; /* zero-filled BSS */
#define FIELD(type, name, count, address) type gOv006_##name[count];
#include "popup_data.inc"
#undef FIELD

/* The original table contains addresses in overlay 6. Only load its
 * payloads. Neither the pointers nor the BSS are shared with the ROM. */
int pc_deck_load_tables(void) {
    enum { BASE = 0x021b2280 };
#define FIELD(type, name, count, address) \
    if (!card_overlay_data(6, address - BASE, gOv006_##name, sizeof gOv006_##name)) return 0;
#include "popup_data.inc"
#undef FIELD
    return card_overlay_data(6, 0x021cbbd8-BASE, digits, sizeof digits) &&
           card_overlay_data(6, 0x021cbbf0-BASE, letters, sizeof letters) &&
           card_overlay_data(6, 0x021cbd54-BASE, plain, sizeof plain) &&
           card_overlay_data(6, 0x021cb444-BASE, sections, sizeof sections) &&
           card_overlay_data(6, 0x021cbee0-BASE, gOv006_PathReadingIndex, sizeof gOv006_PathReadingIndex) &&
           card_overlay_data(6, 0x021cbef8-BASE, gOv006_PathReadings, sizeof gOv006_PathReadings) &&
           card_overlay_data(6, 0x021cbf10-BASE, gOv006_PathGenres, sizeof gOv006_PathGenres) &&
           memchr(gOv006_PathReadingIndex, 0, sizeof gOv006_PathReadingIndex) &&
           memchr(gOv006_PathReadings, 0, sizeof gOv006_PathReadings) &&
           memchr(gOv006_PathGenres, 0, sizeof gOv006_PathGenres);
}
