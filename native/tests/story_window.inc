extern unsigned char extended_obj[2][8192];

/* The DS reuses bank outputs. Only the animation arrays are consumed
 * by subsequent draws. Keep every live host bank independently owned. */
static int check_window_bank(void **files, CellBank *cells, CellAnimation **views, int capacity) {
    const unsigned char *nanr=files[1];
    REQUIRE(files[0] && cells && nanr && duel_block_length(files[1])>=26);
    REQUIRE(!memcmp(nanr,"RNAN",4) && !memcmp(nanr+16,"KNBA",4));
    int count=nanr[24]+256*nanr[25];
    REQUIRE(count>0 && count<=capacity);
    for(int i=0;i<capacity;i++){
        if(i>=count) REQUIRE(!views[i]);
        else REQUIRE(views[i] && views[i]->cellBank==cells);
    }
    return 0;
}

static int check_story_window(void) {
    int live = duel_live_bytes(0);
    for (int ext = 0; ext < 2; ext++) {
        PaletteData colors[2];
        for (int side = 0; side < 2; ++side) {
            Portrait *p = gOv000_Portraits + side;
            void *file = Memory_AllocForGroup(32, 4, 0);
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
    for (int frame = 0; frame < 24; ++frame) {
        Ov000_UpdateWindow();
        Ov000_SendGraphics();
        REQUIRE(REG_DB_BG2OFS == REG_DB_BG3OFS);
    }
    REQUIRE(w->phase == WINDOW_OPEN && w->barHeight == 4);
    REQUIRE(!w->frameColoursWaiting && !w->barColoursWaiting && w->lastBarHeight == 4);
    int language = gSave.language;
    gSave.language = 1;
    Text_LoadFonts(0x80);
    char *tiles = Layer_GetTiles(LAYER_DB_BG3);
    u16 *map = Layer_GetMap(LAYER_DB_BG3);
    w->nameColour = 15;
    Ov000_DrawName("A");
    REQUIRE(map[MAP_AT(1, 15)] == NAME_TILES / 32);
    REQUIRE(w->nameState.width == 12);
    Ov000_DrawName(NULL);
    for (int i = 0; i < 12 * 3 * TILE_SIZE; ++i)
        REQUIRE(!tiles[NAME_TILES + i]);
    for (int style = WINDOW_NAMED; style <= WINDOW_CENTRED; ++style) {
        w->style = style;
        Ov000_LoadWindowFrame(0);
        Ov000_SendGraphics();
        Ov000_DrawText("ABC", 0);
        REQUIRE(w->textState.tiles == tiles + TEXT_TILES);
        REQUIRE(map[style == WINDOW_NAMED ? MAP_AT(1, 18) : MAP_AT(0, 22)] == TEXT_TILES / 32);
        for (int frame = 0; frame < 6; ++frame)
            Ov000_UpdateWindow();
        REQUIRE(Text_IsFinished(&w->textState) && !w->textRuns);
        int ink = 0, shadow = 0;
        for (int i = 0; i < 32 * 6 * TILE_SIZE; ++i) {
            unsigned byte = (unsigned char)tiles[TEXT_TILES + i];
            ink += (byte & 15) == 15 || (byte >> 4) == 15;
            shadow += (byte & 15) == 5 || (byte >> 4) == 5;
        }
        REQUIRE(ink && shadow);
        Ov000_DrawText(NULL, 0);
        for (int i = 0; i < 32 * 6 * TILE_SIZE; ++i)
            REQUIRE(!tiles[TEXT_TILES + i]);
    }
    Text_FreeFonts();
    gSave.language = language;
    void *owners[]={w->iconsLoaded[0],w->iconsLoaded[1],w->cursorsLoaded[0],w->cursorsLoaded[1]};
    int used=0;
    for(int i=0;i<MENU_SIZES;i++) for(int layer=0;layer<2;layer++){
        if(layer) Ov000_LoadMenuGraphicsOnBg0(i);
        else w->loadMenu(i);
        REQUIRE(w->buttons[7] && w->icons[0]==icon && w->cursors[0]==cursor);
        REQUIRE(!memcmp(owners,w->iconsLoaded,2*sizeof(void *)));
        REQUIRE(!memcmp(owners+2,w->cursorsLoaded,2*sizeof(void *)));
        REQUIRE(!check_window_bank(w->iconsLoaded,w->iconCells,w->icons,ICONS));
        REQUIRE(!check_window_bank(w->cursorsLoaded,w->cursorCells,w->cursors,2));
        REQUIRE(!check_window_bank(w->buttonsLoaded,w->buttonCells,w->buttons,WINDOW_BUTTONS));
        for(int k=0;k<4;k++)
            REQUIRE(owners[k]!=w->buttonsLoaded[0] && owners[k]!=w->buttonsLoaded[1]);
        if(!used) used=duel_live_bytes(0);
        REQUIRE(used==duel_live_bytes(0));
    }
    REQUIRE(!w->heading && !w->choices);
    w->heading=Memory_AllocForGroup(13,4,0);
    w->choices=Memory_AllocForGroup(57,4,0);
    Ov000_FreeWindow();
    REQUIRE(!w->heading && !w->choices && !w->spritesLoaded);
    REQUIRE(!w->buttonAnimations && !w->iconAnimations && !w->cursorAnimations);
    REQUIRE(!w->buttonCells && !w->iconCells && !w->cursorCells);
    for(int k=0;k<2;k++)
        REQUIRE(!w->iconsLoaded[k] && !w->cursorsLoaded[k] && !w->buttonsLoaded[k]);
    REQUIRE(live==duel_live_bytes(0));
    Ov000_FreeWindow();
    REQUIRE(!w->frameFile && !w->barFile && !w->buttons[7] && !w->icons[0] && !w->cursors[0]);
    REQUIRE(live == duel_live_bytes(0));
    return 0;
}
