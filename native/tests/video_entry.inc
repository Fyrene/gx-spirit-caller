#include "duel_video.h"
#include "scanout.h"
static int check_video_entry(void) {
    extern unsigned char data_ov002_022d0f2c[], host_io[8192];
    extern void *duelPictureIndex;
    const unsigned mark = 0xf6c - offsetof(Save, cardCounts);
    static PcSurface main_screen;
    static PcScreen sub_screen;
    pc_reset_display();
    for (unsigned top = 0; top < 2; ++top) {
        main_screen.pixel[191][255].rgb555 = 0x231;
        sub_screen.pixel[191][255] = 0x456;
        const PcDisplay *before = pc_visible_display();
        pc_queue_display(&main_screen, &sub_screen, top);
        main_screen.pixel[191][255].rgb555 = sub_screen.pixel[191][255] = 0;
        CHECK(pc_visible_display() == before);
        pc_vblank();
        const PcDisplay *after = pc_visible_display();
        CHECK(after != before);
        CHECK(after->upper.pixel[191][255] == (top ? 0x231 : 0x456));
        CHECK(after->lower.pixel[191][255] == (top ? 0x456 : 0x231));
        pc_vblank();
        CHECK(pc_visible_display() == after);
    }
    pc_reset_display();
    for (int pass = 0; pass < 2; pass++) {
        memset(gSave.cardCounts + mark, 0xff, 1460);
        CHECK(func_ov002_0229a19c());
        CHECK(gObject3dState.count == 112 && gObject3dState.limit == 64);
        CHECK(duel_block_length(gObject3dState.objects) == 112 * sizeof(Context));
        CHECK(data_02194340.sizes[3] == 112 && data_02194340.options[2] == 1);
        CHECK(duelPictureIndex && duel_block_length(duelPictureIndex));
        CHECK((read32(host_io) & 0x1f00) == 0x100 && (read32(host_io + 0x1000) & 0x1f00) == 0x1000);
        for (int k = 0; k < 1460; k++)
            CHECK(gSave.cardCounts[mark + k] == 0xf7);
        for (int k = 0; k < 4; k++) {
            unsigned cmd[4] = {1 + k, 2 + k, 3 + k, 4 + k};
            memcpy(data_ov002_022d0f2c + 0x88 + k * 16, cmd, 16);
        }
        pc_vblank();
        for (int k = 0; k < 4; k++) {
            unsigned char *src = data_ov002_022d0f2c + 0x88 + k * 16;
            unsigned char *dst = host_io + 0x20 + (k / 2) * 4096 + (k % 2) * 16;
            CHECK(!read32(src) && read32(dst) == 1u + k && !memcmp(src + 4, dst + 4, 12));
            memset(dst, 0, 16);
        }
        pc_vblank();
        CHECK(!read32(host_io + 0x20) && !read32(host_io + 0x1030));
        VBlank_ClearCallback();
        unsigned char *cmd = data_ov002_022d0f2c + 0x88;
        cmd[0] = 1;
        pc_vblank();
        CHECK(cmd[0] == 1 && !read32(host_io + 0x20));
        cmd[0] = 0;
        CHECK(ScriptPlayer_Finish());
        Object3d_Finish();
        pc_geometry_release();
        pc_release_duel_tables();
        Text_FreeFonts();
        CHECK(!duelPictureIndex && !gObject3dState.objects && !duel_live_bytes(0) &&
              !duel_live_bytes(2));
    }
    puts("EUR 0229a19c: two starts, 112 objects, four VBlank destinations and release OK");
    return 0;
}
