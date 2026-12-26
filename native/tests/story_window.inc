extern unsigned char extended_obj[2][8192];

static int check_story_window(void) {
    int live = duel_live_bytes(0);
    for (int ext = 0; ext < 2; ext++) {
        PaletteData colors[2];
        for (int side = 0; side < 2; ++side) {
            Portrait *p = gOv000_Portraits + side;
            void *file = Task_PostLocked(32, 4, 0);
            memset(file, 17 + side + ext * 2, 32);
            colors[side] = (PaletteData){0, ext, 32, file};
            p->colours = colors + side;
            p->coloursFile = file;
            p->coloursWaiting = 1;
            p->layer = side ? LAYER_DB_OBJ : LAYER_OBJ;
            p->paletteOffset = 64;
            p->paletteSize = 32;
        }
        Ov000_SendPortraits();
        Ov000_SendPortraits();
        for (int side = 0; side < 2; ++side) {
            Portrait *p = gOv000_Portraits + side;
            REQUIRE(!p->coloursWaiting && !p->coloursFile);
            unsigned char *dst = ext ? extended_obj[side] : host_palette + 0x200 + side * 0x400;
            for (int i = 0; i < 32; ++i)
                REQUIRE(dst[64 + i] == 17 + side + ext * 2);
            *p = (Portrait){0};
        }
        REQUIRE(live == duel_live_bytes(0));
    }
    Ov000_InitWindow();
    StoryWindow *w = &gOv000_Story.window;
    REQUIRE(w->load() && w->frameFile && w->barFile && w->icons[0] && w->cursors[0]);
    CellAnimation *icon = w->icons[0], *cursor = w->cursors[0];
    w->barHeight = 4;
    Ov000_SendGraphics();
    REQUIRE(!w->frameColoursWaiting && !w->barColoursWaiting && w->lastBarHeight == 4);
    for (int i = 0; i < 3; ++i) {
        w->loadMenu(i);
        REQUIRE(w->buttons[7] && w->icons[0] == icon && w->cursors[0] == cursor);
        Ov000_LoadMenuGraphicsOnBg0(i);
        REQUIRE(w->buttons[7] && w->icons[0] == icon && w->cursors[0] == cursor);
    }
    Ov000_FreeWindow();
    Ov000_FreeWindow();
    REQUIRE(!w->frameFile && !w->barFile && !w->buttons[7] && !w->icons[0] && !w->cursors[0]);
    REQUIRE(live == duel_live_bytes(0));
    return 0;
}
