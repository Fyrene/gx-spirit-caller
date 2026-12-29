#include "game_save.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "deck_catalog.h"
#include <string.h>

extern DuelCardTables *gCardData;
extern char gDefaultDeckPath[];
extern void Card_Give(int card, int count);

/* The DS symbols at 02105a4c, 02105a4d and 02105a68 are one record.
 * Keep the serialized deck in the same bytes Scene_LeaveMapOrRoom reads. */
typedef struct {
    unsigned char language;
    char name[27];
    PcDuelDeck deck;
} SavedDeck;
_Static_assert(offsetof(SavedDeck, deck) == 28 && sizeof(SavedDeck) == 292 &&
               offsetof(Save, namedDeck.language) == 0xb00 &&
               offsetof(Save, namedDeck.language) + sizeof(SavedDeck) == 0xc24,
               "EUR player deck");

/* Save_SetStarterDeck, with a temporary native card table owner. */
int Save_SetStarterDeck(void) {
    DuelCardTables work = {0}, *previous = gCardData;
    SavedDeck out = {0};
    pc_bind_card_tables(&work);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    int ok = Deck_Load(&out.deck, gDefaultDeckPath);
    if (ok) {
        const char *name = GameText_Get(0x29);
        size_t length = strlen(name);
        ok = length < sizeof out.name;
        if (ok) {
            memcpy(out.name, name, length + 1);
            out.language = gSave.language;
            memcpy((unsigned char *)&gSave + offsetof(Save, namedDeck.language), &out, sizeof out);
            for (unsigned i = 0; i < out.deck.deckCount; ++i)
                Card_Give(out.deck.deck[i], 1);
        }
    }
    GameText_Free();
    CardData_Free();
    gCardData = previous;
    return ok;
}
