#include "deck/game/ov006_core.h"
#include "card.h"
#include "controls.h"
#include "duel_setup.h"
#include "effect_audio.h"
#include "card_storage.h"
#include "save/game_save.h"
#include <stdio.h>
#include "resources.h"
#include "story_scene.h"
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"deck:%d %s\n", __LINE__, #x); return 1; } } while (0)
_Static_assert(sizeof(Deck) == 292 && offsetof(Deck, deck) == 40 &&
               sizeof(CardEntry) == 4, "EUR deck and list entries");
#define store gOv006_CardStore
static int counts[8192];

int main(int argc, char **argv) {
    CHECK((argc == 4 || argc == 6) && card_open_eur(argv[1]));
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    CHECK(pc_backup_open_readonly(argv[2]) && Save_CheckBackup() && Save_Read());
    Keys_SetFastRepeat(20, 1);
    duel_keys_update(1);
    CHECK(gKeys.repeatedFast == 1);
    for (int frame = 1; frame <= 27; ++frame) {
        duel_keys_update(1);
        CHECK(gKeys.repeatedFast == (frame >= 20));
        CHECK(pc_read_keys().repeat == (frame == 20 || frame == 26));
        if (frame == 10) Keys_SetFastRepeat(20, 1);
    }
    duel_keys_update(0);
    CHECK(!gKeys.repeatedFast);
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_SetLanguage(gSave.language);
    Text_LoadFonts(0xa4);
    TextState text;
    char output[32*2*32] = {0};
    Text_InitArea(&text, 32, 2);
    Text_SetOwnColours(&text, 3, 1);
    Text_SetSpaceWidth(&text, 5);
    Text_DrawOwn(&text, "A B", output, 0, 0, 12);
    /* LC glyphs use a fixed half-width. Name measurement instead uses
     * the variable-width sheet. Both honor the separate space width. */
    CHECK(text.x == 6 + 5 + 6);
    CHECK(Text_GetWidthWithSpaces("A B", 12, 5) == Text_GetWidthWithSpaces("AB", 12, 5) + 5);
    Text_SetSpaceWidth(&text, -1);
    Text_DrawOwn(&text, "A B", output, 0, 0, 12);
    CHECK(text.x == 18);
    CHECK(Text_GetWidthWithAdvance("AB", 12, 8) == 16);
    int ink = 0;
    for (unsigned i = 0; i < sizeof output; i++)
        ink += !!output[i];
    CHECK(ink);
    Text_FreeFonts();
    CHECK(Ov006_InitStoreForDeckEdit(&store));
    CHECK(pc_check_deck_paths());
    CHECK(String_Find("a\nb", "\n") == 1 && String_Find("abc","") == 3 &&
          String_Find("abc","d") == -1);
    int packs = gSave.collectedPacks;
    gSave.collectedPacks = 1 << 25;
    CHECK(Save_TestPackFlag(25) == 1 << 25 && !Save_TestPackFlag(24));
    gSave.collectedPacks = packs;
    Glyphs *glyphs = &gOv006_Glyphs;
    CHECK(Ov006_LoadGlyphs(glyphs));
    char pixels[128] = {0};
    Text_InitArea(&text, 2, 2);
    text.draw = Text_DrawOwn;
    text.tiles = output;
    CHECK(Ov006_SetGlyphTarget(glyphs, &text, pixels));
    CHECK(glyphs->text.draw == Text_DrawOwn && glyphs->text.tiles == output);
    CHECK(Ov006_DrawGlyph(glyphs, GLYPHS_LARGE, 1, 5, 5));
    CHECK(memcmp(pixels,(char[128]){0},sizeof pixels));
    for (int i = 0; i < GLYPH_SETS; i++)
        CHECK((u8 *)GraphicsFile_GetPalette(glyphs->files[i]) == (u8 *)glyphs->files[i]+28);
    CHECK(Ov006_FreeGlyphs(glyphs));
    for (int i = 0; i < GLYPH_SETS; i++) CHECK(!glyphs->files[i]);
    const int sizes[] = {9,21,6};
    extern u8 host_palette[2048];
    int (*const load_icon[])(ListPage *, int, int) = {
        Ov006_LoadAttributeIcon, Ov006_LoadTypeIcon, Ov006_LoadSpellTrapIcon
    };
    GXS_SetGraphicsMode(0);
    for (int group = 0; group < PC_ICON_GROUPS; ++group) {
        CHECK(!pc_deck_icon_path(group, 0) && !pc_deck_icon_path(group, sizes[group]+1));
        for (int i = 1; i <= sizes[group]; ++i) {
            const char *path = pc_deck_icon_path(group, i);
            CHECK(path && *path == '/');
            void *file = File_Load(path, 4, 0);
            CHECK(file && card_length(file) >= 96);
            const u8 *src = file;
            u32 paletteBytes, mapBytes, tileBytes;
            memcpy(&paletteBytes, src+20, 4);
            size_t bg = 16u + paletteBytes;
            CHECK(bg+28 <= card_length(file) && !memcmp(src+bg, "BGDT", 4));
            memcpy(&mapBytes, src+bg+12, 4);
            memcpy(&tileBytes, src+bg+24, 4);
            size_t offset = bg+28+((mapBytes+3u)&~3u);
            CHECK(tileBytes <= 128 && tileBytes && offset+tileBytes <= card_length(file));
            int row = i%4;
            int tile = (group == PC_ATTRIBUTE ? TILE_ATTRIBUTES : TILE_TYPES) + row*4;
            int palette = (group == PC_ATTRIBUTE ? PALETTE_ATTRIBUTES : PALETTE_TYPES) + row;
            u8 *dst = (u8 *)G2S_GetBG3CharPtr() + 32*tile;
            CHECK(load_icon[group](NULL, i, row));
            CHECK(!memcmp(dst,src+offset,tileBytes));
            CHECK(!memcmp(host_palette+1024+palette*32,src+28,32));
            CHECK(load_icon[group](NULL, 0, row));
            CHECK(!memcmp(dst,(u8[128]){0},128));
            Memory_Free(file);
        }
    }
    printf("36 icon paths, tiles, palettes and row clears checked\n");
    int mark = Card_HasListMark(4008), other = Card_HasPackMark(4008);
    Card_SetListMark(4008, !mark);
    CHECK(Card_HasListMark(4008) == !mark && Card_HasPackMark(4008) == other);
    Card_SetListMark(4008, mark);
    CHECK(Card_HasListMark(4008) == mark);
    char fmt[4], decimal[16];
    CHECK(card_overlay_data(6, 0x021cbf24-0x021b2280, fmt, sizeof fmt) && !memcmp(fmt,"%d",3));
    CHECK(Ov006_PrintNumber(NULL, decimal, -12345) && !strcmp(decimal, "-12345"));
    _Alignas(u16) u8 wide[25] = {0x55};
    wide[24] = 0xaa;
    CHECK(Ov006_PrintWideNumber(NULL, wide+1, INT32_MIN));
    const int indices[] = {WIDE_MINUS,2,1,4,7,4,8,3,6,4,8};
    for (int i = 0; i < 11; ++i)
        CHECK(!memcmp(wide+1+2*i, &gOv006_LetterTables[WIDE_DIGITS][indices[i]], 2));
    CHECK(wide[0] == 0x55 && wide[23] == 0 && wide[24] == 0xaa);
    CHECK(Ov006_PrintWideNumber(NULL, wide+1, 0) && !wide[3] &&
          !memcmp(wide+1,gOv006_LetterTables[WIDE_DIGITS],2));
    Popup popup = {0};
    popup.menu = MENU_TRUNK_CARD;
    popup.columns = 1;
    popup.hasRelated = 1;
    CHECK(Ov006_GetPopupChoice(&popup, 0, 2) == ITEM_RELATED);
    CHECK(Ov006_GetPopupChoice(&popup, 0, 3) == ITEM_MARK_ON);
    popup.mark = 1;
    CHECK(Ov006_GetPopupChoice(&popup, 0, 3) == ITEM_MARK_OFF);
    popup.disabled[0] = 8;
    CHECK(Ov006_GetPopupChoice(&popup, 0, 3) == -1);
    const int lengths[] = {0,10,3,9,4,10,22,10,35,4};
    int checked = 0;
    for (int set = ICONS_SORT; set <= ICONS_LIMIT; ++set) {
        for (int icon = 0; icon < lengths[set]; ++icon) {
            int value = Ov006_GetValueOfIcon(&popup, set, icon);
            CHECK(Ov006_GetIconOfValue(&popup, set, value) == icon);
            ++checked;
        }
    }
    printf("%d popup icon mappings checked\n", checked);
    CHECK(store.related && tables.extra && gOv006_Order.genres);
    CHECK(Deck_GetOwnedPercent(&store.deck) == 100);
    CHECK(store.deck.deckCount >= MIN_DECK && store.deck.deckCount <= MAX_DECK);
    Deck left = store.deck, right = store.deck, copy = {0};
    strcpy(left.name, "P1");
    strcpy(right.name, "P2");
    right.language = LANGUAGE_JAPANESE;
    right.fusion[30] = 0xa55a;
    Duel_SetDeck(0, &left);
    Duel_SetDeck(1, &right);
    PcDuelSetup setup;
    memcpy(&setup, (const u8 *)&gSharedState + offsetof(SharedState, random), sizeof setup);
    CHECK(setup.decks[1].padding == 0xa55a && setup.decks[0].deck[0] == left.deck[0]);
    Duel_GetDeck(0, &copy);
    CHECK(!strcmp(copy.name, "P1") && copy.language == left.language &&
          !memcmp(&setup.decks[0], (u8 *)&left + offsetof(Deck, deckCount), sizeof(PcDuelDeck)));
    CHECK(Ov006_LoadRecipeIntoDeck(&store, RECIPE_DUEL, 1));
    CHECK(!strcmp(store.deck.name, "P2") && store.deck.fusion[30] == 0xa55a);
    CHECK(Ov006_ShowRecipe(&store, RECIPE_DUEL, 0));
    CHECK(store.shownKind == RECIPE_DUEL && !store.shownNumber &&
          !strcmp(store.deck.name, "P1") && !store.anyCard);
    CHECK(Ov006_LoadRecipeIntoDeck(&store, RECIPE_DECK, 0));
    int total = store.amounts[LIST_TRUNK] + store.amounts[LIST_DECK];
    _Static_assert(offsetof(CardStore, trunk) == 0x62a0 &&
                   offsetof(CardStore, readingIndex) == 0xca88, "EUR list bounds");
    unsigned char expected[0xca88];
    FILE *file = fopen(argv[3], "rb");
    CHECK(file && fread(expected, 1, sizeof expected, file) == sizeof expected &&
          fgetc(file) == EOF && !fclose(file));
    CHECK(!memcmp(expected, &store, offsetof(CardStore, shownKind)));
    printf("recipes %d own, %d sample\n", store.ownCount, store.sampleCount);
    if (store.ownCount) {
        CHECK(store.ownCount == 3 && store.ownPercents[0] == 100 && store.ownPercents[31] == 100 &&
              store.ownPercents[49] == 100 && !Ov006_HasRecipe(&store, RECIPE_OWN, 17, 0));
        RecipePage *recipes = &gOv006_RecipePage;
        CHECK(Ov006_InitRecipePage(recipes, 1) && recipes->startsOnList);
        CHECK(Ov006_GetRecipeCount(&store, RECIPE_OWN) == 3);
        CHECK(Ov006_GetRecipeNumber(&store, RECIPE_OWN, 17) == -1);
        CHECK(Ov006_GetRecipePercent(&store, RECIPE_OWN, 49) == 100);
        recipes->purpose = RECIPES_TO_SEND;
        recipes->kind = RECIPE_OWN;
        recipes->places[RECIPE_OWN].first = 45;
        recipes->places[RECIPE_OWN].row = 4;
        CHECK(!Ov006_ChooseRecipe(recipes));
        CHECK(recipes->request.kind == RECIPE_REQUEST_DIALOG &&
              recipes->request.a == DIALOG_SEND_RECIPE &&
              recipes->request.b == &store.ownRecipes[49]);
        CHECK(Ov006_FinishRecipePage(recipes));
    }
    ListPage *page = &gOv006_ListPage;
    CHECK(Ov006_InitListPage(page, PAGE_DECK_EDIT, 0));
    CHECK(page->list == LIST_DECK && Ov006_UpdateListView(page));
    int digits = page->views[LIST_DECK].pictures;
    for (int i = 0; i < store.shownCounts[LIST_DECK]; i++) {
        int card = store.deckShown[i].id;
        int index = Ov006_FindShownCard(&store, LIST_DECK, card, digits);
        CHECK(Ov006_SelectIndex(page, LIST_DECK, index));
        for (int flip = 0; flip < 2; flip++) {
            CHECK(Ov006_ToggleListView(page));
            int selected = Ov006_GetSelectedIndex(page, LIST_DECK);
            CHECK(selected >= 0 && Ov006_GetShownCard(&store, LIST_DECK, selected,
                  page->views[LIST_DECK].pictures) == card);
        }
    }
    CHECK(Ov006_FinishListPage(page));
    page->buttonPlace = 0;
    CHECK(Ov006_LimitMenuPosition(page) && page->buttonPlace == 1);
    page->buttonPlace = 4;
    CHECK(Ov006_LimitMenuPosition(page) && page->buttonPlace == 3);
    CHECK(!Ov006_LimitMenuPosition(page) && !Ov006_GetFramesLeft(page));
    page->mode = PAGE_SIDE_EXCHANGE;
    page->timed = 1;
    page->startFrame = 65530;
    int frame = gSharedState.frame;
    gSharedState.frame = 54;
    CHECK(Ov006_GetFramesLeft(page) == 10740 && Ov006_GetSecondsLeft(page) == 179);
    gSharedState.frame = 10795;
    CHECK(Ov006_GetFramesLeft(page) == -1 && Ov006_GetSecondsLeft(page) == 0);
    gSharedState.frame = frame;
    Drag drag = {0};
    CHECK(Ov006_SetDragSource(&drag, LIST_DECK, 1));
    CHECK(Ov006_StartDrag(&drag, 5, 13, 1, 2, 4008));
    CHECK(drag.active && drag.redraw && drag.card == 4008 && drag.list == LIST_DECK);
    extern u8 host_io[8192];
    u32 control;
    memcpy(&control,host_io+4096,4);
    CHECK(control & (1u<<10));
    CHECK(Ov006_StopDrag(&drag) && !drag.active);
    memcpy(&control,host_io+4096,4);
    CHECK(!(control & (1u<<10)));
    int linked = 0;
    for (int i = 1; i < gCardTableLength; i++) {
        int card = Card_GetId(i);
        int any = Card_ListLinked(card, NULL);
        CHECK(Ov006_FindRelatedCards(&store, card, 0, 0));
        CHECK(any == !!store.relatedCount);
        linked += any;
    }
    printf("linked cards %d, %d view switches\n", linked, 2 * store.shownCounts[LIST_DECK]);
    for (size_t pos = offsetof(CardStore, trunk); pos < sizeof expected; pos++) {
        if (expected[pos] != ((u8 *)&store)[pos]) {
            fprintf(stderr, "first list difference %zx, EUR %u PC %u\n",
                    pos, expected[pos], ((u8 *)&store)[pos]);
            return 1;
        }
    }
    printf("EUR list bytes matched: %zu\n", sizeof expected - offsetof(CardStore, trunk));
    CHECK(store.amounts[LIST_TRUNK] == store.firstAmounts[LIST_TRUNK]);
    CHECK(store.amounts[LIST_DECK] == store.deck.deckCount);
    CHECK(total == 40 || total == 45);
    for (int i = 0; i < store.deck.deckCount; i++)
        counts[store.deck.deck[i]]++;
    for (int i = 0; i < store.counts[LIST_TRUNK]; i++) {
        CardEntry e = store.trunk[i];
        CHECK(e.amount + counts[e.id] == Card_GetOwnedCount(e.id));
    }
    int id = store.deckCards[0].id;
    int amount = store.deckCards[0].amount;
    CHECK(!Ov006_MoveCards(&store, LIST_SIDE, LIST_DECK, id, amount + 1));
    CHECK(Ov006_SelectIndex(page, LIST_DECK, Ov006_FindShownCard(&store, LIST_DECK, id, digits)));
    CHECK(!Ov006_MoveSelectedCard(page, LIST_FUSION, LIST_DECK));
    CHECK(Ov006_MoveSelectedCard(page, LIST_SIDE, LIST_DECK));
    CHECK(store.amounts[LIST_SIDE] == 1 && store.amounts[LIST_DECK] == 39);
    page->list = LIST_SIDE;
    CHECK(Ov006_UpdateListView(page) && Ov006_SelectIndex(page, LIST_SIDE, 0));
    CHECK(Ov006_MoveSelectedCard(page, LIST_DECK, LIST_SIDE));
    CHECK(!store.amounts[LIST_SIDE] && store.amounts[LIST_DECK] == 40);
    CHECK(Ov006_MoveCards(&store, LIST_SIDE, LIST_DECK, id, 1));
    CHECK(Ov006_CountSameCards(&store, LIST_SIDE, id, NULL) == 1);
    CHECK(Ov006_PackDeck(&store) && store.packed.sideCount == 1 && store.packed.side[0] == id);
    CHECK(Ov006_MoveCards(&store, LIST_DECK, LIST_SIDE, id, 1));
    CHECK(Ov006_PackDeck(&store) && store.packed.deckCount == store.deck.deckCount);
    CHECK(!memcmp(store.packed.name, store.deck.name, sizeof store.deck.name));
    for (int i = 0; i < store.packed.deckCount; i++) {
        CHECK(i == 0 || store.packed.deck[i-1] <= store.packed.deck[i]);
        CHECK(--counts[store.packed.deck[i]] >= 0);
    }
    printf("%d owned, %d in deck, moved and restored %d\n", total, store.deck.deckCount, id);
    CHECK(Ov006_RebuildLists(&store));
    unsigned loaded = 0;
    for (int i = 0; i < SAMPLE_RECIPES; i++) {
        Deck sample;
        if (Recipe_Load(RECIPE_SAMPLE, i, &sample)) {
            CHECK(sample.name[0] && sample.deckCount <= MAX_DECK && sample.deckCount > 0);
            int percent = Deck_GetOwnedPercent(&sample);
            CHECK(percent >= 0 && percent <= 100);
            loaded++;
        }
    }
    printf("%u sample files loaded\n", loaded);
    CHECK(loaded == SAMPLE_RECIPES);
    for (int key = SORT_NAME; key <= SORT_NEW; key++) {
        Ov006_SetSortOrder(&store, LIST_DECK, key);
        CHECK(Ov006_RebuildList(&store, LIST_DECK));
        CHECK(store.copyCounts[LIST_DECK] == store.deck.deckCount);
        for (int i = 1; i < store.shownCounts[LIST_DECK]; i++)
            CHECK(Ov006_CompareCards(store.deckShown+i-1, store.deckShown+i) < 0);
    }
    CHECK(Ov006_SetFilter(&store, LIST_DECK, FILTER_FRAME, FRAME_SPELL));
    CHECK(Ov006_RebuildList(&store, LIST_DECK));
    CHECK(store.copyCounts[LIST_DECK] && store.copyCounts[LIST_DECK] < store.deck.deckCount);
    for (int i = 0; i < store.copyCounts[LIST_DECK]; i++)
        CHECK(Card_GetFrame(store.deckCopies[i].id) == FRAME_SPELL);
    printf("10 sort keys, %d spell copies\n", store.copyCounts[LIST_DECK]);
    CHECK(Ov006_KeepDeck(&store));
    Deck kept = store.packed;
    int filtered = store.copyCounts[LIST_DECK];
    CHECK(Ov006_EmptyDeck(&store) && !store.amounts[LIST_DECK]);
    CHECK(!Ov006_AskToFinishDeck(page) && page->request.kind == LIST_REQUEST_DIALOG &&
          page->request.a == DIALOG_DECK_TOO_SMALL);
    CHECK(Ov006_RestoreDeck(&store) && !memcmp(&store.deck, &kept, sizeof kept));
    CHECK(store.copyCounts[LIST_DECK] == filtered);
    CHECK(Ov006_AskToFinishDeck(page) && page->request.a == DIALOG_FINISH_DECK);
    Popup *menu = &gOv006_Popup;
    CHECK(Ov006_InitPopup(menu) && Ov006_SetPopupList(menu, LIST_DECK, 0));
    CHECK(Ov006_SetPopupCard(menu, 4008, 1, 1, 0));
    menu->menu = MENU_TRUNK_CARD;
    menu->columns = 1;
    menu->rows = 4;
    CHECK(Ov006_SelectPopupItem(menu, ITEM_RELATED) && menu->row == 2);
    CHECK(Ov006_SelectPopupItem(menu, ITEM_MARK_ON) && menu->row == 3);
    CHECK(!Ov006_SelectPopupItem(menu, ITEM_MARK_OFF));
    CHECK(Ov006_FinishPopup(menu));
    CHECK(!Recipe_Save(RECIPE_OWN, 1, &store.deck));
    CHECK(!Recipe_Delete(RECIPE_OWN, 0));
    if (argc == 6) {
        CHECK(pc_backup_close() && pc_copy_campaign(argv[2], argv[4]));
        FILE *ref = fopen(argv[5], "rb");
        u8 pc[4096], ds[4096];
        for (unsigned pos = 0; pos < PC_BACKUP_SIZE; pos += sizeof pc) {
            CHECK(ref && fread(ds, 1, sizeof ds, ref) == sizeof ds);
            CHECK(pc_backup_read(pos, pc, sizeof pc) && !memcmp(pc, ds, sizeof pc));
        }
        CHECK(fgetc(ref) == EOF && !fclose(ref));
        CHECK(!Recipe_IsAvailable(RECIPE_OWN, 17));
        CHECK(!Recipe_Save(RECIPE_OWN, 50, &store.deck));
        CHECK(Ov006_SaveRecipe(&store, 17) && Recipe_IsAvailable(RECIPE_OWN, 17));
        CHECK(Ov006_DeleteRecipe(&store, 31) && !Recipe_IsAvailable(RECIPE_OWN, 31));
        CHECK(pc_backup_close() && pc_backup_open_readonly(argv[4]) && Save_CheckBackup() && Save_Read());
        Deck saved;
        CHECK(Recipe_Load(RECIPE_OWN, 17, &saved) && !memcmp(&saved, &store.packed, sizeof saved));
        CHECK(!Recipe_Load(RECIPE_OWN, 31, &saved) && !Recipe_IsAvailable(RECIPE_OWN, 31));
        CHECK(Recipe_IsAvailable(RECIPE_OWN, 0) && Recipe_IsAvailable(RECIPE_OWN, 49));
        puts("EUR repair matched, saved 17, erased 31, retained 0 and 49");
    }
    CHECK(Ov006_FinishStoreForDeckEdit(&store) && !store.related && !gOv006_Order.genres);
    Deck written;
    pc_get_player_deck(&written);
    CHECK(!memcmp(&written, &store.packed, sizeof written));
    CHECK(Ov006_ClearList(&store, LIST_DECK, 0) && Ov006_AddDeckToTrunk(&store));
    CHECK(store.amounts[LIST_TRUNK] == total);
    Deck empty = {0};
    Duel_SetDeck(0, &empty);
    CHECK(Ov006_InitStoreForTradeList(&store));
    CHECK(!store.amounts[LIST_DECK] && store.amounts[LIST_TRUNK] == total - 40);
    CHECK(Ov006_FinishStoreForTradeList(&store, 0) && !gOv006_Order.genres);
    Duel_GetDeck(0, &copy);
    CHECK(!copy.deckCount);
    CHECK(Ov006_InitStoreForDeckTune(&store));
    int tuned = store.amounts[LIST_DECK];
    CHECK(tuned > 0 && store.amounts[LIST_TRUNK] > 0);
    printf("tuning %d deck, %d trunk\n", tuned, store.amounts[LIST_TRUNK]);
    CHECK(Ov006_FinishStoreForDeckTune(&store) && !gOv006_Order.genres);
    Duel_GetDeck(0, &copy);
    CHECK(copy.deckCount == tuned && !memcmp(copy.deck, store.packed.deck, tuned * sizeof(u16)));
    pc_get_player_deck(&copy);
    CHECK(!memcmp(&copy, &written, sizeof written));
    GameText_Free();
    CardData_Free();
    CHECK(!tables.extra && pc_backup_close());
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
