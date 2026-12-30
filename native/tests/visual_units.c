/* ROM-free fixtures. This executable owns fresh video buffers. */
#include "nitro/gx_load.h"
#include "pc/bg_banks.h"
#include "pc/scanout.h"
#include "pc/duel_host.h"
#include "pc/duel_video.h"
#include "pc/video_clock.h"
#include "pc/texture_queue.h"
#include "pc/model_instance.h"
#include "pc/object_draw.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); return 1; } } while (0)
#include "texels.inc"
#include "raster_grid.inc"

extern unsigned char host_palette[0x800], host_oam[2048];
extern unsigned short *G2_GetBG3ScrPtr(void);

extern unsigned char host_vram[], host_tex_palette[];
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
    /* Retain the same commands across in-place GX updates. */
    CHECK(TextureVram_Init(3, 16, 0, 0, 0));
    PcTextureMemory live = {host_vram, host_tex_palette, sizeof image, sizeof palette};
    GX_BeginLoadTex();
    GX_LoadTex(image, 0, sizeof image);
    GX_EndLoadTex();
    for (unsigned red = 31; red >= 30; --red) {
        unsigned char colors[] = {red, 0, 0xe0, 3};
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(colors, 0, sizeof colors);
        GX_EndLoadTexPltt();
        CHECK(pc_render_geometry(&surface, &frame, live, &bad));
        CHECK(surface.pixel[96][108].rgb555 == red);
    }
    GX_BeginLoadTex();
    GX_LoadTex(image + 64, 0, 64);
    GX_EndLoadTex();
    CHECK(pc_render_geometry(&surface, &frame, live, &bad));
    CHECK(surface.pixel[96][108].rgb555 == 992);
    /* Perspective matrix, constant clip W. A 64-texel ramp spans 32
     * columns. Repeated float steps land just below even boundaries
     * at offsets 10 through 23, including the last tie at 23. */
    batch.projection[0] = 21036;
    batch.projection[11] = -4096;
    batch.projection[15] = 84145;
    list[5] = list[15] = 0;
    list[9] = 1024;
    list[11] = 0x08000800;
    list[13] = 0xf8000800;
    for (unsigned i = 0; i < 128; i++)
        image[i] = i & 1;
    CHECK(pc_render_geometry(&surface, &frame,
          (PcTextureMemory){image, palette, sizeof image, sizeof palette}, &bad));
    for (int i = 0; i < 32; i++)
        CHECK(surface.pixel[96][112 + i].rgb555 == (i >= 10 && i <= 23 ? 992 : 31));
    /* W now increases from 31744 to 33792 across 52 pixels. At x=128
     * the exact quotient is 31, but the accumulated quotient is just
     * below it. A linear ramp without perspective would select 32. */
    batch.projection[0] = 13312;
    batch.projection[3] = 2048;
    batch.projection[15] = 32768;
    memset(image, 0, sizeof image);
    image[30] = 1;
    CHECK(pc_render_geometry(&surface, &frame,
          (PcTextureMemory){image, palette, sizeof image, sizeof palette}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 992 && surface.pixel[96][129].rgb555 == 31);
    /* Fractional top at 91.6875, bottom at 101.1875. Both edges have
     * U=64, but the accumulated reciprocal selects 64 on row 93 and
     * 63 on row 95. Independent edge samples reverse these two ties. */
    batch.projection[3] = 0;
    batch.projection[5] = 8192;
    batch.projection[7] = 15615;
    batch.projection[15] = 83497;
    list[5] = list[9] = list[15] = 1024;
    image[64] = 1;
    CHECK(pc_render_geometry(&surface, &frame,
          (PcTextureMemory){image, palette, sizeof image, sizeof palette}, &bad));
    CHECK(surface.pixel[93][128].rgb555 == 992 && surface.pixel[95][128].rgb555 == 31);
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

static int check_light(void) {
    /* Rotate a signed pair of X/Y components. Translation and light
     * selector bits cannot contribute to the direction. */
    int rotate[] = {0, 4096, 0, -4096, 0, 0, 0, 0, 4096};
    PcEyeLight l = pc_eye_light(0xc0000000u | (768u << 10) | 256, rotate);
    CHECK(l.direction[0] == 2048 && l.direction[1] == 2048 && l.direction[2] == 0);
    CHECK(l.half_vector[0] == 1680 && l.half_vector[1] == 1680 && l.half_vector[2] == -3360);
    /* The light has rotated to +Y. The model still uses an identity
     * direction matrix and a -Y normal, giving half red intensity. */
    unsigned list[] = {0x40, 1, 0x21, 512u << 10, 0x25, 0x0800f800, 0x25, 0x08000800,
                       0x25, 0xf8000800, 0x25, 0xf800f800, 0x41};
    PcGeometryBatch batch = {.length = sizeof list / sizeof *list, .viewport = 0xbfff0000,
                             .polygon = (31 << 16) | 193, .light_color = {31}, .diffuse = 31};
    for (int i = 0; i < 4; i++)
        batch.projection[5*i] = 4096;
    for (int i = 0; i < 3; i++)
        batch.view[4*i] = batch.vectors[4*i] = 4096;
    batch.light[0] = pc_eye_light(256, rotate);
    PcGeometryFrame frame = {.batches = &batch, .words = list, .count = 1,
                             .length = batch.length, .depth = 32767};
    static PcSurface surface;
    size_t bad;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 15);
    /* Ambient 31/32 and diffuse 31/64 each contribute zero. Combining
     * their fractions before truncation would incorrectly add one red. */
    batch.diffuse = (1u << 16) | 1;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].alpha == 31 && !surface.pixel[96][128].rgb555);
    /* The two nonzero integer parts must still accumulate. */
    batch.diffuse = (2u << 16) | 3;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 2);
    /* A -Y normal must retain the low three transformed bits. */
    batch.diffuse = 31;
    batch.vectors[4] = 4091;
    batch.light[0].direction[1] = 4096;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 29);
    /* Negating before the signed fixed-point shift would give 16. */
    batch.vectors[4] = 4024;
    batch.light[0].direction[1] = 2360;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 17);
    /* Squaring 3173/4096 without truncation would give 6. */
    batch.vectors[4] = 4096;
    batch.diffuse = 0;
    batch.specular = 31;
    batch.light[0].half_vector[1] = 3173;
    CHECK(pc_render_geometry(&surface, &frame, (PcTextureMemory){0}, &bad));
    CHECK(surface.pixel[96][128].rgb555 == 5);
    rotate[8] = 8192;
    l = pc_eye_light(256u << 20, rotate);
    CHECK(l.direction[2] == 4096 && l.half_vector[2] == 0);
    return 0;
}


