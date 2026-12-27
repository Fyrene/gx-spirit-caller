/* Run against an unmodified EUR ROM, with only process-local save images. */
#include "game/scene2d.h"
#include "card.h"
#include "card_storage.h"
#include "resources.h"
#include "story_code.h"
#include <stdio.h>
#include <string.h>

#include "chapter_state.h"
extern int Card_GetOwnedCount(int id);
extern int Card_WasObtained(int id);
extern int Duelist_GetPerson(int id);

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); return 1; } } while (0)

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    /* Read the EUR reward records independently of the production loader. */
    unsigned char table[36];
    CHECK(card_main_data(0x020b5a42, table, sizeof table));
    pc_load_story_rewards();
    for (unsigned level = 0; level <= 65535; ++level) {
        u16 value = level;
        memcpy((char *)&gSave + 0xa52, &value, sizeof value);
        CHECK(Save_GetSchoolLevel() == level);
    }
    for (unsigned i = 0; i <= 32; ++i) {
        u32 value = i == 32 ? 0 : 1u << i;
        memcpy((char *)&gSharedState + 0xbb8, &value, sizeof value);
        memset((char *)&gSharedState + 0xbbc, 0xff, 4);
        CHECK(func_02017290() == value);
    }
    /* EUR GetSystemWork is gSave + 12. Deliberately vary both neighbours. */
    for (unsigned low = 0; low < 65536; ++low) {
        u32 flags = low | ((low ^ 0xffffu) << 16);
        u32 location = low | (low << 16);
        memcpy((char *)&gSave + 12 + 0x8d0, &flags, sizeof flags);
        memcpy((char *)&gSave + 12 + 0x8d4, &location, sizeof location);
        CHECK(SysWork_GetDuelResult() == (low >> 12));
        CHECK(SysWork_GetDay() == low);
        int place = low & 255;
        CHECK(SysWork_GetPlace() == (place < 128 ? place : place - 256));
    }
    DuelCardTables cards = {0};
    pc_bind_card_tables(&cards);
    gSave = (Save){.language = 3};
    int before = duel_live_bytes(0);
    for (int i = 0; i < 18; ++i) {
        int duelist = 76 + i;
        CHECK(Duelist_GetPerson(duelist) == 68 + i);
        Spirit_Obtain(duelist);
        CHECK(duel_live_bytes(0) == before);
        CHECK(gSave.anySpirit == (1u << (i + 1)) - 1);
        CardData_Load(gSave.language);
        for (int j = 0; j < 18; ++j) {
            int id = table[j*2] | table[j*2+1] << 8;
            CHECK(Card_GetOwnedCount(id) == (j <= i));
            CHECK(!!Card_WasObtained(id) == (j <= i));
        }
        CardData_Free();
        CHECK(duel_live_bytes(0) == before);
    }
    printf("day/result/place=65536 levels=65536 reference=33 spirits=18 inventory=324\n");
    return 0;
}
