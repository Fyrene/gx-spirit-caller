/* ROM-free fixtures. This executable owns fresh video buffers. */
#include "pc/bg_banks.h"
#include "pc/scanout.h"
#include <stdio.h>
#include <string.h>
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); return 1; } } while (0)
#include "texels.inc"
#include "raster_grid.inc"

extern unsigned char host_palette[0x800], host_oam[2048];
extern unsigned short *G2_GetBG3ScrPtr(void);

static int check_span(void) {
    /* 88 pixels sampling an 87-texel ramp from 20.5. The midpoint
     * is just below 64 after 44 single-precision increments. */
    unsigned list[] = {0x40, 1, 0x20, 32767,
                       0x22, 328, 0x25, 0x0800f800, 0x22, 1720, 0x25, 0x08000300,
                       0x25, 0xf8000300, 0x22, 328, 0x25, 0xf800f800, 0x41};
    PcGeometryBatch batch = {.length = sizeof list / sizeof *list, .viewport = 0xbfff0000,
                             .texture = (4u << 26) | (4u << 20), .polygon = (31 << 16) | 192};
    for (int i = 0; i < 4; ++i)
        batch.projection[5*i] = 4096;
    for (int i = 0; i < 3; ++i)
        batch.view[4*i] = 4096;
    PcGeometryFrame frame = {.batches = &batch, .words = list, .count = 1,
                             .length = batch.length, .depth = 32767};
    unsigned char image[128 * 8] = {0}, palette[] = {31, 0, 0xe0, 3};
    memset(image + 64, 1, 64);
    static PcSurface surface;
    size_t bad;
    CHECK(pc_render_geometry(&surface, &frame,
          (PcTextureMemory){image, palette, sizeof image, sizeof palette}, &bad));
    CHECK(surface.pixel[96][108].rgb555 == 31 && surface.pixel[96][109].rgb555 == 992);
    return 0;
}

static int check_banks(void) {
    host_io[0x240] = 0x83;
    host_io[0x241] = 0x8b;
    host_io[0x242] = 0x81;
    CHECK(pc_bg_base(0) == host_vram + 0x40000 && pc_bg_length(0) == 0x20000);
    CHECK((void *)G2_GetBG3ScrPtr() == pc_bg_base(0));
    pc_bg_base(0)[7] = 42;
    host_vram[7] = 9;
    CHECK(pc_bg_base(0)[7] == 42);
    host_io[0x242] = 0x84;
    host_io[0x240] = 0x81;
    CHECK(pc_bg_base(0) == host_vram && pc_bg_base(0)[7] == 9);
    return 0;
}

static int check_mosaic(void) {
    static PcScreen lcd;
    unsigned char *io = host_io + 4096;
    unsigned char *tiles = pc_bg_base(1);
    /* 4bpp tile, distinct colors on each row and column. The map at
     * offset 2048 selects tile zero. Scroll X by one after sampling. */
    io[1] = 1;
    io[8] = 64;
    io[9] = 1;
    io[16] = 1;
    io[0x4c] = 0x12;
    tiles[0] = 0x21;
    tiles[1] = 0x43;
    tiles[2] = 0x65;
    for (int i = 1; i <= 6; ++i)
        host_palette[1024 + i*2] = i;
    CHECK(pc_scan_sub(&lcd));
    CHECK(lcd.pixel[1][2] == 2 && lcd.pixel[1][3] == 5 && !lcd.pixel[2][2]);
    io[8] = 0;
    CHECK(pc_scan_sub(&lcd) && !lcd.pixel[1][2] && lcd.pixel[0][2] == 4);

    io[1] = 16;
    io[0x4d] = 0x11;
    for (int i = 1; i < 128; ++i)
        host_oam[1024 + 8*i + 1] = 2;
    host_oam[1025] = 0x10;
    host_obj_tiles[1][0] = 0x21;
    host_obj_tiles[1][4] = 0x02;
    host_palette[1538] = 31;
    host_palette[1540] = 4;
    CHECK(pc_scan_sub(&lcd));
    CHECK(lcd.pixel[0][1] == 31 && lcd.pixel[1][0] == 31 && !lcd.pixel[1][1]);
    host_oam[1025] = 0;
    CHECK(pc_scan_sub(&lcd) && lcd.pixel[0][1] == 4 && lcd.pixel[1][0] == 4);
    return 0;
}

int main(void) {
    CHECK(!check_texels() && !check_raster_grid() && !check_span());
    CHECK(!check_banks() && !check_mosaic());
    puts("Orthographic texture step, BG bank C, BG and OBJ mosaic OK");
    return 0;
}
