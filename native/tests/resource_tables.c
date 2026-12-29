#include "duel_card_tables.h"
#include "resources.h"
static DuelCardTables work;
int exercise_card_tables(void) {
    CardData_SetWork(&work);
    CardData_Load(-1);
    return duel_block_length(work.indices) == 3040 * 2 &&
           duel_block_length(work.properties) == 1460 * 8 && duel_block_length(work.pictures) > 0;
}

#include "deck_catalog.h"
#include <stdio.h>
#include <string.h>
extern void GameText_Load(int language);
extern void GameText_Free(void);

int exercise_decks(const char *path) {
    PcDuelDeck deck = {0};
    unsigned char raw[77] = {0};
    raw[10] = 31;
    raw[72] = 0x34;
    raw[73] = 0x12;
    if (!pc_decode_deck(&deck, raw, 76) || deck.padding != 0x1234 || deck.extraCount != 31)
        return 0;
    for (size_t n = 0; n < 76; ++n)
        if (pc_decode_deck(&deck, raw, n))
            return 0;
    if (pc_decode_deck(&deck, raw, 77) || Deck_GetCount() != 145 || Deck_GetFile(0))
        return 0;
    FILE *out = fopen(path, "wb");
    if (!out)
        return 0;
    int before = duel_live_bytes(0);
    GameText_Load(3);
    for (int i = 1; i < Deck_GetCount(); ++i) {
        const char *file = Deck_GetFile(i);
        char name[32] = {0};
        if (!file || strlen(file) >= sizeof name)
            goto failed;
        strcpy(name, file);
        PcDuelDeck previous = deck;
        int ok = Deck_Load(&deck, file);
        uint32_t fields[] = {Deck_GetLevel(i), Deck_GetName(i) - work.text, Deck_GetDuelist(i), ok};
        if ((!ok && memcmp(&previous, &deck, sizeof deck)) ||
            fwrite(name, sizeof name, 1, out) != 1 || fwrite(fields, sizeof fields, 1, out) != 1 ||
            (ok && fwrite(&deck, sizeof deck, 1, out) != 1))
            goto failed;
    }
    GameText_Free();
    return !fclose(out) && duel_live_bytes(0) == before;
failed:
    GameText_Free();
    fclose(out);
    return 0;
}

/* Cross-translation-unit view used by original overlay 3. Keep the
 * individual linker names and SharedState out of the same C expression. */
extern signed char gSharedState_NameLanguages[2], gSharedState_DeckLanguages[2];
extern char gSharedState_DeckNames[2][26];
void write_deck_label(int side, const char *name) {
    strcpy(gSharedState_DeckNames[side], name);
}
void write_deck_language(int side, signed char language) {
    gSharedState_DeckLanguages[side] = language;
}
int read_name_language(int side) {
    return gSharedState_NameLanguages[side];
}

#include "resolver_forward.inc"

void trace_flip_events(unsigned out[4]) {
    const LegacyEvents *events = &gOv002_Chain;
    out[0] = events->primary_count;
    out[1] = events->secondary_count;
    out[2] = out[3] = 0;
    if (out[0]) memcpy(out + 2, events->entries, sizeof *out);
    if (out[1]) memcpy(out + 3, events->entries + 32, sizeof *out);
}
