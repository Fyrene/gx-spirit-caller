#include "card_genre.h"
static unsigned description_continuations;
static unsigned further_pages;
extern int Card_IsMonster(int);
extern unsigned Card_GetIcon(int);
extern unsigned short Card_GetIndex(int);
#include "heading.inc"
#include "field_status.inc"
static int check_details(void) {
    extern u8 host_io[8192], host_vram[0xa4000];
    unsigned language = gSave.language;
    gSave.language = 3;
    CardData_Load(3);
    Text_LoadHalfWidthFonts(0x24);
    Text_SetLanguage(3);
    CHECK(!check_heading());
    CHECK(!check_field_status());
    void *genre = File_Load("bin/CARD_Genre.bin", 4, 0);
    CHECK(duel_mount_genre(genre, duel_block_length(genre)));
    extern int check_resolver_forward(void);
    CHECK(!check_resolver_forward());
    int monsters = 0, other = 0;
    u8 seen[1460] = {0};
    for (int screen = 0; screen < 2; screen++) {
        u8 *io = host_io + 4096 * screen;
        io[0] = io[12] = io[14] = 0;
        io[13] = 14;
        io[15] = 15;
        u16 *names = (u16 *)(host_vram + screen * 0x80000 + 0x7000);
        u16 *map = (u16 *)(host_vram + screen * 0x80000 + 0x7800);
        CardText_Init(screen * 5 + 2, screen * 5 + 3);
        CardText_SetVisible(1);
        for (int id = 3999; id < 7040; id++) {
            unsigned index = Card_GetIndex(id);
            CHECK(index < 1460);
            if (index % 2 != (unsigned)screen || seen[index])
                continue;
            seen[index] = 1;
            CardText_SetCard(id);
            CHECK(gCardText.id == id && gCardText.enabled && gCardText.phase == 1 &&
                  !(gCardText.width & 7));
            CHECK(names[31] >= 17 && names[31] <= 48);
            int frames = 0;
            do {
                CHECK(CardText_Draw());
                CHECK(++frames <= 22);
            } while (gCardText.phase);
            CHECK(gCardText.description.rest &&
                  (Text_IsFinished(&gCardText.description) || CardText_HasMore()));
            if (CardText_HasMore()) {
                description_continuations++;
                char *at = gCardText.description.rest;
                CardText_StartPage(1);
                CHECK(CardText_Draw() && CardText_Draw());
                CHECK(gCardText.description.rest == at);
                CHECK(CardText_Draw() && gCardText.description.rest != at);
            }
            while (gCardText.phase) {
                CHECK(CardText_Draw());
                CHECK(++frames <= 44);
            }
            CHECK(!gCardText.phase && gCardText.id == id && gCardText.enabled);
            while (!Text_IsFinished(&gCardText.description)) {
                CHECK(CardText_HasMore());
                char *at = gCardText.description.rest;
                CardText_StartPage(1);
                int page_ticks = 0;
                do {
                    CHECK(CardText_Draw());
                    CHECK(++page_ticks <= 22);
                } while (gCardText.phase);
                CHECK(gCardText.description.rest > at);
                further_pages++;
                CHECK(further_pages < 1460);
            }
            CHECK(Text_IsFinished(&gCardText.description));
            CHECK((io[1] & 12) == 12);
            CardText_SetCard(-1);
            CHECK(!CardText_Draw() && !gCardText.enabled);
            CHECK((io[1] & 12) == 4);
            CHECK(!names[0] && !names[31]);
            CardText_SetCard(id);
            CHECK(!gCardText.more);
            CHECK(gCardText.id == id && gCardText.enabled && gCardText.phase == 1 &&
                  !(gCardText.width & 7));
            CHECK(names[31] >= 17 && names[31] <= 48);
            CHECK(map[0x580 / 2] == 0x2107 && map[0x584 / 2] == 0x10f3);
            if (Card_IsMonster(id)) {
                CHECK(map[0x59c / 2] == 0x10d1 && map[0x59c / 2 + 0x30] == 0x10f2);
                ++monsters;
            } else {
                CHECK(map[0x59c / 2] == 0x310b && map[0x5a0 / 2] == 0x10d1);
                CHECK(gCardText.y == (int)Card_GetIcon(id) + 22);
                ++other;
            }
            CHECK(gTextSettings.language == 1);
        }
        CardText_SetVisible(0);
        CHECK(!CardText_Draw() && !(io[1] & 12));
        printf("Screen %d cumulative second pages %u\n", screen, description_continuations);
        printf("Cumulative additional pages %u\n", further_pages);
        CHECK(description_continuations > 0);
    }
    CHECK(monsters && other && monsters + other == 1460);
    printf("EUR French card data: %d monsters and %d others, both engines OK\n", monsters, other);
    gSave.language = 0;
    CardData_Load(0);
    Text_SetLanguage(0);
    unsigned ruby_count = 0;
    for (int id = 4000; id < 7040; id++) {
        if (!Card_GetIndex(id))
            continue;
        gCardText.id = id;
        CardText_DrawName();
        ruby_count++;
        CHECK(!(gCardText.width & 7));
    }
    CHECK(ruby_count == 1459);
    printf("%u Japanese EUR names and ruby OK\n", ruby_count);
    duel_mount_genre(NULL, 0);
    Task_Invoke(genre);
    Text_FreeFonts();
    gSave.language = language;
    gCardText = (PcCardText){0};
    return 0;
}
