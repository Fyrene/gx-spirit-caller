#include "script_providers.h"
#include "cell_oam.h"
#include "cell_set.h"
#include "title/title_files.h"
static int check_cells(void) {
    extern unsigned char host_io[8192];
    extern unsigned char host_oam[];
    extern int gLayerSpriteMappings[2];
    int before = duel_live_bytes(0);
    CHECK(!pc_title_files(6, 0) && !pc_title_files(0, 2));
    unsigned prior[2], modes[2] = {0x201010, 0x201010};
    memcpy(&prior[0], host_io, 4);
    memcpy(&prior[1], host_io + 4096, 4);
    memcpy(host_io, &modes[0], 4);
    memcpy(host_io + 4096, &modes[1], 4);
    pc_load_obj_image("Title/Uzu_E.LZncgr", VRAM_2D_SUB, 0);
    memcpy(&modes[0], host_io, 4);
    memcpy(&modes[1], host_io + 4096, 4);
    CHECK(modes[0] == 0x201010 && modes[1] == 0x1010);
    pc_load_obj_image("Title/StartObj_F.LZncgr", VRAM_2D_MAIN, 0);
    memcpy(&modes[0], host_io, 4);
    memcpy(&modes[1], host_io + 4096, 4);
    CHECK(modes[0] == 0x1010 && modes[1] == 0x1010);
    /* The animated-script path must select the NCGR mapping too. */
    unsigned old_mapping = 0x201010;
    memcpy(host_io, &old_mapping, 4);
    memcpy(host_io + 4096, &old_mapping, 4);
    PcScriptSprite sprite = {0};
    PcObjSet set = {.picture = "Title/StartObj_F.LZncgr"};
    CHECK(Script_LoadAnimatedSprite(&sprite, &set, -1));
    memcpy(&modes[0], host_io, 4);
    memcpy(&modes[1], host_io + 4096, 4);
    CHECK(modes[0] == 0x1010 && modes[1] == old_mapping);
    memcpy(host_io, &prior[0], 4);
    memcpy(host_io + 4096, &prior[1], 4);
    unsigned checked = 0;
    for (unsigned language = 1; language < 6; ++language) {
        for (unsigned set = 0; set < 2; ++set) {
            const SpriteFiles *files = pc_title_files(language, set);
            CHECK(files);
            PcSpriteData image = pc_sprite_picture(files->ncgr);
            PcSpriteData palette = pc_sprite_colors(files->nclr);
            PcSpriteData sequences = pc_sprite_sequences(files->nanr);
            PcSpriteData cells = pc_sprite_cells(files->ncer);
            CHECK(image.bytes && image.bytes <= 0x20000 && palette.bytes && palette.bytes <= 512);
            CHECK(sequences.bytes >= 24 && cells.bytes >= 24);
            Memory_FreeBlock(cells.file);
            Memory_FreeBlock(sequences.file);
            Memory_FreeBlock(palette.file);
            Memory_FreeBlock(image.file);
            CHECK(duel_live_bytes(0) == before);
            ++checked;
        }
    }
    printf("Title EUR %u sprite sets loaded and released\n", checked);
    const char *names[] = {"Title/StartObj_F.LZncer", "Title/Uzu_E.LZncer"};
    for (unsigned file = 0; file < 2; ++file) {
        PcSpriteData bank = pc_sprite_cells(names[file]);
        CHECK(bank.bytes >= 8);
        unsigned n = bank.data[0] | bank.data[1] << 8;
        CHECK(n == (file ? 44u : 4u));
        PcCellParts cell;
        CHECK(!pc_cell_parts(bank, n, &cell));
        unsigned total = 0;
        for (unsigned i = 0; i < n; ++i) {
            CHECK(pc_cell_parts(bank, i, &cell));
            total += cell.count;
            Sprite obj[129];
            memset(obj, 0xa5, sizeof obj);
            CHECK(cell.count <= 128);
            CHECK(pc_cell_oams(obj, 0, cell, 0, 0) == 0);
            CHECK(obj[0].attr01 == 0xa5a5a5a5u);
            CHECK(pc_cell_oams(obj, 32, cell, 0, 0) == (cell.count < 32 ? cell.count : 32));
            CHECK(obj[32].attr01 == 0xa5a5a5a5u);
            CHECK(pc_cell_oams(obj, 128, cell, 128 * 4096 - 2048, -2049) == cell.count);
            CHECK(obj[cell.count].attr01 == 0xa5a5a5a5u);
            for (unsigned j = 0; j < cell.count; ++j) {
                unsigned short original[3];
                memcpy(original, cell.data + 6 * j, 6);
                CHECK((obj[j].attr01 & 65535) == ((original[0] & 0xff00) | ((original[0] - 1) & 255)));
                CHECK((obj[j].attr01 >> 16) == ((original[1] & 0xfe00) | ((original[1] + 128) & 511)));
                CHECK(obj[j].attr2 == original[2] && obj[j].affine == 0xa5a5);
            }
            if (cell.count) {
                PcSpriteData truncated = bank;
                truncated.bytes = (unsigned)(cell.data - bank.data) + cell.count * 6 - 1;
                CHECK(!pc_cell_parts(truncated, i, &cell));
            }
        }
        CHECK(total == (file ? 1537u : 13u));
        printf("Title NCER %s cells %u parts %u\n", names[file], n, total);
        Memory_FreeBlock(bank.file);
        CHECK(duel_live_bytes(0) == before);
        const SpriteFiles *source = pc_title_files(file ? 2 : 3, file);
        CHECK(!strcmp(source->ncer, names[file]));
        SpriteFiles files = {.ncer = source->ncer, .nanr = source->nanr};
        AnimationBank *animation;
        CellBank *cells;
        CellAnimation *sprites[24] = {0};
        void *loaded[2];
        pc_load_cell_set(&animation, &cells, sprites, 24, 0, 0, ENGINE_SUB, &files, 0, 0, loaded);
        CHECK(!pc_bank_cell(animation, n, &cell));
        unsigned peak = 0, changes = 0;
        int previous = -1;
        for (unsigned tick = 0; tick < (file ? 180 : 4); ++tick) {
            if (file)
                NNS_G2dTickCellAnimation(sprites[0], 4096);
            int index = file ? (int)sprites[0]->cell : (int)tick;
            CHECK(pc_bank_cell(animation, index, &cell));
            Sprite output[128];
            CHECK(pc_cell_oams(output, 128, cell, 128 * 4096, 96 * 4096) == cell.count);
            if (cell.count > peak) peak = cell.count;
            changes += index != previous;
            previous = index;
        }
        printf("Title player %s runs %u peak %u\n", names[file], changes, peak);
        CHECK(changes == (file ? 43u : 4u) && peak == (file ? 62u : 4u));
        SpriteSet_Free(animation, sprites, loaded);
        CHECK(!sprites[0] && !loaded[0] && !loaded[1] && duel_live_bytes(0) == before);
    }
    PcObjSet input = {.cells = "map/Menu_Cursor.LZNCER",
                      .animations = "map/Menu_Cursor.LZNANR",
                      .picture = "map/Menu_Cursor.LZNCGR",
                      .colors = "map/Menu_Cursor.LZNCLR",
                      .count = 2,
                      .tile = 256,
                      .palette = 32,
                      .position = {.x = 1600, .y = 1152}};
    PcScriptSlot *slot = Script_GetCurrent(), save = *slot;
    SpriteList_Create(3);
    for (int e = 0; e < 2; e++) {
        int old = gLayerSpriteMappings[e];
        gLayerSpriteMappings[e] = e * 2;
        PcScriptSprite o = {.screen = e}, other = {.screen = e};
        CHECK(Script_LoadAnimatedSprite(&o, &input, -1));
        CHECK(o.active && o.visible && !o.single && o.mask == ~0u);
        CHECK(o.animations[0] && o.animations[1] && !o.animations[2]);
        CHECK(host_obj_tiles[e][256] == 0x11 && host_palette[512 + 1024 * e + 32] == 0x1f);
        *slot = (PcScriptSlot){.count = 1, .entries = {{.type = 5, .ptr = &o}}};
        CHECK(Script_LoadAnimatedSprite(&other, &input, 0));
        CHECK(other.animations[0] != o.animations[0] && other.files[1] == o.files[1]);
        CHECK(Script_SetAnimationMask(&o, 1, 0));
        o.priority = 2;
        o.blend = 1;
        SpriteList_Clear(e + 1);
        CHECK(Script_DrawSprite(&o));
        SpriteList_Send(e + 1);
        u16 attrs[3];
        memcpy(attrs, host_oam + 1024 * e, 6);
        /* SpriteList_AddAnimation submits parts in reverse, SpriteList_LinkEntry prepends
         * each one. The transferred order therefore matches the NCER. */
        CHECK(attrs[0] == 0x448 && attrs[1] == 0x414f && attrs[2] == 0x1800 + (e ? 2 : 8));
        for (int i = 1; i < 8; i++) {
            memcpy(attrs, host_oam + 1024 * e + i * 8, 6);
            CHECK(attrs[0] == 0x4448);
            CHECK(attrs[1] == 0x8000 + 100 + 240 - i * 32);
            CHECK(attrs[2] == 0x1801 + (e ? 2 : 8));
        }
        memcpy(attrs, host_oam + 1024 * e + 8 * 8, 6);

        CHECK(attrs[0] == 0x8448 && attrs[1] == 108 && attrs[2] == 0x1803 + (e ? 2 : 8));
        for (unsigned i = 1; i <= 80; i++) {
            CHECK(Script_TickCellAnimations(&o));
            CHECK(pc_sprite_frame(o.animations[0]) == i / 4 % 10 && !pc_sprite_frame(o.animations[1]));
        }
        CHECK(Script_UnloadAnimatedSprite(&o));
        CHECK(Script_SetCellPlayback(&other, 1, 0, -1, 1));
        for (int i = 0; i < 8; i++)
            CHECK(Script_TickCellAnimations(&other));
        CHECK(pc_sprite_frame(other.animations[0]) == 1 && pc_sprite_frame(other.animations[1]) == 1);
        CHECK(Script_SetCellPlayback(&other, 0, 0, 1, 0));
        for (int i = 0; i < 8; i++) {
            CHECK(Script_TickCellAnimations(&other));
            CHECK(pc_sprite_frame(other.animations[1]) == (unsigned)(i + 1) / 4 % 2);
        }
        SpriteList_Clear(e + 1);
        CHECK(Script_DrawSprite(&other));
        SpriteList_Send(e + 1);
        CHECK(Script_UnloadAnimatedSprite(&other));
        SpriteList_Free(e + 1);
        gLayerSpriteMappings[e] = old;
    }
    *slot = save;
    CHECK(before == duel_live_bytes(0));
    puts("EUR cursor: NCER/NANR, two independent tracks, 192 ticks, retained shared banks OK");
    return 0;
}
