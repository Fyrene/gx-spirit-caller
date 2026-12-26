#include "card_genre.h"
extern int Card_IsMonster(int);
extern unsigned Card_GetIcon(int);
extern unsigned short Card_GetIndex(int);
static int check_details(void) {
    extern u8 host_io[8192], host_vram[0xa4000];
    unsigned language = gSave.language;
    gSave.language = 3;
    CardData_Load(3);
    Text_LoadHalfWidthFonts(0x24);
    Text_SetLanguage(3);
    void *genre = File_Load("bin/CARD_Genre.bin", 4, 0);
    CHECK(duel_mount_genre(genre, duel_block_length(genre)));
    int monsters = 0, other = 0;
    u8 seen[1460] = {0};
    for (int screen = 0; screen < 2; screen++) {
        u8 *io = host_io + 4096 * screen;
        io[0] = io[14] = 0;
        io[15] = 15;
        u16 *map = (u16 *)(host_vram + screen * 0x80000 + 0x7800);
        gCardText.foreground = screen * 5 + 3;
        gCardText.x = gCardText.y = -1;
        for (int id = 3999; id < 7040; id++) {
            unsigned index = Card_GetIndex(id);
            CHECK(index < 1460);
            if (index % 2 != (unsigned)screen || seen[index])
                continue;
            seen[index] = 1;
            gCardText.id = id;
            CardText_DrawData();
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
    }
    CHECK(monsters && other && monsters + other == 1460);
    printf("EUR French card data: %d monsters and %d others, both engines OK\n", monsters, other);
    duel_mount_genre(NULL, 0);
    Task_Invoke(genre);
    Text_FreeFonts();
    gSave.language = language;
    gCardText = (PcCardText){0};
    return 0;
}
