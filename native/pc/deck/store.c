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
char gOv006_PathDeckSS9801[20], gOv006_PathDeckSS9802[20];

_Static_assert(sizeof(ValueIcon) == 4 && sizeof(short) == 2, "EUR popup units");
short gOv006_TradeCardItems[1], gOv006_FusionCardItems[1]; /* zero-filled BSS */
#define FIELD(type, name, count, address) type gOv006_##name[count];
#include "popup_data.inc"
#undef FIELD

/* Read only the EUR pointer tables and their strings. Slot zero of
 * type/spell belongs to unrelated data. The sixth spell (Ritual)
 * uses the same word as attribute zero, so include it explicitly. */
static const struct {
    unsigned table, format, count;
} icons[PC_ICON_GROUPS] = {
    [PC_ATTRIBUTE] = {0x021cb60c, 0x021cdd78, 9},
    [PC_TYPE] = {0x021cb680, 0x021cdd90, 21},
    [PC_SPELL_TRAP] = {0x021cb5f4, 0x021cdda8, 6}
};
static char paths[PC_ICON_GROUPS][22][32];

const char *pc_deck_icon_path(enum PcDeckIcon group, int number) {
    if ((unsigned)group >= PC_ICON_GROUPS || number <= 0 ||
        (unsigned)number > icons[group].count || !paths[group][number][0])
        return NULL;
    return paths[group][number];
}

static int load_icons(void) {
    enum { FIRST = 0x021cb5f4, END = 0x021cddc0 };
    u8 data[END - FIRST];
    if (!card_overlay_data(6, FIRST - 0x021b2280, data, sizeof data)) return 0;
    for (unsigned g = 0; g < PC_ICON_GROUPS; ++g) {
        const char *format = (const char *)data + (icons[g].format - FIRST);
        if (!memchr(format, 0, 24)) return 0;
        const char *suffix = strchr(format, '%');
        if (!suffix || strcmp(suffix, "%s.LZ5bg")) return 0;
        size_t tail = strlen(suffix + 2) + 1;
        size_t prefix = (size_t)(suffix - format);
        for (unsigned i = 1; i <= icons[g].count; ++i) {
            u32 address;
            memcpy(&address, data + (icons[g].table - FIRST) + i * 4, 4);
            if (address < 0x021cbf28 || address >= 0x021cdd14) return 0;
            const char *name = (const char *)data + (address - FIRST);
            const char *end = memchr(name, 0, 0x021cdd14 - address);
            if (!end || end == name || prefix + (size_t)(end-name) + tail > sizeof paths[g][i])
                return 0;
            memcpy(paths[g][i], format, prefix);
            memcpy(paths[g][i]+prefix, name, (size_t)(end-name));
            memcpy(paths[g][i]+prefix+(end-name), suffix+2, tail);
        }
    }
    return 1;
}

/* The original table contains addresses in overlay 6. Only load its
 * payloads. Neither the pointers nor the BSS are shared with the ROM. */
int pc_deck_load_tables(void) {
    enum { BASE = 0x021b2280 };
    if (!load_icons()) return 0;
#define FIELD(type, name, count, address) \
    if (!card_overlay_data(6, address - BASE, gOv006_##name, sizeof gOv006_##name)) return 0;
#include "popup_data.inc"
#undef FIELD
    return card_overlay_data(6, 0x021cbbd8-BASE, digits, sizeof digits) &&
           card_overlay_data(6, 0x021cbbf0-BASE, letters, sizeof letters) &&
           card_overlay_data(6, 0x021cbd54-BASE, plain, sizeof plain) &&
           card_overlay_data(6, 0x021cb444-BASE, sections, sizeof sections) &&
           card_overlay_data(6, 0x021cbeb8-BASE, gOv006_PathDeckSS9801, sizeof gOv006_PathDeckSS9801) &&
           card_overlay_data(6, 0x021cbecc-BASE, gOv006_PathDeckSS9802, sizeof gOv006_PathDeckSS9802) &&
           memchr(gOv006_PathDeckSS9801, 0, sizeof gOv006_PathDeckSS9801) &&
           memchr(gOv006_PathDeckSS9802, 0, sizeof gOv006_PathDeckSS9802) &&
           card_overlay_data(6, 0x021cbee0-BASE, gOv006_PathReadingIndex, sizeof gOv006_PathReadingIndex) &&
           card_overlay_data(6, 0x021cbef8-BASE, gOv006_PathReadings, sizeof gOv006_PathReadings) &&
           card_overlay_data(6, 0x021cbf10-BASE, gOv006_PathGenres, sizeof gOv006_PathGenres) &&
           memchr(gOv006_PathReadingIndex, 0, sizeof gOv006_PathReadingIndex) &&
           memchr(gOv006_PathReadings, 0, sizeof gOv006_PathReadings) &&
           memchr(gOv006_PathGenres, 0, sizeof gOv006_PathGenres);
}
