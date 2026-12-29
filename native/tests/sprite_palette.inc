#include <nitro/gx.h>
static int check_sprite_palette(void) {
    extern unsigned char host_io[];
    unsigned char old[10];
    memcpy(old, host_io + 0x240, 10);
    unsigned char display = host_io[4099];
    GX_SetBankForOBJExtPltt(32);
    GX_SetBankForSubOBJExtPltt(256);
    for (int screen = 0; screen < 2; screen++)
        for (int single = 0; single < 2; single++)
            for (int ext = 0; ext < 2; ext++) {
                PcScriptSprite o = {.screen = screen, .single = single};
                unsigned offset = ext ? 512 : 64;
                o.image = (PcObjInput){
                    .name = "duel2d/dialog_base.LZ5bg", .palette = offset, .flags = ext, .mode = ext};
                o.set = (PcObjSet){
                    .colors = "map/Menu_Cursor.LZNCLR", .palette = offset, .flags = ext, .mode = ext};
                unsigned char *dst =
                    ext ? extended_obj[screen] + offset : host_palette + 512 + 1024 * screen + offset;
                unsigned bytes = ext ? 512 : 32;
                memset(dst, 0, bytes);
                CHECK(Script_SetSpritePaletteTransition(&o, 16, 0) && !o.animate && o.palette);
                for (unsigned i = 0; i < bytes; i += 2)
                    CHECK(dst[i] == 255 && dst[i + 1] == 127);
                CHECK(Script_SetSpritePaletteTransition(&o, -16, 4) && o.animate);
                unsigned char previous[512];
                for (int step = 0; step < 4; step++) {
                    CHECK(Script_StepSpritePalette(&o));
                    for (unsigned i = 0; i < bytes; i += 2) {
                        unsigned c = o.palette[i / 2] & 32767;
                        if (step == 0)
                            CHECK(dst[i] == (c & 255) && dst[i + 1] == (c >> 8));
                        if (step == 2)
                            CHECK(!dst[i] && !dst[i + 1]);
                    }
                    if (step == 1)
                        memcpy(previous, dst, bytes);
                    if (step == 3)
                        CHECK(!memcmp(dst, previous, bytes));
                }
                CHECK(!o.counter && Script_SetSpritePaletteTransition(&o, 0, -1) && !o.palette && !o.animate);
                CHECK(host_io[0x245] == 0x85 && host_io[0x249] == 0x83);
            }
    host_io[4099] = display;
    memcpy(host_io + 0x240, old, 10);
    puts("EUR sprite fades: 8 paths, PALT and NCLR, two banks restored OK");
    return 0;
}