static int draws;
static void count_draw(Context *object, int index) {
    (void)object;
    (void)index;
    ++draws;
}

static int check_transfer_window(void) {
    static char data[3 * 0x4000];
    static char palette[32];
    memset(data, 0x55, sizeof data);
    memset(palette, 0x6a, sizeof palette);
    for (int finish = 0; finish <= 1; ++finish) {
        CHECK(TextureVram_Init(3, 16, 0, 0, 0));
        Context owner = {0};
        Dst_0200b250 texture = {.a = 3, .w8 = data, .wc = sizeof data};
        DestEntry_0200b2f4 colors = {.f0 = palette, .f4 = sizeof palette};
        CHECK(TextureVram_QueueUpload(&texture, &owner, 0, 0));
        CHECK(TextureVram_QueueUpload(&colors, &owner, 1, 0));
        CHECK(owner.active && owner.refs == 4);
        gSharedState.finishLoads = finish;
        CHECK(pc_finish_transfers() && !gSharedState.finishLoads);
        if (!finish) {
            CHECK(owner.active && owner.refs == 2 && pc_pending_uploads() == 2);
            /* The partial owner is still gated. An independent list
             * remains publishable at this VBlank, before the next copy. */
            unsigned pose[] = {0x20, 1};
            unsigned char display = host_io[0x60];
            host_io[0x60] |= 1;
            pc_geometry_begin();
            for (; pose[1] <= 2; ++pose[1]) {
                MI_SendGXCommand(0, pose, sizeof pose);
                G3_SwapBuffers(1, 0);
                CHECK(pc_geometry_front()->words[1] == 1);
                pc_vblank();
                CHECK(pc_geometry_front()->words[1] == pose[1]);
                CHECK(owner.active && owner.refs == 2 && pc_pending_uploads() == 2);
            }
            /* Exercise the production owner gate without model nodes. */
            PcObject3dState saved = gObject3dState;
            Camera *camera = Object3d_GetView(0);
            Camera original = *camera;
            camera->fa8 = 1;
            owner.on = owner.live = 1;
            owner.sx = owner.sy = owner.sz = 4096;
            int animation = 0;
            owner.simple = &animation;
            owner.draw = count_draw;
            gObject3dState = (PcObject3dState){.objects = &owner, .count = 1};
            draws = 0;
            Object3d_Draw();
            CHECK(draws == 0);
            CHECK(pc_finish_transfers());
            Object3d_Draw();
            CHECK(draws == 1);
            gObject3dState = saved;
            *camera = original;
            pc_geometry_release();
            host_io[0x60] = display;
        }
        CHECK(!owner.active && !owner.refs && !pc_pending_uploads());
        CHECK(!memcmp(host_vram + texture.w18, data, sizeof data));
        CHECK(!memcmp(host_tex_palette + colors.f8, palette, sizeof palette));
    }
    CHECK(TextureVram_Init(3, 16, 0, 0, 0));
    Context owner = {0};
    DestEntry_0200b2f4 small[18] = {0};
    for (int i = 0; i < 18; ++i) {
        small[i].f0 = data + 32*i;
        small[i].f4 = 32;
        CHECK(TextureVram_QueueUpload(small + i, &owner, 1, 0));
    }
    CHECK(pc_finish_transfers() && !pc_pending_uploads() && !owner.active);
    return 0;
}

