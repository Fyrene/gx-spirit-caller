static int check_single_sprite(void) {
    static const int widths[] = {8, 16, 32, 64, 16, 32, 32, 64, 8, 8, 16, 32};
    static const int heights[] = {8, 16, 32, 64, 8, 8, 16, 32, 16, 32, 32, 64};
    extern unsigned char host_oam[];
    extern int Script_InitShared(int);
    unsigned words[] = {0xf0000000};
    CHECK(Script_InitShared(1));
    SpriteList_Create(3);
    PcScriptSprite objects[2] = {0};
    for (int engine = 0; engine < 2; engine++) {
        PcScriptSprite *o = objects + engine;
        o->state.pc = words;
        o->screen = engine;
        PcObjInput image = {.name = "duel2d/cursor.LZ5bg", .tile = 256, .palette = 512, .mode = 1};
        CHECK(Script_ResetSprite(o, &image) && o->busy && o->motion.id == -1);
        const Request *req = duel_pending(engine);
        CHECK(req && req->type == 2 && req->arg == o && req->sub == &o->target);
        CHECK(req->sub->mode == (engine ? 9 : 4) && req->a == 256 && req->b == 512 && req->sub->flag);
        CHECK(req->callback && !strcmp((char *)req->name, image.name));
        req->callback(req->arg);
        CHECK(!o->busy);
        for (unsigned mode = 0; mode < 2; mode++)
            for (unsigned size = 0; size < 12; size++) {
                image.mode = mode;
                image.size = size;
                image.flags = 12;
                image.palette = mode ? 1024 : 64;
                image.position = (PcMotionVector){.x = -32, .y = 48};
                CHECK(Script_ResetSprite(o, &image) && o->state.pc == words && o->screen == engine);
                CHECK(!o->busy && o->target.a == -1 && o->target.b == -1);
                o->priority = 3;
                o->blend = 1;
                o->frame = 2;
                SpriteList_Clear(engine + 1);
                CHECK(Script_AddSprite(o));
                SpriteList_Send(engine + 1);
                unsigned short attr[3];
                memcpy(attr, host_oam + 1024 * engine, 6);
                CHECK((attr[0] & 255) == ((3 - heights[size] / 2) & 255));
                CHECK((attr[1] & 511) == ((-2 - widths[size] / 2) & 511));
                CHECK((attr[0] >> 14) == size / 4 && (attr[1] >> 14) == size % 4);
                CHECK(((attr[0] >> 10) & 15) == 1 + 8 * mode);
                int bytes = widths[size] * heights[size] * (mode ? 2 : 1);
                CHECK(attr[2] == 0x2c02 + bytes / 128);
            }
        CHECK(Script_UnloadSprite(o));
        SpriteList_Free(engine + 1);
    }
    CHECK(Script_InitShared(1));
    puts("EUR single sprites: 48 OAM records, two queued uploads and callbacks OK");
    return 0;
}
