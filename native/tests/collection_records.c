/* Compare every EUR collection menu entry against the raw card fields.
 * No calls to the menu's filter helpers when computing expectations. */
#include "menu/menu.h"
#include "card_list.h"
#include "card.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>

extern const int gCardTableLength;
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); return 1; } } while (0)

#include "card_readers.h"
extern void Card_ClearNewMarks(void);
extern void Memory_Free(void *block);
extern void *File_Load(const char *,int,int);

static int catalog_checks(DuelCardTables *cards)
{
    GraphicsLoadRequest load;
    memset(&load,255,sizeof load);
    CHECK(!GraphicsLoad_Init(&load));
    CHECK(!load.file && !load.unk04 && !load.map && !load.tileOffset && !load.paletteOffset);
    CHECK(!load.unk12 && !load.layer && !load.useExtendedPalette && !load.useArea && !load.keepTiles);
    CHECK(!load.x && !load.y && !load.extendedSlot && load.width==32 && load.height==32);
    CHECK(!load.unk20 && !load.left && !load.top && !load.right && !load.bottom);
    int baseline=duel_live_bytes(0);
    memset(cards,0xff,sizeof *cards);
    pc_bind_card_tables(cards);
    CHECK(!cards->properties && !cards->indices && !cards->names);
    CardData_Load(-1);
    CHECK(cards->pictures && cards->indices && cards->properties && !cards->name_offsets);
    unsigned total=0;
    for (int language=1;language<=5;language++) {
        gSave.language=language;
        CardData_Load(language);
        CHECK(cards->language==language && cards->names && cards->sort && cards->dialog);
        CHECK(duel_block_length(cards->indices)==3040*2);
        CHECK(duel_block_length(cards->sort)>=1460*2);
        CHECK(duel_block_length(cards->name_offsets)>=1460*8);
        CHECK(Card_GetIndex(0)==0 && Card_GetIndex(3999)==0);
        size_t bytes=duel_block_length(cards->names);
        for (int id=4000;id<7040;id++) {
            unsigned k=cards->indices[id-4000];
            CHECK(k<1460 && Card_GetIndex(id)==k);
            CHECK(Card_GetData(id)==cards->properties+k);
            CHECK(Card_GetId(k)==(cards->properties[k][0]&8191));
            CHECK(Card_GetSortOrder(id)==cards->sort[k]);
            unsigned offset=cards->name_offsets[2*k];
            CHECK(offset<=bytes && Card_GetName(id)==cards->names+offset);
        }
        size_t n=duel_block_length(cards->dialog_offsets)/4;
        for (size_t j=0;j+1<n;j++) {
            unsigned offset=cards->dialog_offsets[j];
            CHECK(offset<=duel_block_length(cards->dialog));
            CHECK(DialogText_Get(j)==cards->dialog+offset);
            total++;
        }
    }
    CardData_Free();
    CHECK(!cards->properties && !cards->indices && !cards->pictures && !cards->names);
    CHECK(!cards->name_offsets && !cards->sort && !cards->dialog_offsets && !cards->dialog);
    CardData_Free();
    CHECK(duel_live_bytes(0)==baseline);
    unsigned char *a=File_Load("bin/CARD_IntID.bin",4,0);
    unsigned char *b=File_Load("bin/CARD_IntID.bin",4,0);
    CHECK(a!=b && !memcmp(a,b,6080));
    a[1]^=255;
    CHECK(a[1]!=b[1]);
    Memory_Free(a);
    Memory_Free(b);
    CHECK(duel_live_bytes(0)==baseline);
    printf("catalog IDs=15200 dialogs=%u languages=5\n",total);
    return 0;
}

static int mark_checks(DuelCardTables *cards)
{
    unsigned char *marks=(unsigned char *)&gSave+0xf6c;
    for (int i=0;i<1460;i++) {
        int id=cards->properties[i][0]&8191;
        CHECK(Card_GetIndex(id)==i);
        marks[i]=0x96;
        for (int bit=0;bit<8;bit++) {
            Card_SetMark(id,bit,1);
            CHECK(marks[i]==(0x96|(1<<bit)) && Card_HasMark(id,bit)==1);
            Card_SetMark(id,bit,0);
            CHECK(marks[i]==(0x96&~(1<<bit)) && !Card_HasMark(id,bit));
            marks[i]=0x96;
        }
        marks[i]=(unsigned char)i;
    }
    Save expected=gSave;
    for (int i=0;i<1460;i++) ((unsigned char *)&expected)[0xf6c+i]&=~8u;
    Card_ClearNewMarks();
    CHECK(!memcmp(&expected,&gSave,sizeof gSave));
    puts("discovery flags=11680 plus full-save clear check");
    return 0;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    DuelCardTables cards = {0};
    CHECK(!catalog_checks(&cards));
    pc_bind_card_tables(&cards);
    gSave.language = 3;
    int before = duel_live_bytes(0);
    CardData_Load(gSave.language);
    CHECK(gCardTableLength == 1460);
    CHECK(duel_block_length(cards.properties) >= 8u * gCardTableLength);
    CHECK(!mark_checks(&cards));
    int live = duel_live_bytes(0);
    unsigned char *marks = (unsigned char *)&gSave + 0xf6c;
    PcMenu menu = {0};
    for (int pattern = 0; pattern < 5; ++pattern) {
        for (int i = 0; i < gCardTableLength; ++i)
            marks[i] = pattern == 4 ? (unsigned char)i : pattern;
        Save saved = gSave;
        for (int mode = 75; mode <= 77; ++mode) {
            menu.mode = -mode;
            Ov002_BuildCardListIndices(&menu);
            CHECK(!menu.entries && menu.ids);
            int count = 0;
            for (int i = 1; i < gCardTableLength; ++i) {
                unsigned id = cards.properties[i][0] & 8191;
                CHECK(id >= 4000 && (id - 4000 + 1) * 2 <= duel_block_length(cards.indices));
                unsigned index = cards.indices[id - 4000];
                CHECK(index < (unsigned)gCardTableLength);
                unsigned fields = cards.properties[index][1];
                unsigned kind = fields & 15, attr = (fields >> 4) & 15;
                if (!(marks[index] & 3) || kind == 9) continue;
                if (mode >= 76 && (kind == 2 || kind == 3)) continue;
                if (mode == 77 && attr >= 8) continue;
                CHECK(count < gOv002_CardList.count && menu.ids[count] == (int)id);
                ++count;
            }
            CHECK(count == gOv002_CardList.count && !memcmp(&saved, &gSave, sizeof saved));
            printf("marks=%d mode=%d cards=%d\n", pattern, mode, count);
        }
    }
    menu.mode = -8;
    for (int count = 256; count >= 0; --count) {
        gOv002_CardList.count = count;
        Ov002_BuildCardListIndices(&menu);
        CHECK(!menu.ids && !!menu.entries == !!count);
        for (int i = 0; i < count; ++i) CHECK(menu.entries[i] == i);
    }
    CHECK(duel_live_bytes(0) == live);
    CardData_Free();
    CHECK(duel_live_bytes(0) == before);
    return 0;
}