static int check_publication(void) {
    static PcSurface main_lcd;
    static PcScreen sub_lcd;
    pc_reset_display();
    pc_reset_vblank_clock();
    main_lcd.pixel[0][0].rgb555 = 1;
    sub_lcd.pixel[0][0] = 2;
    pc_queue_display(&main_lcd, &sub_lcd, 1);
    CHECK(!pc_visible_display()->upper.pixel[0][0] && !pc_visible_display()->lower.pixel[0][0]);
    pc_vblank();
    CHECK(pc_visible_display()->upper.pixel[0][0] == 1 && pc_visible_display()->lower.pixel[0][0] == 2);
    pc_vblank();
    pc_finish_vblank_wait();
    CHECK(gSharedState.extraFrames == 1 && gSharedState.frame == 1);
    main_lcd.pixel[0][0].rgb555 = 3;
    sub_lcd.pixel[0][0] = 4;
    pc_queue_display(&main_lcd, &sub_lcd, 0);
    CHECK(pc_visible_display()->upper.pixel[0][0] == 1 && pc_visible_display()->lower.pixel[0][0] == 2);
    pc_vblank();
    CHECK(pc_visible_display()->upper.pixel[0][0] == 4 && pc_visible_display()->lower.pixel[0][0] == 3);
    return 0;
}

static int check_geometry_publication(void) {
    unsigned list[] = {0x20, 1};
    unsigned char color = host_io[0x480], palette = host_io[0x4ac];
    const uint8_t *oam;
    uint8_t mode = host_io[0], layers = host_io[1], tile = host_oam[4], affine = host_oam[1023];
    host_io[0] = 8;
    host_io[1] = 17;
    pc_geometry_begin();
    CHECK(!pc_geometry_front());
    host_io[0x480] = 3;
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    pc_vblank();
    const PcGeometryFrame *frame = pc_geometry_front();
    CHECK(frame && frame->count == 1 && (frame->batches[0].color & 255) == 3);
    /* A new submission must not replace the scan in progress. */
    host_io[0x480] = 7;
    host_oam[4] = 10;
    host_oam[1023] = 11;
    MI_SendGXCommand(0, list, sizeof list);
    host_oam[4] = 20;
    host_oam[1023] = 21;
    G3_SwapBuffers(1, 0);
    CHECK((pc_geometry_front()->batches[0].color & 255) == 3);
    CHECK(pc_geometry_for_scan(&oam) == pc_geometry_front());
    CHECK(oam[4] == 10 && oam[1023] == 11 && host_oam[4] == 20);
    host_io[0] = 0;
    CHECK(pc_geometry_for_scan(&oam) && oam == host_oam);
    host_io[0] = 8;
    int blanks = gSharedState.vblanks, before = gSharedState.frame;
    pc_advance_logical_frame();
    CHECK(gSharedState.frame == before + 1 && gSharedState.vblanks == blanks);
    CHECK(pc_geometry_for_scan(&oam) && oam[4] == 10);
    pc_vblank();
    CHECK(pc_geometry_for_scan(&oam) && oam[4] == 20 && oam[1023] == 21);
    CHECK((pc_geometry_front()->batches[0].color & 255) == 7);
    pc_vblank();
    CHECK((pc_geometry_front()->batches[0].color & 255) == 7);
    /* Adding or retiring a suffix keeps the previous complete list
     * visible until the next publication, including the retired batch. */
    MI_SendGXCommand(0, list, sizeof list);
    list[1] = 2;
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    CHECK(pc_geometry_front()->count == 1);
    pc_vblank();
    CHECK(pc_geometry_front()->count == 2);
    list[1] = 1;
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    CHECK(pc_geometry_front()->count == 2 && pc_geometry_front()->words[3] == 2);
    pc_vblank();
    CHECK(pc_geometry_front()->count == 1);
    /* A replacement binding cannot borrow the previous palette. */
    host_io[0x4ac] ^= 1;
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    CHECK((pc_geometry_front()->batches[0].palette & 255) == (palette ^ 1));
    pc_vblank();
    list[1] = 9;
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    CHECK(pc_geometry_front()->words[1] == 9);
    CHECK(pc_geometry_for_scan(&oam) && oam == host_oam);
    pc_vblank();
    /* Retiring a list may release its resources. The resulting empty
     * list, however, remains renderable through the next upload. */
    G3_SwapBuffers(1, 0);
    CHECK(!pc_geometry_front()->count);
    pc_vblank();
    MI_SendGXCommand(0, list, sizeof list);
    G3_SwapBuffers(1, 0);
    CHECK(!pc_geometry_front()->count);
    pc_vblank();
    CHECK(pc_geometry_front()->count == 1);
    pc_geometry_release();
    CHECK(!pc_geometry_front());
    CHECK(!pc_geometry_for_scan(&oam) && oam == host_oam);
    host_io[0] = mode;
    host_io[1] = layers;
    host_oam[4] = tile;
    host_oam[1023] = affine;
    host_io[0x480] = color;
    host_io[0x4ac] = palette;
    return 0;
}

static int check_resident_animation(void) {
    unsigned pose[] = {0x20, 1};
    CHECK(TextureVram_Init(3, 16, 0, 0, 0));
    pc_geometry_begin();
    for (unsigned i = 1; i <= 4; ++i) {
        pose[1] = i;
        MI_SendGXCommand(0, pose, sizeof pose);
        if (i == 2)
            MI_SendGXCommand(0, pose, sizeof pose);
        G3_SwapBuffers(1, 0);
        CHECK(pc_geometry_front()->words[1] == (i == 1 ? i : i - 1));
        pc_vblank();
        CHECK(pc_geometry_front()->words[1] == i);
    }
    host_io[0x4ac] ^= 1;
    pose[1] = 9;
    MI_SendGXCommand(0, pose, sizeof pose);
    G3_SwapBuffers(1, 0);
    CHECK(pc_geometry_front()->words[1] == 9);
    pc_vblank();
    /* Reusing the same bank numbers after a reset is not continuity. */
    CHECK(TextureVram_Init(3, 16, 0, 0, 0));
    pose[1] = 5;
    MI_SendGXCommand(0, pose, sizeof pose);
    G3_SwapBuffers(1, 0);
    CHECK(pc_geometry_front()->words[1] == 5);
    host_io[0x4ac] ^= 1;
    pc_geometry_release();
    return 0;
}

static int check_resident_prefix(void) {
    unsigned pose[] = {0x20, 1};
    uint8_t prior[8];
    memcpy(prior, host_io + 0x4a8, sizeof prior);
    pc_geometry_begin();
    for (unsigned step = 0; step < 4; ++step) {
        memset(host_io + 0x4a8, 0, sizeof prior);
        if (step & 1)
            MI_SendGXCommand(0, pose, sizeof pose);
        host_io[0x4ab] = 0x08;
        for (int i = 0; i < 2; ++i) {
            /* Only the last binding changes on the fourth submission. */
            host_io[0x4ac] = i + (step == 3 && i);
            pose[1] = 10 * step + i;
            MI_SendGXCommand(0, pose, sizeof pose);
        }
        G3_SwapBuffers(1, 0);
        const PcGeometryFrame *frame = pc_geometry_front();
        CHECK(frame && frame->words[frame->length - 1] ==
              (step == 0 ? 1u : step == 3 ? 31u : 10 * (step - 1) + 1));
        pc_vblank();
        CHECK(pc_geometry_front()->count == 2 + (step & 1));
    }
    pc_geometry_release();
    memcpy(host_io + 0x4a8, prior, sizeof prior);
    return 0;
}

static int check_atomic_oam(void) {
    static PcSurface lcd;
    uint8_t early[1024] = {0};
    /* One solid object straddles the middle of the screen and moves
     * horizontally between submission and presentation. Each complete
     * scan must contain exactly one position for all eight rows. */
    memset(host_io, 0, 0x70);
    host_io[1] = 16;
    memset(host_oam, 0, sizeof early);
    memset(host_obj_tiles[0], 0x11, 32);
    host_palette[514] = 31;
    for (int i = 1; i < 128; i++)
        early[8*i+1] = host_oam[8*i+1] = 2;
    early[0] = host_oam[0] = 92;
    host_oam[2] = 8;
    for (int live = 0; live < 2; ++live) {
        CHECK(live ? pc_scan_main(&lcd) : pc_scan_main_oam(&lcd, early));
        for (int y = 92; y < 100; ++y)
            for (int x = 0; x < 16; ++x)
                CHECK(lcd.pixel[y][x].rgb555 == (x / 8 == live ? 31 : 0));
    }
    /* F+G hold the background. A separate B OBJ bank must still be
     * visible, including when both layers use byte offset zero. */
    host_io[0x240] = 0x83;
    host_io[0x241] = 0x82;
    host_io[0x242] = 0x84;
    host_io[0x245] = 0x81;
    host_io[0x246] = 0x89;
    CHECK(pc_bg_length(0) == 0x8000);
    memset(pc_bg_base(0), 0x22, 32);
    CHECK(pc_scan_main(&lcd) && lcd.pixel[92][8].rgb555 == 31);
    CHECK(pc_bg_base(0)[0] == 0x22 && host_obj_tiles[0][0] == 0x11);
    /* With A+B now mapped as textures, no main OBJ is available. */
    host_io[0x241] = 0x8b;
    CHECK(pc_scan_main(&lcd) && !lcd.pixel[92][8].rgb555);
    memset(host_io + 0x240, 0, 7);
    return 0;
}

int main(void) {
    CHECK(!check_publication());
    CHECK(!check_geometry_publication());
    CHECK(!check_transfer_window());
    puts("VBlank LCD routing, bulk texture transfers and finishLoads OK");
    CHECK(!check_light());
    CHECK(!check_texels() && !check_raster_grid() && !check_face_order() && !check_span());
    CHECK(!check_banks() && !check_mosaic());
    CHECK(!check_resident_animation());
    CHECK(!check_resident_prefix());
    CHECK(!check_atomic_oam());
    puts("Orthographic and perspective texture steps, BG bank C, BG and OBJ mosaic OK");
    return 0;
}
