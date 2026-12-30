#include "field_draw.h"
extern int Layer_GetSpriteMapping(int);
extern unsigned char gOv002_SubBg2Transform[], gOv002_SubBg3Transform[];
#include "life_hud.h"
extern int gOv002_DuelInfo[];
extern const int gOv002_PortraitExpressionLetters[3];
#include "records.h"
#include "game/scene2d.h"
#include "resources.h"
#include "graphics.h"
#include "menu/menu.h"
extern u8 host_obj_tiles[2][0x40000], extended_obj[2][8192], host_palette[2048];
int Ov002_LoadSmallCardTiles(void *, int, int);
#include "card.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "resource test line %d\n", __LINE__);                                      \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
static void unexpected_close(void *slot) {
    (void)slot;
    abort();
}
static int sound_calls, last_id;
static int trace_effect(int id, int channel, int volume, int flags) {
    if (channel != -1 || volume || flags != 1)
        abort();
    last_id = id;
    ++sound_calls;
    card_effect(id);
    return 0;
}
extern int exercise_card_tables(void);
/* Resource identity checked before the game opens any slots. */
#include "script_data.h"
#include "card_text.h"
static unsigned read32(const u8 *src) {
    unsigned value;
    memcpy(&value, src, 4);
    return value;
}
static int check_page_image(const char *path, const u8 *tiles, const u8 *palette) {
    u8 *p = duel_file_load(path, 4, 0);
    size_t len = duel_block_length(p);
    CHECK(p && len >= 60 && !memcmp(p + 16, "PALT", 4));
    size_t off = 16u + (size_t)read32(p + 20);
    CHECK(off + 28 <= len && !memcmp(p + off, "BGDT", 4));
    CHECK(read32(p + 24) == 16 && !memcmp(p + 28, palette, 32));
    size_t start = off + 28 + ((read32(p + off + 12) + 3u) & ~3u);
    unsigned bytes = read32(p + off + 24);
    CHECK(bytes && bytes <= 0x1e00 && start + bytes <= len && !memcmp(p + start, tiles, bytes));
    duel_free(p);
    return 0;
}
#include "card_focus.h"
#include "camera_ports.h"
#include <nitro/g3.h>
static int check_geometry_state(void) {
    extern u8 host_io[8192];
    extern void G3d_ResetDrawingState(void);
    int projection[16] = {7}, position[12] = {31}, direction[12] = {65};
    camera_load(0, projection, 16);
    camera_push_projection();
    camera_identity(0);
    host_io[0x440] = 2;
    G3_LoadMtx43(direction);
    host_io[0x440] = 1;
    G3_LoadMtx43(position);
    camera_store_view(5);
    camera_push_view();
    host_io[0x61] = 0x35;
    memset(host_io + 0x4a4, 0xff, 12);
    G3d_ResetDrawingState();
    CHECK(host_io[0x61] == 5 && read32(host_io + 0x440) == 2 && read32(host_io + 0x4a4) == 0x1f0080);
    CHECK(!read32(host_io + 0x4a8) && !read32(host_io + 0x4ac));
    CHECK(!memcmp(projection, camera_projection(), 64) && camera_view()[0] == 4096 &&
          camera_vectors()[4] == 4096);
    camera_restore_view(5);
    CHECK(!memcmp(position, camera_view(), 48) && !memcmp(direction, camera_vectors(), 36));
    G3d_ResetDrawingState();
    CHECK(!memcmp(projection, camera_projection(), 64));
    G3X_InitMtxStack();
    CHECK(camera_projection()[0] == 4096 && camera_projection()[15] == 4096);
    puts("Geometry reset preserves projection, separates position and vector loads OK");
    return 0;
}
static int check_focus_layers(void) {
    extern u8 host_io[8192];
    memset(host_io + 12, 255, 4);
    memset(host_io + 0x44c, 255, 4);
    memset(host_io + 0x60, 255, 2);
    pc_prepare_focus_layers();
    CHECK(host_io[0x245] == 0x81 && host_io[0x246] == 0x89);
    CHECK((read32(host_io) & 0xf000f) == 0x10008 && read32(host_io + 12) == 0x0f400e40);
    CHECK((read32(host_io + 0x60) & 65535) == 0xcffd);
    CHECK(read32(host_io + 0x350) == 0x3f1f0000 && (read32(host_io + 0x354) & 65535) == 32767);
    CHECK(read32(host_io + 0x580) == 0xbfff0000 && !read32(host_io + 0x44c));
    for (int i = 0; i < 16; i++) {
        CHECK(camera_projection()[i] == (i % 5 == 0 ? 4096 : 0));
        CHECK(camera_texture()[i] == (i % 5 == 0 ? 4096 : 0));
        if (i < 12)
            CHECK(camera_view()[i] == (i < 9 && i % 4 == 0 ? 4096 : 0));
    }
    puts("Focus display registers, banks and initial matrices OK");
    return 0;
}
static int check_text_layers(void) {
    extern u8 host_io[8192], host_vram[0xa4000];
    extern int gLinkKind;
    extern u8 host_obj_tiles[2][0x40000];
    u8 texture[0x8000];
    memcpy(texture, host_vram, sizeof texture);
    for (int screen = 0; screen < 2; screen++) {
        u8 *io = host_io + 4096 * screen;
        u8 *vram = screen ? host_vram + 0x80000 : host_obj_tiles[0];
        io[0] = 0;
        io[12] = io[14] = 0;
        io[13] = 14;
        io[15] = 15;
        for (int mode = 0; mode < 3; mode++) {
            gLinkKind = mode;
            gCardText.background = screen * 5 + 2;
            gCardText.foreground = screen * 5 + 3;
            io[1] = 0x1f;
            memset(vram, 0xff, 0x8000);
            CardText_SetVisible(1);
            CHECK(io[1] == 0x13 && io[28] == 252 && io[29] == 1 && !io[30] && !io[31]);
            CHECK(gCardText.active && gCardText.id == -1 && !gCardText.enabled);
            CHECK(!memcmp(host_palette + 1024 * screen, pc_text_palette(), 32));
            CHECK(!memcmp(host_palette + 1024 * screen + 32, pc_text_palette(), 32));
            CHECK(!vram[0] && !vram[31] && !vram[0x7000] && !vram[0x7dff] && vram[0x7e00] == 255);
            u8 *pal = host_palette + 1024 * screen;
            CHECK(!check_page_image("/Duel2D/page_lr.LZ5bg", vram + 0x5200, pal + 0x80));
            if (mode)
                CHECK(!check_page_image(mode == 2 ? "/Duel2D/wf_icons16.LZ5bg"
                                                  : "/Duel2D/wl_icons16.LZ5bg",
                                        vram + 32, pal + 0xa0));
            else
                CHECK(vram[32] == 255);
            CardText_SetVisible(0);
            CHECK(!gCardText.active);
        }
    }
    gLinkKind = 0;
    CHECK(!memcmp(texture, host_vram, sizeof texture));
    puts("EUR page indicators on two engines, three link modes OK");
    return 0;
}
#include "card_pool.h"
#include "texture_queue.h"
#include <nitro/gx_load.h>
#include <nitro/gx.h>
#include "card_model.h"
#include "model_instance.h"
#include "texels.inc"
#include "mesh.inc"
static int check_texture_queue(void) {
    extern u8 host_io[8192], host_vram[0xa4000], host_tex_palette[65536];
    for (unsigned second=1; second<=3; second+=2) {
        GX_SetBankForLCDC(15);
        if (second==3) GX_SetBankForOBJ(2);
        else GX_SetBankForSubOBJ(8);
        GX_SetBankForSubBG(4);
        GX_SetBankForTex(1u|(1u<<second));
        u8 saved[4];
        memcpy(saved,host_io+0x240,4);
        unsigned pixels[2]={0x11223344,0x55667788};
        GX_BeginLoadTex();
        CHECK(host_io[0x240]==0x80 && host_io[0x240+second]==0x80);
        CHECK(host_io[0x242]==saved[2] && host_io[0x244-second]==saved[4-second]);
        GX_LoadTex(pixels,0x1fffc,sizeof pixels);
        GX_EndLoadTex();
        CHECK(!memcmp(host_vram+0x1fffc,pixels,sizeof pixels));
        CHECK(!memcmp(host_io+0x240,saved,sizeof saved));
    }
    GX_SetBankForLCDC(15);
    const unsigned masks[] = {32,64,96};
    for (unsigned i=0; i<3; ++i) {
        unsigned mask=masks[i], offset=(mask==96 ? 0x8000 : 0x4000)-4;
        unsigned color=0x12345678u+i;
        GX_SetBankForLCDC(112);
        GX_SetBankForOBJ(16);
        GX_SetBankForTexPltt(mask);
        u8 saved[3];
        memcpy(saved,host_io+0x244,3);
        GX_BeginLoadTexPltt();
        CHECK(host_io[0x244]==saved[0]);
        GX_LoadTexPltt(&color,offset,sizeof color);
        GX_EndLoadTexPltt();
        CHECK(!memcmp(host_tex_palette+offset,&color,sizeof color));
        CHECK(!memcmp(saved,host_io+0x244,3));
    }
    GX_SetBankForLCDC(112);
    CHECK(TextureVram_Init(3, 16, 0x18000, 0, 0x3000));
    char *pixels = Memory_AllocForGroup(0x4040, 8, 0);
    char *colors = Memory_AllocForGroup(32, 8, 0);
    for (int i = 0; i < 0x4040; i++)
        pixels[i] = i * 13;
    memset(colors, 0x73, 32);
    Dst_0200b250 tex = {.a = 3, .w8 = pixels, .wc = 0x4040};
    DestEntry_0200b2f4 pal = {.f0 = colors, .f4 = 32};
    Context a = {.model = {.f18 = &tex, .f1c = &pal, .f24 = 1, .f28 = 1}};
    CHECK(Object3d_PrepareTextures(&a) && a.refs == 3 && a.active);
    CHECK(TextureVram_ProcessUpload() && a.refs == 2 && a.active);
    CHECK(TextureVram_ProcessUpload() && a.refs == 1 && a.active);
    CHECK(TextureVram_ProcessUpload() && !a.refs && !a.active && !TextureVram_ProcessUpload());
    CHECK(tex.w18 == 0x18000 && !memcmp(pixels, host_vram + tex.w18, 0x4040));
    CHECK(pal.f8 == 0x3000 && !memcmp(colors, host_tex_palette + pal.f8, 32));
    a.on = a.live = 1;
    gObject3dState.objects = &a;
    gObject3dState.count = 1;
    unsigned moves[] = {0x67000000, 0, 0x19000, 0x68000000, 0, 0x3100, 0xf0000000};
    PcCardObject card = {.state = {.pc = moves}, .target = &a};
    const PcScriptPools pools = {0};
    a.entries2[7].index = 39;
    a.entries2[7].palette = pal;
    CHECK(pc_update_card(&card, &pools) && a.cached && a.cached2 && card.state.pc == moves + 6);
    CHECK(a.entries2[7].index == 39 && a.entries2[7].palette.f8 == 0x3000);
    a.entries2[7] = a.entries2[0];
    CHECK(a.addr == 0x19000 && a.addr2 == 0x3100);
    pc_move_resident_textures();
    CHECK(!a.cached && !a.cached2 && tex.w18 == 0x19000 && pal.f8 == 0x3100);
    CHECK(!memcmp(host_vram + tex.w18, pixels, 0x4040) &&
          !memcmp(colors, host_tex_palette + pal.f8, 32));
    CHECK(Object3d_AdjustPaletteBrightness(&a, 0, 16) && Object3d_UploadAdjustedPalette() && !Object3d_UploadAdjustedPalette() &&
          host_tex_palette[0x3100] == 255);
    CHECK(Object3d_AdjustPaletteBrightness(&a, 0, 0) && Object3d_UploadAdjustedPalette() && Object3d_DiscardPaletteBackup(&a) &&
          host_tex_palette[0x3100] == 0x73);
    a.on = a.live = 0;
    gObject3dState = (PcObject3dState){0};
    CHECK(host_io[0x240] == 0x83 && host_io[0x241] == 0x8b && host_io[0x244] == 0x83);
    Dst_0200b250 other = tex;
    DestEntry_0200b2f4 otherpal = pal;
    other.w18 = otherpal.f8 = 0;
    Context b = {.model = {.f18 = &other, .f1c = &otherpal, .f24 = 1, .f28 = 1}};
    CHECK(Object3d_PrepareTextures(&b) && !b.refs && !TextureVram_ProcessUpload());
    CHECK(other.w18 == tex.w18 && otherpal.f8 == pal.f8);
    CHECK(Object3d_ReleaseTextures(&a) && Object3d_ReleaseTextures(&b));
    char *codes = Memory_AllocForGroup(32, 8, 0);
    memset(codes, 0x58, 32);
    Dst_0200b250 compressed = {.a = 5, .w8 = pixels, .wc = 64, .w10 = codes, .w14 = 32};
    Context c = {.model = {.f18 = &compressed, .f24 = 1}};
    for (int iteration = 0; iteration < 130; iteration++) {
        CHECK(Object3d_PrepareTextures(&c) && c.refs == 2 && c.active);
        CHECK(TextureVram_ProcessUpload() && TextureVram_ProcessUpload() && !c.refs && !c.active);
        CHECK(!compressed.w18 && !memcmp(host_vram, pixels, 64) &&
              !memcmp(host_vram + 0x20000, codes, 32));
        CHECK(Object3d_ReleaseTextures(&c));
    }
    Memory_FreeBlock(codes);
    CHECK(Object3d_PrepareTextures(&a) && a.refs == 3 && TextureVram_CancelObjectUploads(&a));
    Memory_FreeBlock(colors);
    Memory_FreeBlock(pixels);
    CHECK(TextureVram_ProcessUpload() && TextureVram_ProcessUpload() && TextureVram_ProcessUpload() && !TextureVram_ProcessUpload());
    puts("3D texture split upload, palette, reuse and cancellation OK");
    return 0;
}
#include "object_update.h"
static Context *released;
static int release_object(Context *object) {
    released = object;
    return 1;
}
static int check_tracks(void) {
    Context objects[2] = {0}, *o = objects + 1;
    gObject3dState = (PcObject3dState){.count = 2, .objects = objects};
    o->parent = objects;
    objects->active = 1;
    int simple = 3;
    o->simple = &simple;
    unsigned short limits[] = {0, 2}, durations[] = {1, 2};
    Anim anim = {.count = 2, .lengths = durations}, *animations[5];
    for (int i = 0; i < 5; i++)
        animations[i] = &anim;
    AnimGroup group = {.count = 5, .anims = animations}, *groups[] = {&group};
    AnimData data = {1, groups};
    AnimEntry sequence = {0};
    o->animdata = &data;
    o->animentries = &sequence;
    Cell cell = {.width = 2, .height = 2}, *cells[13];
    for (int i = 0; i < 13; i++)
        cells[i] = &cell;
    TileGroup grid = {.count = 13, .cells = cells}, *grids[] = {&grid};
    TileData tiledata = {1, grids};
    TileEntry tiles = {0};
    o->tiledata = &tiledata;
    o->tileentries = &tiles;
    TrackA ta = {.count = 2, .length = 4, .lengths = limits}, *at[] = {&ta};
    TrackB tb = {.count = 2, .length = 4, .lengths = limits}, *bt[] = {&tb};
    TrackDataA a = {1, at};
    TrackDataB b = {1, bt};
    TrackEntry x = {0}, y = {0};
    o->trackdataA = &a;
    o->trackdataB = &b;
    o->trackentriesA = &x;
    o->trackentriesB = &y;
    CHECK(Object3d_SetNodeAnimationMode(o, 1, 0, 1) && Object3d_SetMatrixAnimationMode(o, 1, 0, 1));
    CHECK(Object3d_SetColourAnimationMode(o, 1, 0, 1) && Object3d_SetTextureFrameMode(o, 1, 0, 1) && Object3d_SetVisibilityFrameMode(o, 1, 0, 1));
    Object3d_Update();
    CHECK(!o->simpleflags.value && !x.done && !y.done && !sequence.flags.done && !tiles.flags.done);
    objects->active = 0;
    for (int frame = 1; frame <= 12; frame++) {
        Object3d_Update();
        CHECK(o->simpleflags.value == frame % 3);
        for (int i = 0; i < 5; i++) {
            CHECK(sequence.values[i].index == (frame % 3 != 0));
            CHECK(sequence.values[i].tick == (frame % 3 == 2));
        }
        for (int i = 0; i < 13; i++)
            CHECK(tiles.values[i].value == frame % 4);
        CHECK(x.pos.tick == frame % 4 && x.pos.index == (frame % 4 >= 2));
        CHECK(x.pos.tick == y.pos.tick && x.pos.index == y.pos.index);
    }
    CHECK(Object3d_SetNodeAnimationMode(o, 4, 0, 1) && Object3d_SetMatrixAnimationMode(o, 4, 0, 1));
    CHECK(Object3d_SetColourAnimationMode(o, 4, 0, 1) && Object3d_SetTextureFrameMode(o, 4, 0, 1) && Object3d_SetVisibilityFrameMode(o, 4, 0, 1));
    for (int frame = 0; frame < 2; frame++) {
        Object3d_Update();
        CHECK(o->simpleflags.value == 2 && tiles.values[12].value == 3);
        CHECK(sequence.values[4].index == 1 && sequence.values[4].tick == 1);
        CHECK(x.pos.tick == 4 && y.pos.tick == 4 && x.pos.index == 1 && y.pos.index == 1);
    }
    CHECK(Object3d_SetTextureFrameMode(o, 6, 1, 0) && Object3d_SetVisibilityFrameMode(o, 6, 2, 0));
    CHECK(!x.pos.index && y.pos.index == 1);
    o->release = release_object;
    o->self = o;
    CHECK(Object3d_SetModelReleaseFlags(o));
    Object3d_Update();
    Object3d_Update();
    CHECK(!released && o->releaseCount == 2);
    Object3d_Update();
    CHECK(released == o && !o->flags && !o->release && !o->trackdataA);
    released = NULL;
    gObject3dState = (PcObject3dState){0};
    puts("3D update: parent gating, five channels, loops, reverse steps and deferred release OK");
    return 0;
}
#include "object_draw.h"
#include "script_camera.h"
extern int check_camera_vram(void), check_frame_vram(void), check_gfd(void), check_g3(void);
#include "script_providers.h"
static int check_camera_script(void) {
    extern int Script_InitShared(int), Script_CountFrame(void);
    extern u8 host_io[8192], host_vram[0xa4000], host_sub_bg_ext[0x8000];
    const PcScriptPools pools = {.create = {[1] = Script_CreateCamera}, .release = {[1] = Script_ReleaseCamera}};
    extern unsigned gG3dGlobal[];
    memset(host_io + 0x360, 255, 96);
    CHECK(Script_InitShared(1) && Script_InitCameraPool(1));
    CHECK((read32(host_io + 0x1000) & 0x300010) == 0x200010 && (read32(host_io) & 0x3010f) == 0x10108);
    CHECK((host_io[8] & 3) == 2 && read32(host_io + 0x540) == 2 &&
          read32(host_io + 0x580) == 0xbfff0000u);
    CHECK(read32(host_io + 0x350) == 0x3f1f0000 && (read32(host_io + 0x60) & 65535) == 0x18);
    CHECK(gG3dGlobal[0] == 0x17101610 && gG3dGlobal[0x260 / 4] == 0xfffff000u);
    for (int i = 0; i < 96; i++)
        CHECK(!host_io[0x360 + i]);
    CHECK(!check_camera_vram());
    unsigned n;
    const PcScriptPart *parts = duel_script_parts(0, &n);
    CHECK(parts && n && parts[0].kind == 1);
    PcCameraScript *p = Script_CreateCamera(parts[0].commands);
    CHECK(p && !Script_CreateCamera(parts[0].commands));
    CHECK(pc_update_camera(p, &pools) && p->priority == 2 && p->up.y == 4096);
    const unsigned *program = parts[0].commands;
    CHECK(p->state.pc == program + 10 && p->eye.y == 5632 && p->eye.z == 16);
    /* Independent DS views at 44048 and 44049, models-oracle.log.
        Both are at the initial wait. Compare whole view, not pixels. */
    const int expected[12] = {4096, 0, 0, 0, 12, 4096, 0, -4096, 12, 0, -8, -90113};
    for (int i = 0; i < 2; i++) {
        if (i) {
            Script_CountFrame();
            CHECK(pc_update_camera(p, &pools));
        }
        CHECK(Script_ApplyCamera(p));
        CHECK(!memcmp(camera_view(), expected, sizeof expected));
    }
    CHECK(Script_ReleaseCamera(p) && !Script_ReleaseCamera(p));
    unsigned cmd[] = {0x20000000, 0x21000000, 0x22000000, 0xfffe,     16,         0x24000000,
                      0,          0,          0x27000000, 0x28000003, 0x29000000, 0x1000c,
                      0x30002,    0x23010004, 6,          16,         0xf0000000};
    CHECK(Script_CreateCamera(cmd) == p);
    memset(host_io + 16, 255, 16);
    memset(host_io + 4112, 255, 16);
    host_io[1] = 0x3f;
    host_vram[123] = host_sub_bg_ext[0x7fff] = host_obj_tiles[1][31] = 255;
    CHECK(pc_update_camera(p, &pools));
    CHECK(!host_vram[123] && !host_sub_bg_ext[0x7fff] && !host_obj_tiles[1][31]);
    for (int i = 0; i < 16; i++)
        CHECK(!host_io[16 + i] && !host_io[4112 + i]);
    CHECK(host_io[1] == 0x21 && (host_io[8] & 3) == 3 && (host_io[4099] & 192) == 192);
    CHECK(host_io[0x240] == 0x83 && host_io[0x241] == 0x8b && host_io[0x248] == 0x82 &&
          host_io[0x249] == 0x83);
    CHECK(read32(host_io + 0x350) == 0x3f0c0c41);
    CHECK(p->eye.x == -32 && p->eye.z == 256 && p->move_eye.active);
    for (int i = 1; i <= 4; i++) {
        Script_CountFrame();
        CHECK(pc_update_camera(p, &pools) && p->eye.x == -32 + 32 * i && Script_ApplyCamera(p));
    }
    CHECK(!p->move_eye.active && Script_ReleaseCamera(p) && Script_FreeCameraPool());
    CHECK(!(host_io[1] & 1) && read32(host_io + 0x350) == 0x3f1f0000);
    puts("EUR camera 0, reset both engines, clear color, movement and reuse OK");
    return 0;
}
#include "review_camera_slots.inc"
static int check_camera_draw(void) {
    extern u8 host_io[8192];
    extern struct M43 gScriptCameraMatrix;
    Camera *s = Object3d_InitView(0, 0), *other = Object3d_InitView(1, 1);
    Camera copy = *other;
    PcCameraScript p = {.eye = {.z = 256}, .offset = {.x = -128, .y = 64}, .up = {.y = 4096}};
    Camera before = *s;
    CHECK(before.f68 == 0x8fb2);
    CHECK(Script_ApplyCamera(&p) && !memcmp(s, &before, sizeof before));
    p.active = 1;
    PcCameraScript original=p;
    CHECK(Script_ApplyCamera(&p) && !memcmp(&p,&original,sizeof p));
    CHECK(s->f78==0 && s->f7c==4096 && s->f80==0 && s->fa0==0x41f00000);
    CHECK(read32(host_io+0x440)==3 && !read32(host_io+0x454));
    const int view[] = {4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 2048, -1024, -4096};
    CHECK(!memcmp(view, camera_view(), 48) && !memcmp(view, s->view.m, 48) &&
          !memcmp(view, s->normal.m, 48));
    CHECK(s->f60 == -2048 && s->f64 == 1024 && s->f68 == 4096 && s->f6c == -2048 && s->f70 == 1024 &&
          s->f74 == 0);
    CHECK(camera_projection()[5] == 7094 && camera_projection()[11] == -4096 &&
          camera_projection()[14] == -512);
    p.eye.x = 256;
    p.eye.z = 0;
    CHECK(Script_ApplyCamera(&p) && !memcmp(other, &copy, sizeof copy));
    const int inverse[] = {0, 0, -4096, 0, 4096, 0, 4096, 0, 0, 0, 0, 0};
    CHECK(!memcmp(inverse, pc_script_camera_matrix(), 48) && !memcmp(inverse, gScriptCameraMatrix.m, 48));
    CHECK(camera_view()[2] == 4096 && camera_view()[6] == -4096 && camera_texture()[15] == 4096);
    puts("camera: inactive, two axes, translation, perspective, script and object rotations OK");
    return 0;
}
static Context *callbacks[8];
static unsigned draws;
static void note_draw(Context *o, int n) {
    if (n || draws >= 8)
        abort();
    callbacks[draws++] = o;
}
static int check_draw(void) {
    Camera *main = Object3d_InitView(0, 0), *sub = Object3d_InitView(1, 1);
    CHECK(main && sub && main != sub && main == Object3d_GetView(0) && sub == Object3d_GetView(1));
    CHECK(!Object3d_GetView(2) && !Object3d_InitView(1, -1));
    CHECK(!main->fb0 && sub->fb0 && main->f68 == 0x8fb2 && sub->f68 == 0xa000);
    ModelNode *nodes = Memory_AllocForGroup(3 * sizeof *nodes, 8, 0);
    for (int i = 0; i < 3; i++) {
        nodes[i] = (ModelNode){.parent = -1,
                               .child = -1,
                               .pose = {.sx = 4096, .sy = 4096, .sz = 4096, .tx = (i + 1) * 4096}};
    }
    nodes[0].parent = 1;
    nodes[0].child = 2;
    Mtx values[6] = {0}, other[6] = {0};
    int ids[] = {0, 1, 2};
    Context objects[2] = {0};
    Context *a = objects + 1, *b = objects;
    a->model = (Result){.f08 = nodes, .f0c = ids, .f10 = values, .f20 = 3};
    a->x = 4096;
    a->sx = a->sy = a->sz = 4096;
    a->on = a->live = 1;
    a->draw = note_draw;
    *b = *a;
    b->model.f10 = other;
    b->f7c.mode = 1;
    gObject3dState = (PcObject3dState){.count = 2, .objects = objects};
    gObject3dFade = (FadeState){.active = 1, .duration = 2, .start = 0, .end = 16};
    Object3d_Draw();
    CHECK(draws == 2 && callbacks[0] == a && callbacks[1] == b);
    CHECK(gObject3dFade.value == 8 && gObject3dFade.active);
    CHECK(values[0].m[9] == 8192 && values[2].m[9] == 16384 && values[4].m[9] == 16384);
    CHECK(!values[1].m[9] && values[1].m[0] == 4096);
    CHECK(camera_projection()[15] == 0x400000 && !memcmp(&sub->view, &sub->normal, sizeof(Mtx)));
    for (int i = 0; i < 12; i++)
        CHECK(sub->view.m[i] == camera_projection()[i / 3 * 4 + i % 3]);
    b->active = 1;
    a->model.f10 = NULL;
    a->rz = 0x4000;
    Object3d_Draw();
    CHECK(draws == 3 && callbacks[2] == a && !gObject3dFade.active && gObject3dFade.value == 16);
    camera_restore_view(0);
    CHECK(camera_view()[9] == 4096 && camera_view()[10] == 4096 && camera_vectors()[1] == 4096);
    camera_restore_view(1);
    CHECK(camera_view()[9] == 4096 && camera_view()[10] == 12288);
    a->rz = 0;
    a->model.f10 = values;
    PoseTrack tracks[3] = {0};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 9; j++)
            tracks[i].channel[j] = (PoseChannel){.stride = 1, .period = 2, .base = (j % 3) * 2};
    int scale[] = {4096, 8192, 4096, 4096, 4096, 4096}, rotation[6] = {0},
        translation[] = {0, 42, 0, 0, 0, 0};
    PoseData anim = {.frames = 2,
                     .track_count = 3,
                     .scale = scale,
                     .rotation = rotation,
                     .translation = translation,
                     .tracks = tracks};
    a->f80 = &anim;
    a->simpleflags.on = 1;
    a->simpleflags.value = 1;
    Object3d_Draw();
    CHECK(draws == 4 && values[0].m[9] == 4096 + 42 && values[0].m[0] == 8192 &&
          values[1].m[0] == 4096);
    CHECK(values[2].m[9] == 4096 + 126 && values[4].m[9] == 4096 + 42);
    Memory_FreeBlock(nodes);
    *main = *sub = (Camera){0};
    gObject3dState = (PcObject3dState){0};
    memset(callbacks, 0, sizeof callbacks);
    draws = 0;
    puts("3D draw traversal: 2 cameras, static and animated nodes, callbacks, fade and matrix slots OK "
         "(no raster)");
    return 0;
}
#include "script_request.h"
static int check_shared_commands(void) {
    extern int Script_InitShared(int);
    unsigned n;
    const PcScriptPart *light = duel_script_parts(0, &n);
    CHECK(light && n == 67);
    CHECK(Script_InitShared(1));
    PcScriptState *state = Script_CreateSharedObject(light[2].commands);
    CHECK(state && state->pc == light[2].commands && !Script_CreateSharedObject(light[3].commands));
    state->values[31] = 22;
    state->stack[3] = state->pc;
    CHECK(Script_ReleaseSharedObject(state) && !Script_ReleaseSharedObject(state));
    CHECK(Script_CreateSharedObject(light[3].commands) == state && !state->values[31] && !state->stack[3]);
    CHECK(Script_ClearSharedObjects() && !state->pc);
    Request r = {.name = "page", .data = Memory_AllocForGroup(48, 8, 0)};
    CHECK(LoadQueue_AddOrReplace(&r) && duel_pending(0)->data == r.data);
    CHECK(LoadQueue_Reset() && !duel_pending(0) && !duel_live_bytes(0));
    puts("Shared command slot reset and pending request release OK");
    return 0;
}
#include "script_light.h"
static int check_lights(void) {
    extern int Script_InitShared(int), Script_SetSharedValue(unsigned, unsigned);
    extern u8 host_io[8192];
    unsigned count;
    const PcScriptPart *parts = duel_script_parts(0, &count);
    CHECK(count == 67 && parts[1].kind == 2);
    const PcScriptPools light = {.create = {[2] = Script_CreateLightSet}, .release = {[2] = Script_ReleaseLightSet}};
    CHECK(Script_InitLightPool(1));
    for (int mode = 0; mode < 3; mode++) {
        CHECK(Script_InitShared(1) && Script_SetSharedValue(6, mode == 1 ? 24 : mode == 2 ? 53 : 0));
        PcLightScript *o = Script_CreateLightSet(parts[1].commands);
        CHECK(o && !Script_CreateLightSet(parts[1].commands));
        for (int i = 0; i < 4; i++) {
            CHECK(o->slots[i].color == 32767);
            for (int j = 0; j < 3; j++)
                CHECK(o->slots[i].direction[j] ==
                      (pc_light_defaults()->direction[i][j] > 0 ? 2365 : -2365));
        }
        CHECK(pc_update_light(o, &light) && o->state.timer == 1);
        CHECK((o->slots[0].direction[2] > 2365) == (mode == 2));
        CHECK((o->slots[1].direction[2] < -2365) == (mode == 1));
        CHECK(Script_ApplyLights(o));
        for (unsigned i = 0; i < 4; i++) {
            CHECK((pc_lights[i].direction >> 30) == i);
            CHECK(pc_lights[i].color == ((i << 30) | o->slots[i].color));
        }
        CHECK(read32(host_io + 0x4c8) == pc_lights[3].direction &&
              read32(host_io + 0x4cc) == pc_lights[3].color);
        CHECK(Script_ReleaseLightSet(o) && !Script_ReleaseLightSet(o));
    }
    CHECK(Script_FreeLightPool() && !duel_live_bytes(0));
    puts("EUR light player: four lights, shared variable 6 branches 0/24/53 and packed output OK");
    return 0;
}
#include "script_screen.h"
static int check_screen_scripts(void) {
    extern u8 host_io[8192];
    extern int Script_InitShared(int), Script_CountFrame(void);
    const PcScriptPools effects = {.create = {[6] = Script_CreateEffect}, .release = {[6] = Script_ReleaseEffect}};
    CHECK(Script_InitShared(1) && Script_InitEffectPool(8));
    const int timelines[][5] = {{24, 1, 0, 16, 15}, {68, 2, 72, 14, 78}, {70, 2, 85, -16, 65}};
    for (int i = 0; i < 3; i++) {
        const int *t = timelines[i];
        unsigned count;
        const PcScriptPart *parts = duel_script_parts(t[0], &count);
        CHECK(parts && count > (unsigned)t[1] && parts[t[1]].kind == 6);
        PcScreenScript *o = Script_CreateEffect(parts[t[1]].commands);
        CHECK(o && o->s0.id == -1 && o->active);
        for (int tick = 0; tick <= t[2] + t[4]; tick++) {
            CHECK(pc_update_screen(o, &effects) && Script_ApplyEffect(o));
            if (tick < t[2])
                CHECK(!o->mode);
            else {
                int expected = 16 * t[3] * (t[4] + t[2] - tick) / t[4];
                CHECK(o->v0.x == expected);
                int n = expected >> 4;
                CHECK((read32(host_io + 0x6c) & 65535) == (unsigned)(n < 0 ? 0x8000 | -n
                                                                     : n   ? 0x4000 | n
                                                                           : 0));
                CHECK(!(read32(host_io + 0x106c) & 65535));
            }
            Script_CountFrame();
        }
        CHECK(o->s0.id == -1 && Script_ReleaseEffect(o) && !Script_ReleaseEffect(o));
    }
    for (unsigned win = 0; win < 4; win++) {
        unsigned control[] = {0xa1000000 | win, 0xa3000000, 0x00090005, 0x006400c8,
                              0xa6000007,       0xa7000001, 0xf0000000};
        PcScreenScript *o = Script_CreateEffect(control);
        CHECK(pc_update_screen(o, &effects) && Script_ApplyEffect(o));
        u8 *io = host_io + 4096 * (win / 2);
        CHECK(io[1] & (32 << (win & 1)));
        CHECK(io[0x48 + (win & 1)] == 0x27 && io[0x4a] == 0x21);
        CHECK(io[0x40 + 2 * (win & 1)] == 200 && io[0x41 + 2 * (win & 1)] == 5);
        CHECK(io[0x44 + 2 * (win & 1)] == 100 && io[0x45 + 2 * (win & 1)] == 9);
        o->v2.x = o->v1.x;
        CHECK(Script_ApplyEffect(o) && !(io[1] & (32 << (win & 1))));
        CHECK(Script_ReleaseEffect(o));
    }
    for (unsigned engine = 0; engine < 2; engine++) {
        for (unsigned blend = 0; blend < 2; blend++) {
            unsigned commands[] = {0xa9000000 | engine, 0x00080004, 0xaa000000 | blend, 0xa8000000,
                                   0x0006000a,          0xfffb,     0xf0000000};
            PcScreenScript *s = Script_CreateEffect(commands);
            CHECK(pc_update_screen(s, &effects) && Script_ApplyEffect(s));
            u8 *io = host_io + 4096 * engine;
            CHECK(read32(io + 0x50) == (blend ? 0x060a08c4u : 0x060a0844u));
            if (blend)
                CHECK(io[0x54] == 5);
            CHECK(Script_ReleaseEffect(s));
        }
    }
    unsigned shake[] = {0xa0000004, 8, 0, 0xf0000000};
    PcScreenScript *shaker = Script_CreateEffect(shake);
    shaker->s0.mode = 1;
    const int wave[] = {128, -96, -64, 32, 0};
    for (int t = 0; t < 5; t++) {
        CHECK(pc_update_screen(shaker, &effects) && shaker->v0.x == wave[t]);
        Script_CountFrame();
    }
    CHECK(Script_ReleaseEffect(shaker));
    unsigned deferred[] = {0xa0010004, 0x00040008, 0, 0xf0000000};
    PcScreenScript *o = Script_CreateEffect(deferred);
    CHECK(pc_update_screen(o, &effects) && o->s0.active && o->state.pc == deferred + 3);
    for (int tick = 1; tick <= 4; tick++) {
        Script_CountFrame();
        CHECK(pc_update_screen(o, &effects) && o->v0.x == 32 * tick && o->v0.y == 16 * tick);
    }
    CHECK(!o->s0.active && Script_ReleaseEffect(o));
    CHECK(Script_FreeEffectPool() && !duel_live_bytes(0));
    puts("Screen effects: EUR brightness 24/68/70, four windows and deferred motion OK");
    return 0;
}
#include "script_bg.inc"
#include "script_sprite.inc"
static int check_pool(void) {
    extern int Script_InitShared(int), Script_AllocMotionSlot(int), Script_FreeMotionSlot(int);
    extern void ScriptObject_SetValue(void *, int, int);
    unsigned n;
    const PcScriptPart *focus = duel_script_parts(PC_FOCUS_SCRIPT, &n);
    CHECK(n == 1 && focus && !duel_live_bytes(0));
    const unsigned *preview = focus->commands;
    CHECK(preview[15] == 0xfb002020 && preview[16] == 1);
    CHECK(duel_command_ref(preview + 17) == preview + 23);
    CHECK(duel_command_ref(preview + 22) == preview + 28);
    CHECK(duel_command_ref(preview + 27) == preview + 28);
    CHECK(duel_command_ref(preview + 30) == preview + 15);
    CHECK(Script_InitShared(0) && Script_InitModelPool(112));
    PcCardPool *pool = &gScriptModelPool;
    CHECK(pool->work.mode == 5 && pool->work.width == 128 && pool->work.height == 128);
    CHECK(gObject3dState.first == 0 && gObject3dState.limit == 64);
    CHECK(pool->ranges[1].first == 64 && !pool->ranges[1].count && pool->ranges[2].first == 64);
    pool->counter = 57;
    CHECK(Script_ResetModelDrawCounter() && !pool->counter && pool->ranges[0].count == 64);
    for (int i = 0; i < 112; i++) {
        PcCardObject *o = Script_CreateModel(focus->commands);
        CHECK(o == pool->entries + i && o->state.pc == focus->commands);
        ScriptObject_SetValue(o, 31, 0xffff);
        CHECK(ScriptObject_GetValue(o, 31) == -1 && o->state.values[31] == -1);
    }
    CHECK(!Script_CreateModel(focus->commands));
    PcCardObject *o = pool->entries + 78;
    Context target = {.flags = 0xffffffff};
    o->target = &target;
    o->flags = 1;
    for (int i = 0; i < 6; i++) {
        o->axes[i].id = Script_AllocMotionSlot(25 + i);
        CHECK(o->axes[i].id == i + 1);
        o->axes[i].active = 1;
    }
    int prior = duel_live_bytes(0);
    for (int i = 0; i < 3; i++)
        o->resources[i] = Memory_AllocForGroup(72, 8, 0);
    unsigned token = 42;
    o->resources[3] = &token;
    CHECK(Script_ReleaseModel(o) && !Script_ReleaseModel(o) && !o->flags);
    CHECK(target.flags == 0xfe1ffffb && !o->target && o->resources[3] == &token);
    CHECK(duel_live_bytes(0) == prior);
    for (int i = 0; i < 6; i++)
        CHECK(!Script_FreeMotionSlot(i + 1) && o->axes[i].id == -1 && !o->axes[i].active);
    CHECK(Script_CreateModel(focus->commands) == o && !o->state.values[31] && !o->resources[3]);
    o->borrowed = 1;
    o->resources[0] = &token;
    CHECK(Script_ReleaseModel(o) && o->resources[0] == &token);
    CHECK(Script_CreateModel(focus->commands) == o);
    o->flags = 5;
    o->target = &target;
    o->resources[1] = &token;
    target.flags = 4;
    CHECK(Script_ReleaseModel(o) && o->flags == 4 && o->target == &target && target.flags == 4);
    CHECK(Script_FreeModelPool() && !pool->entries && !duel_live_bytes(0));
    CHECK(Script_InitModelPool(1) && Script_CreateModel(focus->commands) && Script_FreeModelPool());
    CHECK(!duel_live_bytes(0));
    puts("EUR 112 card slots, shared variables, 6 channels, owned and borrowed cleanup OK");
    return 0;
}
#include "script_command.h"
static int check_commands(void) {
    const PcScriptPools card = {.create = {[3] = Script_CreateModel}, .release = {[3] = Script_ReleaseModel}};
    CHECK(Script_InitModelPool(112));
    PcScriptSlot *slot = Script_GetCurrent();
    CHECK(pc_replace_script(NULL, duel_script_header(PC_FOCUS_SCRIPT), &card));
    CHECK(slot->count == 1 && slot->unk8 == 8 && slot->entries[0].type == 3);
    void *first = slot->entries[0].ptr;
    CHECK(pc_replace_script(slot, duel_script_header(4), &card));
    CHECK(slot->entries[0].ptr == first);
    PcScriptState *s = first;
    unsigned *start = s->pc;
    CHECK(start[0] == 0xf2000023);
    for (int tick = 0; tick < 35; tick++) {
        s->timer = tick;
        CHECK(pc_run_command(s, &card) == 1 && s->pc == start);
    }
    s->timer = 35;
    CHECK(!pc_run_command(s, &card) && s->pc == start + 1 && *s->pc == 0x42000001 && !s->timer);
    CHECK(duel_input_at(s->pc + 1, 173) && !duel_input_at(s->pc + 1, 174));
    CHECK(!pc_replace_script(slot, start, &card) && slot->entries[0].ptr == first);
    unsigned n;
    const PcScriptPart *list = duel_script_parts(0, &n);
    CHECK(n == 67 && list);
    for (int j = 2; j <= 3; j++) {
        start = (unsigned *)list[j].commands;
        PcScriptState object = {.pc = start};
        CHECK(pc_run_command(&object, &card) == 1 && object.pc == start + 2 &&
              object.values[2] == j - 2);
        CHECK(ScriptObject_WriteLocalValue(&object, 0, 1));
        CHECK(!pc_run_command(&object, &card) && object.pc == start + 4 && *object.pc == 0x41000003);
    }
    extern int Script_SetSharedValue(unsigned, unsigned);
    CHECK(Script_SetSharedValue(6, 0xffff)); /* F900063D reads shared variable 6. */
    for (int j = 55; j <= 58; j += 3) {
        start = (unsigned *)list[j].commands;
        PcScriptState object = {.pc = start};
        CHECK(((start[0] >> 24) == 0x10));
        CHECK(pc_run_command(&object, &card) == 1 && object.stack[0] == start + 2);
        CHECK(object.values[14] == -1 && object.pc - 1 == duel_command_ref(start + 1));
    }
    unsigned frame = gSharedState.frame;
    extern int Script_InitShared(int);
    CHECK(Script_InitShared(0));
    unsigned expected = (unsigned short)frame;
    for (int i = 0; i < 20; i++) {
        expected = expected * 214013u + 2531011u;
        CHECK((unsigned)Rand_Next() == ((expected >> 16) & 32767));
    }
    CHECK(ScriptObject_Calculate(s, 12, 32, -64) && s->values[0] == -256);
    CHECK(ScriptObject_Calculate(s, 11, 32, 128) && s->values[0] == -256);
    CHECK(Script_FreeModelPool() && !duel_live_bytes(0));
    *slot = (PcScriptSlot){0};
    puts("EUR command wait 35, variable gates, two subroutine targets, slot replacement and RNG OK");
    return 0;
}
static int check_shop_slots(void) {
    int before = duel_live_bytes(0);
    int sprites = duel_live_bytes(1);
    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    int allocated = duel_live_bytes(1);
    CHECK(ScriptPlayer_Init() && ScriptPlayer_SetOption(0, 1));
    CHECK(ScriptPlayer_SetObjectLimit(3, 8));
    PcScriptSlot *bg = Script_Open(duel_script_header(PC_SHOP_BACKGROUND));
    CHECK(bg && bg->count == 4 && Script_Start(bg));
    CHECK(allocated > sprites && duel_live_bytes(1) == allocated);
    const unsigned views[] = {PC_SHOP_PACK, PC_SHOP_CARD, PC_SHOP_OPENING, PC_SHOP_PACK};
    for (unsigned i = 0; i < sizeof views / sizeof *views; i++) {
        unsigned n;
        const PcScriptPart *parts = duel_script_parts(views[i], &n);
        PcScriptSlot *slot = Script_Open(duel_script_header(views[i]));
        CHECK(slot && slot != bg && slot->count == (int)n && Script_Start(slot));
        CHECK(gScriptPlayer.users == 2 && gScriptPlayer.state == 1);
        for (unsigned j = 0; j < n; j++) {
            CHECK(slot->entries[j].type == 3 && slot->entries[j].ptr);
            CHECK(slot->entries[j].unk == parts[j].commands);
        }
        CHECK(Script_Close(slot) && !slot->script && gScriptPlayer.users == 1);
        CHECK(bg->script == duel_script_header(PC_SHOP_BACKGROUND));
    }
    CHECK(Script_Close(bg) && !gScriptPlayer.users && ScriptPlayer_Finish());
    CHECK(duel_live_bytes(0) == before);
    CHECK(duel_live_bytes(1) == sprites);
    puts("EUR shop background, pack, card, opening, slot reuse and release OK");
    return 0;
}

static int check_card_slots(void) {
    int before = duel_live_bytes(0), sprites = duel_live_bytes(1);
    char paths[125][32] = {{0}};
    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    CHECK(ScriptPlayer_Init() && ScriptPlayer_SetOption(0, 1));
    CHECK(ScriptPlayer_SetObjectLimit(3, 8) && ScriptPlayer_SetObjectLimit(5, 168));
    unsigned limit = duel_script_header(PC_PASSWORD_CARD) ? PC_CREDIT_PAIRS : PC_PASSWORD_CARD;
    if (duel_script_header(PC_CREDIT_PAIRS)) {
        CHECK(ScriptPlayer_SetObjectLimit(3, 32));
        limit = PC_SCRIPT_COUNT;
    }
    for (unsigned i = PC_CARD_LIST; i < limit; i++) {
        unsigned count;
        const PcScriptPart *parts = duel_script_parts(i, &count);
        PcScriptSlot *slot = Script_Open(duel_script_header(i));
        CHECK(slot && parts && slot->count == (int)count && Script_Start(slot));
        for (unsigned j = 0; j < count; j++) {
            CHECK(slot->entries[j].ptr && slot->entries[j].type == parts[j].kind);
            CHECK(slot->entries[j].unk == parts[j].commands);
        }
        CHECK(!duel_path_at(124));
        for (int j = 0; j < 125; j++)
            CHECK(Script_SetPath(j, paths[j]) && duel_path_at(j) == paths[j]);
        CHECK(!Script_SetPath(125, paths) && !Script_SetPath(-1, paths) && !duel_path_at(125));
        CHECK(Script_Close(slot) && !gScriptPlayer.users);
    }
    CHECK(ScriptPlayer_Finish() && duel_live_bytes(0) == before && duel_live_bytes(1) == sprites);
    printf("EUR card pages: %u scripts, 125 paths and release OK\n",limit - PC_CARD_LIST);
    return 0;
}
static int check_scripts(const char *path, const char *invalid) {
    unsigned n, active = 0, parts = 0;
    CHECK(!duel_script_header(0) && !duel_script_data_load(invalid));
    CHECK(duel_script_data_load(path) && duel_check_input_contracts());
    CHECK(PC_SHOP_CARD == 83 && PC_CARD_LIST == 87 && PC_PASSWORD_CARD == 99 &&
          PC_CREDIT_PAIRS == 101 && PC_SCRIPT_COUNT == 103);
    CHECK(!duel_script_header(PC_SCRIPT_COUNT) && !duel_script_parts(PC_SCRIPT_COUNT, &n));
    for (unsigned i = 0; i < 81; i++) {
        const PcScriptPart *list = duel_script_parts(i, &n);
        unsigned *header = duel_script_header(i);
        CHECK((list != NULL) == (n != 0) && (header != NULL) == (n != 0));
        if (i >= 2 && i < 80)
            CHECK(gOv002_SpriteEffectDefinitions[i - 2].resource == header);
        if (!header)
            continue;
        CHECK(*header == 0xf1000000u);
        for (unsigned j = 0; j < i; j++)
            CHECK(header != duel_script_header(j));
        active++;
        parts += n;
        for (unsigned j = 0; j < n; j++)
            CHECK(list[j].commands && list[j].kind < 7);
    }
    CHECK(active == 79 && parts == 312);
    for(unsigned i=PC_SUPPORT_SCRIPT;i<PC_SHOP_CARD;i++) {
        const PcScriptPart *list=duel_script_parts(i,&n);
        CHECK(list && n==(i==PC_SUPPORT_SCRIPT?20:4) && *duel_script_header(i)==0xf1000000u);
        for(unsigned j=0;j<n;j++) CHECK(list[j].commands && list[j].kind==3);
        for(unsigned j=0;j<i;j++) CHECK(duel_script_header(j)!=duel_script_header(i));
        active++;
        parts+=n;
    }
    CHECK(active==81 && parts==336);
    const PcScriptPart *focus = duel_script_parts(PC_FOCUS_SCRIPT, &n);
    CHECK(n == 1 && focus[0].kind == 3);
    const unsigned *cmd = focus[0].commands;
    unsigned copy = cmd[1];
    CHECK(copy == 0x020ce1c0 && !duel_command_ref(&copy) && !duel_command_ref(cmd));
    CHECK(duel_input_at(cmd + 1, 9) && !duel_input_at(cmd + 1, 10) && !duel_config_at(cmd + 1, 0));
    CHECK(!duel_script_data_load(invalid) && duel_script_data_load(path));
    CHECK(duel_script_parts(PC_FOCUS_SCRIPT, &n) == focus && duel_command_ref(cmd + 1));
    if (duel_script_header(PC_SHOP_CARD)) {
        static const unsigned kinds[][4] = {{3,3,3}, {1,2,6,6}, {3,3,3}, {3,3}};
        static const unsigned counts[] = {3,4,3,2};
        for (unsigned i = PC_SHOP_CARD; i < PC_CARD_LIST; i++) {
            const PcScriptPart *list = duel_script_parts(i, &n);
            CHECK(list && n == counts[i-PC_SHOP_CARD] && *duel_script_header(i)==0xf1000000u);
            for (unsigned j = 0; j < n; j++)
                CHECK(list[j].commands && list[j].kind == kinds[i-PC_SHOP_CARD][j]);
            for (unsigned j = 0; j < i; j++)
                CHECK(duel_script_header(j) != duel_script_header(i));
            active++;
            parts += n;
        }
        CHECK(active == 85 && parts == 348);
        puts("EUR scripts 85/87 populated, 348 parts including shop OK");
    } else {
        for (unsigned i = PC_SHOP_CARD; i < PC_SCRIPT_COUNT; i++)
            CHECK(!duel_script_header(i) && !duel_script_parts(i, &n));
        puts("EUR scripts 81/83 populated, 336 parts, focus, supports and battle cut-in OK");
    }
    if (duel_script_header(PC_CARD_LIST)) {
        static const unsigned counts[] = {108,5,3,35,2,10,126,8,3,5,34,36};
        for (unsigned i = PC_CARD_LIST; i < PC_PASSWORD_CARD; i++) {
            const PcScriptPart *list = duel_script_parts(i, &n);
            CHECK(list && n == counts[i-PC_CARD_LIST] && *duel_script_header(i)==0xf1000000u);
            for (unsigned j = 0; j < n; j++)
                CHECK(list[j].commands && list[j].kind < 7);
            active++;
            parts += n;
        }
        CHECK(active == 97 && parts == 723);
        puts("EUR scripts 97/99 populated, 723 parts including card pages OK");
        if (duel_script_header(PC_PASSWORD_CARD)) {
            for (unsigned i = PC_PASSWORD_CARD; i < PC_CREDIT_PAIRS; ++i) {
                const PcScriptPart *list = duel_script_parts(i, &n);
                CHECK(list && n == (i == PC_PASSWORD_CARD ? 3u : 4u));
                for (unsigned j = 0; j < n; ++j)
                    CHECK(list[j].commands && list[j].kind < 7);
                ++active;
                parts += n;
            }
            CHECK(active == 99 && parts == 730);
            puts("EUR scripts 99/101 populated, 730 parts including password OK");
            if (duel_script_header(PC_CREDIT_PAIRS)) {
                for (unsigned i = PC_CREDIT_PAIRS; i < PC_SCRIPT_COUNT; ++i) {
                    const PcScriptPart *list = duel_script_parts(i, &n);
                    CHECK(list && n == (i == PC_CREDIT_PAIRS ? 25u : 2u));
                    for (unsigned j = 0; j < n; ++j)
                        CHECK(list[j].commands && list[j].kind < 7);
                    ++active;
                    parts += n;
                }
                CHECK(active == 101 && parts == 757);
                puts("EUR scripts 101/103 populated, 757 parts including credits OK");
            } else CHECK(!duel_script_header(PC_CREDIT_ROLL));
        } else {
            CHECK(!duel_script_header(PC_PASSWORD_KEYPAD));
        }
    } else {
        for (unsigned i = PC_CARD_LIST; i < PC_SCRIPT_COUNT; i++)
            CHECK(!duel_script_header(i) && !duel_script_parts(i, &n));
    }
    return 0;
}
#include "model_loader.h"
static int duel_model_check(void *data, size_t bytes) {
    const Source *s = data;
    const char *p = data;
    Result *d = duel_model_open(data, bytes);
    if (!d)
        return 0;
    int ok = d->f20 == s->f38 && d->f24 == s->f48 && d->f28 == s->f50 && d->f2c == s->f58 &&
             d->f30 == s->f5c && !memcmp(d->f00, p + s->f24, s->f20 * 88) &&
             !memcmp(d->f08, p + s->f34, s->f30 * 104) && !memcmp(d->f0c, p + s->f3c, s->f38 * 4);
    for (int i = 0; i < s->f28; i++) {
        const int *r = (const int *)(p + s->f2c) + 2 * i;
        E8 *e = (E8 *)d->f04 + i;
        ok &= e->v == p + r[0] && e->hi == r[1];
    }
    for (int i = 0; i < s->f40; i++)
        ok &= ((unsigned char *)d->f14)[i] == (unsigned char)((const unsigned *)(p + s->f44))[i];
    for (int i = 0; i < s->f48; i++) {
        const Src_0200b250 *r = (const Src_0200b250 *)(p + s->f4c) + i;
        Dst_0200b250 *e = (Dst_0200b250 *)d->f18 + i;
        ok &= e->w8 == p + r->w8 && e->w10 == p + r->w10 && e->w18 == UINT32_MAX && e->w1c == r->w18;
    }
    for (int i = 0; i < s->f50; i++) {
        const int *r = (const int *)(p + s->f54) + 2 * i;
        DestEntry_0200b2f4 *e = (DestEntry_0200b2f4 *)d->f1c + i;
        ok &= e->f0 == p + r[0] && e->f4 == (unsigned)r[1] && e->f8 == UINT32_MAX;
    }
    duel_model_close(d);
    return ok;
}

#include "animation_loader.h"
static int check_animation(u8 *p, size_t n, unsigned tally[4]) {
    Context o = {0};
    CHECK(n >= 32 && !open_pose(p, 31) && !open_material(p, 31) && !open_texture(p, 31) &&
          !open_color(p, 31));
    gObject3dState = (PcObject3dState){.objects = &o, .count = 1};
    unsigned count = read32(p + 24), at = read32(p + 28);
    if (!memcmp(p, "YICA", 4)) {
        PoseData *d = open_pose(p, n);
        CHECK(d && (unsigned)d->frames == count && (unsigned)d->track_count == read32(p + 52));
        CHECK((void *)d->scale == p + read32(p + 32) && (void *)d->rotation == p + read32(p + 40));
        CHECK((void *)d->translation == p + read32(p + 48) && (void *)d->tracks == p + read32(p + 56));
        o.f80 = d;
        CHECK(Object3d_SetNodeAnimationMode(&o, 0, 0, 1) && Object3d_SetNodeAnimationMode(&o, 1, 0, 1));
        Object3d_Update();
        CHECK(o.simpleflags.value == (count > 1));
        CHECK(Object3d_FreeNodeAnimation(d));
        tally[0]++;
    } else if (!memcmp(p, "YITA", 4)) {
        AnimData *d = o.animdata = open_texture(p, n);
        CHECK(d && d->count == count);
        o.animentries = Object3d_AllocMatrixStates(count);
        for (unsigned i = 0; i < count; i++) {
            AnimGroup *g = d->groups[i];
            CHECK(g->count == read32(p + at + 12 * i));
            unsigned offset = read32(p + at + 12 * i + 8);
            for (int j = 0; j < 5; j++) {
                Anim *a = g->anims[j];
                u8 *src = p + offset + j * 16;
                CHECK(a->count == read32(src) && a->values == p + read32(src + 8) &&
                      (void *)a->lengths == p + read32(src + 12));
            }
        }
        CHECK(Object3d_SetMatrixAnimationMode(&o, 0, 0, 1) && Object3d_SetMatrixAnimationMode(&o, 1, 0, 1));
        Object3d_Update();
        for (unsigned i = 0; i < count; i++)
            CHECK(o.animentries[i].flags.done == !!d->groups[i]->count);
        CHECK(Object3d_FreeMatrixTracks(d) && Object3d_FreeMatrixStates(o.animentries));
        tally[1]++;
    } else if (p[6] == 0x67) {
        TileData *d = o.tiledata = open_material(p, n);
        CHECK(d && d->count == count && !open_color(p, n));
        o.tileentries = Object3d_AllocColourStates(count);
        for (unsigned i = 0; i < count; i++) {
            TileGroup *g = d->groups[i];
            CHECK(g->count == read32(p + at + 16 * i));
            if (!g->count)
                continue;
            unsigned offset = read32(p + at + 16 * i + 12);
            for (int j = 0; j < 13; j++) {
                Cell *c = g->cells[j];
                u8 *src = p + offset + j * 8;
                CHECK((c->width | ((unsigned)c->height << 16)) == read32(src) &&
                      c->data == p + read32(src + 4));
            }
        }
        CHECK(Object3d_SetColourAnimationMode(&o, 0, 0, 1) && Object3d_SetColourAnimationMode(&o, 1, 0, 1));
        Object3d_Update();
        for (unsigned i = 0; i < count; i++)
            CHECK(o.tileentries[i].flags.done == !!d->groups[i]->count);
        CHECK(Object3d_FreeColourTracks(d) && Object3d_FreeColourStates(o.tileentries));
        tally[2]++;
    } else {
        TrackDataA *d = o.trackdataA = open_color(p, n);
        if (!d || d->count != count)
            fprintf(stderr, "track %.4s type %x %x len %zu count %u at %u decoded %d\n", (char *)p,
                    p[6], p[7], n, count, at, d ? (int)d->count : -1);
        CHECK(d && d->count == count && !open_material(p, n));
        o.trackentriesA = Object3d_AllocTextureStates(count);
        for (unsigned i = 0; i < count; i++) {
            TrackA *t = d->tracks[i];
            u8 *src = p + at + 24 * i;
            CHECK((unsigned)t->pad == read32(src));
            if (t->pad)
                CHECK(t->pad8 == p + read32(src + 8) && t->padc == p + read32(src + 12) &&
                      (void *)t->lengths == p + read32(src + 16));
        }
        CHECK(Object3d_SetTextureFrameMode(&o, 0, 0, 1) && Object3d_SetTextureFrameMode(&o, 1, 0, 1));
        Object3d_Update();
        for (unsigned i = 0; i < count; i++)
            CHECK(o.trackentriesA[i].done);
        CHECK(Object3d_FreeTextureTracks(d) && Object3d_FreeTextureStates(o.trackentriesA));
        tally[3]++;
    }
    gObject3dState = (PcObject3dState){0};
    return 0;
}
#include "model_instance.h"
static unsigned submissions, lists_sent, submitted_bytes;
static const u8 *model_start;
static size_t model_size;
static unsigned display_crc = ~0u;
static void check_list(unsigned dma, const void *data, unsigned bytes) {
    const u8 *p = data;
    if (dma != 3 || !bytes || p < model_start || p > model_start + model_size ||
        bytes > model_size - (p - model_start))
        abort();
    for (unsigned i = 0; i < bytes; i++) {
        display_crc ^= p[i];
        for (int j = 0; j < 8; j++)
            display_crc = (display_crc >> 1) ^ ((0u - (display_crc & 1)) & 0xedb88320u);
    }
    submissions++;
    submitted_bytes += bytes;
}
static int check_instance(u8 *p, size_t n) {
    Context o = {0};
    gObject3dState = (PcObject3dState){.count = 1, .limit = 64, .objects = &o};
    Result *model = duel_model_open(p, n);
    CHECK(model);
    CHECK(Object3d_Create(model) == &o);
    CHECK(o.on && o.live && o.self == &o && o.draw && o.release && !Object3d_FindFree());
    Memory_FreeBlock(model);
    unsigned transfers = 0;
    while (o.active) {
        CHECK(TextureVram_ProcessUpload() && ++transfers <= 256);
    }
    CHECK(!o.refs);
    model_start = p;
    model_size = n;
    submissions = 0;
    pc_bind_geometry(check_list);
    Object3d_Draw();
    pc_bind_geometry(NULL);
    lists_sent += submissions;
    CHECK(Object3d_SetModelReleaseFlags(&o));
    for (int i = 0; i < 3; i++) {
        Object3d_Update();
        CHECK(o.on == (i < 2));
    }
    CHECK(Object3d_FindFree() == &o);
    gObject3dState = (PcObject3dState){0};
    return 0;
}
#include "card_model.h"
#include "script_objects.h"
static unsigned model_calls;
static void count_geometry(unsigned dma, const void *ptr, unsigned bytes) {
    if (dma != 3 || !ptr || !bytes)
        abort();
    model_calls++;
}
#include "script_providers.h"
static unsigned shape_words[144], shape_n;
static void shape_sink(unsigned dma, const void *p, unsigned bytes) {
    if (dma != 3 || !bytes || (bytes & 3) || bytes > sizeof shape_words)
        abort();
    memcpy(shape_words, p, bytes);
    shape_n = bytes / 4;
}
static int check_shapes(void) {
    extern int Script_InitShared(int);
    CHECK(Script_InitShared(1) && Script_InitModelPool(1));
    PcCardObject empty = {.shape = {.texture = ""}};
    CHECK(Script_QueueModelLoad(&empty) && empty.flags == 1024 && !duel_pending(0));
    unsigned count;
    const PcScriptPart *parts = duel_script_parts(3, &count);
    CHECK(count >= 2 && parts[1].kind == 3);
    PcCardObject *o = Script_CreateModel(parts[1].commands);
    CHECK(o);
    unsigned *base = o->state.pc;
    pc_bind_geometry(shape_sink);
    CHECK(pc_load_shape_command(o) && o->state.pc == base + 2 && o->shape.texture_address == 94208);
    CHECK(Script_DrawModel(o) && shape_n && o->scale.x == 4096);
    unsigned textured = 0, vertices = 0;
    for (int i = 0; i < 17; i++) {
        PcCardShape s;
        CHECK(pc_decode_card_shape(base + 1, i, &s) && s.mode == 1 && s.count == (i >= 14 ? 3 : 1));
        CHECK(Script_ResetModel(o, &s));
        if (s.texture) {
            textured++;
            const Request *req = duel_pending(0);
            CHECK(req && req->arg == o && req->callback && Script_IsModelBusy(o));
            if (!i) {
                CHECK(!strcmp((const char *)req->name, "/duel3d/field_3d.5tx") && req->a == 196608 &&
                      req->b == 10752);
                shape_n = 0;
                o->flags |= 256;
                o->attributes[3] = UINT16_MAX;
                CHECK(Script_DrawModel(o) && !shape_n);
                req->callback(req->arg);
                CHECK(!Script_IsModelBusy(o));
            }
        }
        shape_n = 0;
        CHECK(Script_DrawModel(o) && shape_n > 23 && shape_words[0] == 0x11 && shape_words[1] == 0x1c);
        CHECK(shape_words[shape_n - 3] == 0x41 && shape_words[shape_n - 2] == 0x12 &&
              shape_words[shape_n - 1] == 1);
        unsigned cursor = shape_n - 3 - 4 * s.count * (s.texture ? 5 : 3);
        for (int k = 0; k < 4 * s.count; k++) {
            if (s.texture) {
                CHECK(shape_words[cursor++] == 0x22);
                int u = (s.uv[k].u * (8 << s.us)) >> 8;
                int v = (s.uv[k].v * (8 << s.vs)) >> 8;
                CHECK(shape_words[cursor++] == ((uint16_t)u | ((unsigned)v << 16)));
            }
            CHECK(shape_words[cursor++] == 0x23);
            CHECK(shape_words[cursor++] == (s.vertices[k].x | ((unsigned)s.vertices[k].y << 16)));
            CHECK(shape_words[cursor++] == s.vertices[k].z);
            vertices++;
        }
    }
    CHECK(textured == 5 && vertices == 92);
    CHECK(Script_ReleaseModel(o));
    parts = duel_script_parts(75, &count);
    CHECK(count && parts[0].kind == 3);
    o = Script_CreateModel((const unsigned *)parts[0].commands + 1);
    CHECK(o);
    base = o->state.pc;
    CHECK(pc_load_shape_command(o) && o->state.pc == base + 4 && o->shape.texture_address == 0x5800 &&
          o->shape.palette == 10752);
    o->flags |= 8;
    o->rotation = (PcCardVector){{1024, -512, 4095}};
    CHECK(Script_DrawModel(o) && shape_words[5] == 0x1a && shape_words[15] == 0x1a &&
          shape_words[25] == 0x1a && shape_words[35] == 0x1b && shape_words[39] == 0x19);
    pc_bind_geometry(NULL);
    CHECK(Script_FreeModelPool() && Script_InitShared(0));
    puts("EUR 40/41: 17 shapes, 92 vertices, 5 texture paths, offsets, rotations and callback OK");
    return 0;
}
#include "review_card_model.inc"
static int check_model_controls(void) {
    int used = duel_live_bytes(0);
    Context o = {0};
    uint16_t colors[] = {0x001f, 0x7c00};
    DestEntry_0200b2f4 pal = {.f0 = (char *)colors, .f4 = 4};
    o.model.f1c = &pal;
    o.model.f28 = 1;
    PcCardObject card = {
        .target = &o, .flags = 0xa07a, .position = {{7, 9, 11}}, .rotation = {{-1, 4096, 2}}};
    card.delta[0].x = 15 * 16;
    card.delta[1].x = -5;
    card.delta[2].x = 8 * 16;
    CHECK(Script_ApplyModelTransform(&card) && o.x == 2 && o.y == 9 && o.z == 11 && o.rx == 65520 && o.ry == 0 &&
          o.rz == 32);
    CHECK(o.armed && colors[0] == 0x3dff && colors[1] == 0x7def && o.f7c.alpha == 15 &&
          o.f60.b17 == 10 && o.colors[0] == 0x7fff);
    card.delta[2].x = -8 * 16;
    card.flags |= 256;
    card.attributes[3] = UINT16_MAX;
    o.active = 1;
    CHECK(Script_ApplyModelTransform(&card) && colors[0] == 15 && colors[1] == 0x3c00 && !o.f7c.alpha);
    CHECK(Object3d_AdjustPaletteBrightness(&o, 0, 0) && colors[0] == 31 && colors[1] == 0x7c00);
    CHECK(Object3d_DiscardPaletteBackup(&o) && !o.armed && !o.f274);
    o.model.f1c = NULL;
    CHECK(Object3d_SetNodeVisibilityMask(&o, -1, 1) && Object3d_SetNodeVisibilityMask(&o, 31, 0) && o.a == 0x7fffffff);
    CHECK(Object3d_SetMaterialEnableMask(&o, 31, 1) && Object3d_SetAlphaScaleMask(&o, 4, 1) && Object3d_SetZeroAlphaMask(&o, 0, 1));
    CHECK(o.enabled == 0x80000000u && o.scale == 16 && o.hidden == 1);
    CHECK(Object3d_SetAlphaScaleMask(&o, -1, 0) && !o.scale && o.enabled == 0x80000000u);
    ModelMaterial *m = Memory_AllocForGroup(2 * sizeof *m, 4, 0);
    CHECK(m);
    memset(m, 0, 2 * sizeof *m);
    o.model.f00 = m;
    CHECK(Object3d_SetMaterialLights(&o, 1, 10) && o.poly.ownlights && !m[1].light0 && m[1].light1 && !m[1].light2 &&
          m[1].light3 && !m[0].light3);
    CHECK(!Object3d_SetMaterialLights(&o, 2, 1) && Object3d_SetMaterialLights(&o, -1, 0) && !o.poly.ownlights);
    unsigned matrices[2][16] = {{1}, {2}};
    CHECK(Object3d_SetTextureMatrixOverride(&o, 31, matrices[1]) && Object3d_SetTextureMatrixOverride(&o, 0, matrices[0]));
    CHECK(o.f280[31] == matrices[1] && o.f280[0] == matrices[0] && !o.f280[1] &&
          !Object3d_SetTextureMatrixOverride(&o, 32, NULL));
    CHECK(Object3d_FreeResources(&o) && duel_live_bytes(0) == used);
    const int counts[3] = {4, 2, 3};
    CHECK(Script_SetModelRanges(counts) && Script_ResetModelDrawCounter());
    card.attributes[1] = 1;
    CHECK(pc_card_polygon(&card) == 4 && pc_card_polygon(&card) == 5 && pc_card_polygon(&card) == 4);
    card.attributes[1] = 2;
    card.attributes[2] = 2;
    CHECK(pc_card_polygon(&card) == 8);
    puts("Model controls: independent masks, lights and host matrices OK");
    return 0;
}
static int check_card_input(void) {
    extern int Script_InitShared(int), Script_GetSharedValue(int);
    unsigned n;
    int before = duel_live_bytes(0);
    CHECK(Script_InitShared(1) && Script_InitModelPool(112));
    Context objects[2] = {0};
    gObject3dState.objects = objects;
    gObject3dState.count = 2;
    CHECK(TextureVram_Init(3, 16, 0x18000, 0, 0x3000));
    const PcScriptPart *initial = duel_script_parts(0, &n);
    CHECK(n > 60 && initial[59].kind == 3 && initial[60].kind == 3);
    const PcScriptPart *effects = duel_script_parts(4, &n);
    const PcScriptPart *focus = duel_script_parts(PC_FOCUS_SCRIPT, &n);
    const unsigned *tables[] = {(const unsigned *)focus[0].commands + 1,
                                (const unsigned *)initial[55].commands + 6,
                                (const unsigned *)effects[0].commands + 2};
    const int lengths[] = {10, 115, 174};
    unsigned loaded = 0, missing = 0, absent = 0;
    pc_bind_geometry(count_geometry);
    for (unsigned t = 0; t < 3; t++) {
        PcCardInput input;
        CHECK(!pc_decode_card_input(tables[t], lengths[t], &input));
        for (int i = 0; i < lengths[t]; i++) {
            CHECK(pc_decode_card_input(tables[t], i, &input));
            PcCardObject *o = Script_CreateModel(effects[0].commands);
            CHECK(o);
            int ok = Script_LoadModel(o, &input, -1, -1);
            if (t == 1 && i >= 112) {
                CHECK(!ok && !o->target && Script_GetSharedValue(28) == 1 && !(o->flags & 1));
                missing++;
            } else if (t == 2 && i == 21) {
                CHECK(!strcmp(input.file, "/effect/e0009_back.narc.LZ") && !ok && !o->target);
                absent++;
            } else {
                CHECK(ok && o->target && o->target->self == o->target && !Script_GetSharedValue(28));
                CHECK(o->flags == 0xf023 && o->delta[0].x == 0x1f0 &&
                      o->state.pc == effects[0].commands);
                for (int k = 0; k < 6; k++)
                    CHECK(o->axes[k].id == -1);
                while (o->target->active)
                    CHECK(TextureVram_ProcessUpload());
                Object3d_Update();
                Object3d_Draw();
                loaded++;
            }
            void *archive = o->resources[0];
            CHECK(Script_ReleaseModel(o));
            for (int k = 0; k < 3; k++) {
                if (ok)
                    CHECK(duel_block_length(archive));
                Object3d_Update();
            }
            CHECK(!duel_block_length(archive));
            CHECK(!objects[0].on && !objects[1].on);
        }
    }
    CHECK(loaded == 295 && missing == 3 && absent == 1 && model_calls);
    unsigned effect_calls = model_calls;
    const int sizes[PC_TABLE_COUNT] = {29, 18, 56, 614, 14, 1, 2, 4, 2, 7, 7, 9, 1, 7, 1};
    int credits = duel_script_header(PC_CREDIT_PAIRS) != NULL;
    int cards = duel_script_header(PC_CARD_LIST) != NULL;
    int shop = duel_script_header(PC_SHOP_PACK) != NULL;
    unsigned models = 0, tracks = 0, shapes = 0;
    for (int i = 0; i < PC_TABLE_COUNT; i++) {
        const unsigned *site = pc_table_operand(i);
        if ((i >= PC_SHOP_BASE_MODELS && !shop) || (i >= PC_DECK_MODELS && !cards) ||
            (i >= PC_CREDIT_SHAPES && !credits)) {
            CHECK(!site);
            continue;
        }
        CHECK(site && !duel_track_at(site, sizes[i]) && !duel_input_at(site, sizes[i]) &&
              !duel_config_at(site, sizes[i]));
        for (int j = 0; j < sizes[i]; j++) {
            PcCardInput input;
            PcCardShape shape;
            int model = pc_decode_card_input(site, j, &input);
            int track = pc_decode_card_track(site, j, &input);
            int geometry = pc_decode_card_shape(site, j, &shape);
            CHECK(model == (i <= PC_PLANES || i == PC_SHOP_BASE_MODELS ||
                            i == PC_SHOP_PACK_MODELS || i == PC_DECK_MODELS || i == PC_CREDIT_MODEL));
            CHECK(track == (i >= PC_PLANES && i <= PC_FLOAT));
            CHECK(geometry == (i == PC_EXTRA_SHAPES || i == PC_PLANE_SHAPES ||
                               i == PC_SHOP_SHAPES || i == PC_PACK_SHAPE || i == PC_CREDIT_SHAPES));
            if (i == PC_PACK_SHAPE)
                CHECK(shape.format == 5 && shape.us == 3 && shape.vs == 4);
            if (geometry) {
                shapes++;
                continue;
            }
            if (track)
                tracks++;
            if (!model)
                continue;
            PcCardObject *obj = Script_CreateModel(initial[2].commands);
            CHECK(obj);
            int ok = Script_LoadModel(obj, &input, -1, -1);
            if (!ok)
                fprintf(stderr, "Missing model %d/%d %s\n", i, j, input.file);
            CHECK(ok && obj->target);
            while (obj->target->active)
                CHECK(TextureVram_ProcessUpload());
            Object3d_Update();
            Object3d_Draw();
            CHECK(Script_ReleaseModel(obj));
            for (int k = 0; k < 3; k++)
                Object3d_Update();
            models++;
        }
    }
    CHECK(models == (credits ? 736u : cards ? 735u : shop ? 726u : 717u) && tracks == 629 &&
          shapes == (credits ? 21u : cards ? 14u : shop ? 13u : 6u));
    PcCardInput plane, guard, pose;
    CHECK(pc_decode_card_input(pc_table_operand(PC_PLANES), 0, &plane));
    CHECK(pc_decode_card_track(pc_table_operand(PC_GUARD), 0, &guard));
    CHECK(pc_decode_card_track(pc_table_operand(PC_FLOAT), 0, &pose));
    PcCardObject *swap = Script_CreateModel(initial[2].commands);
    CHECK(swap && Script_LoadModel(swap, &plane, -1, -1));
    while (swap->target->active)
        CHECK(TextureVram_ProcessUpload());
    /* m4007 has four nodes. A single-track pose cannot replace its original. */
    void *old_pose = swap->target->f80;
    CHECK(old_pose && !Script_LoadModelAnimation(swap, 1, 1, &pose) && swap->target->f80 == old_pose);
    CHECK(Script_LoadModelAnimation(swap, -1, 5, &plane) && swap->target->animdata && swap->target->f80);
    Object3d_Update();
    Object3d_Draw();
    CHECK(Script_ReleaseModel(swap));
    for (int k = 0; k < 3; k++)
        Object3d_Update();
    CHECK(pc_decode_card_input(pc_table_operand(PC_PLANES), 1, &plane));
    swap = Script_CreateModel(initial[2].commands);
    CHECK(swap && Script_LoadModel(swap, &plane, -1, -1));
    while (swap->target->active)
        CHECK(TextureVram_ProcessUpload());
    CHECK(Script_LoadModelAnimation(swap, 0, 4, &guard) && Script_LoadModelAnimation(swap, 1, 1, &pose));
    CHECK(swap->target->pose_archive == swap->resources[2] &&
          swap->target->texture_archive == swap->resources[1]);
    Script_SetAnimationModes(swap, 0, 1, 0);
    Object3d_Update();
    Object3d_Draw();
    CHECK(Script_UnloadModelAnimation(swap, 1, 1) && !swap->target->f80 && !swap->resources[2]);
    CHECK(Script_UnloadModelAnimation(swap, 0, 4) && !swap->target->animdata && !swap->resources[1]);
    CHECK(Script_LoadModelAnimation(swap, -1, 5, &plane) && swap->target->animdata && !swap->target->f80);
    Object3d_Update();
    Object3d_Draw();
    CHECK(Script_ReleaseModel(swap));
    for (int k = 0; k < 3; k++)
        Object3d_Update();
    printf("EUR extension %u models, %u track descriptors, %u shapes OK\n", models, tracks, shapes);
    PcScriptSlot *slot = Script_GetCurrent();
    const PcScriptPools pool = {.create = {[3] = Script_CreateModel}, .release = {[3] = Script_ReleaseModel}};
    CHECK(pc_replace_script(slot, duel_script_header(4), &pool));
    PcCardObject *o = slot->entries[0].ptr;
    unsigned *start = o->state.pc;
    for (int tick = 0; tick < 35; tick++) {
        CHECK(pc_run_command(&o->state, &pool) && o->state.pc == start);
        o->state.timer++;
    }
    CHECK(!pc_run_command(&o->state, &pool) && o->state.pc == start + 1);
    CHECK(pc_load_card_command(o) && o->state.pc == start + 3 && o->target && o->animation == 3);
    while (o->target->active)
        CHECK(TextureVram_ProcessUpload());
    CHECK(Script_ReleaseModel(o));
    for (int k = 0; k < 3; k++)
        Object3d_Update();
    pc_release_parts(slot, &pool);
    *slot = (PcScriptSlot){0};
    for (unsigned j = 0; j <= 60; j++)
        if (initial[j].kind == 3) {
            PcCardObject *entry = Script_CreateModel(initial[j].commands);
            slot->entries[slot->count++] = (PcScriptEntry){3, entry, initial[j].commands};
        }
    PcCardObject *owner = Script_FindObject(slot, 3, 57), *child = Script_FindObject(slot, 3, 58);
    CHECK(owner && child && owner->state.pc == initial[59].commands &&
          child->state.pc == initial[60].commands);
    for (int tick = 0; tick < 2; tick++) {
        PcCardObject *entry = tick ? child : owner;
        CHECK(!pc_run_command(&entry->state, &pool));
        CHECK(pc_load_card_command(entry) && entry->target);
    }
    CHECK(child->borrowed && child->resources[0] == owner->resources[0] &&
          child->target->parent == owner->target);
    while (owner->target->active)
        CHECK(TextureVram_ProcessUpload());
    Object3d_Draw();
    CHECK(Script_ReleaseModel(child) && duel_block_length(owner->resources[0]));
    pc_release_parts(slot, &pool);
    *slot = (PcScriptSlot){0};
    for (int i = 0; i < 3; i++)
        Object3d_Update();
    pc_bind_geometry(NULL);
    gObject3dState = (PcObject3dState){0};
    CHECK(Script_FreeModelPool() && duel_live_bytes(0) == before);
    printf("EUR 42/43: %u loaded, %u missing files, %u incomplete, %u animated lists and shared parent "
           "OK\n",
           loaded, missing, absent, effect_calls);
    return 0;
}
static const PcScriptPools model_pools = {
    .create = {[1] = Script_CreateCamera, [2] = Script_CreateLightSet, [3] = Script_CreateModel},
    .release = {[1] = Script_ReleaseCamera, [2] = Script_ReleaseLightSet, [3] = Script_ReleaseModel}};
static int run_camera(void *o) { return pc_update_camera(o, &model_pools); }
static int run_light(void *o) { return pc_update_light(o, &model_pools); }
static int run_card(void *o) { return pc_update_card(o, &model_pools); }
#include "focus_draw.inc"
static int check_message_timing(void);
static int check_board_attacks(void);
static int check_first_script(unsigned budget, int integrated) {
    extern int Script_InitShared(int);
    unsigned key = gSharedState.unkb84, language = gSave.language;
    BoardMessage *board = &gOv002_DuelEffects;
    if (integrated) {
        gSharedState.unkb84 = 21; /* EUR duel-setup at 43409 */
        gSave.language = 3;
        CHECK(ScriptPlayer_Init());
        CHECK(ScriptPlayer_SetOption(2, 1) && ScriptPlayer_SetObjectLimit(3, 112));
    } else {
        CHECK(Script_InitShared(1) && Script_InitCameraPool(1) && Script_InitLightPool(1) && Script_InitModelPool(112));
    }
    Context objects[112] = {0};
    gObject3dState.objects = objects;
    gObject3dState.count = 112;
    CHECK(TextureVram_Init(3, 16, 0x18000, 0, 0x3000));
    const PcScriptOps ops = {.update = {[1] = run_camera, [2] = run_light, [3] = run_card},
                             .draw = {[1] = Script_ApplyCamera, [2] = Script_ApplyLights, [3] = Script_DrawModel},
                             .reference = duel_command_ref};
    PcScriptPlayer *player = &gScriptPlayer;
    player->current = 0;
    PcScriptSlot *slot = Script_GetCurrent();
    unsigned count;
    const PcScriptPart *parts = duel_script_parts(0, &count);
    CHECK(count == 67 && !slot->count);
    PcScriptSlot *other = slot + 1;
    if (integrated) {
        extern void *duel_path_at(unsigned);
        extern int Script_GetSharedValue(int);
        CHECK(!other->count && !player->users);
        Ov002_InitDuelEffects(board);
        CHECK(player->users == 2 && player->state == 1);
        CHECK(board->scripts[0] == slot && slot->count == 67);
        CHECK(board->scripts[1] == other && other->count == 12);
        CHECK(Script_GetSharedValue(6) == 43 && !Script_GetSharedValue(7));
        CHECK(Script_GetSharedValue(4) == 3);
        for (int j=0;j<69;j++) {
            CHECK(duel_path_at(j) == board->paths[j].name);
            CHECK(!board->paths[j].name[0] && board->paths[j].id == -1);
        }
        CHECK(board->first == -1 && board->card_id == -1 && board->enabled == 1);
        CHECK(board->focus == 62 && board->active[1].side && board->active[1].slot == 31);
        CHECK(!duel_path_at(69) && !duel_path_at(124));
    } else {
        slot->script = duel_script_header(0);
        pc_create_parts(slot, parts, count, &model_pools);
        parts = duel_script_parts(1, &count);
        CHECK(count == 12 && !other->count);
        other->script = duel_script_header(1);
        pc_create_parts(other, parts, count, &model_pools);
    }

    /* Isolated board inputs captured at 44039 before script frame 1. */
    extern int Script_SetSharedValue(unsigned, unsigned);
    const unsigned inputs[24] = {
        [0] = 1, [2] = 26, [3] = 1, [4] = 3, [6] = 43, [10] = 40, [11] = 40, [23] = 8};
    for (unsigned j = 0; j < 24; j++)
        if (!integrated || (j!=4 && j!=6 && j!=7))
            CHECK(Script_SetSharedValue(j, inputs[j]));
    pc_bind_geometry(count_geometry);
    for (int frame = 1; frame <= 2; frame++) {
        CHECK(integrated ? ScriptPlayer_Update() : pc_update_scripts(player, &ops));
        Object3d_Update();
        CHECK(integrated ? ScriptPlayer_Draw() : pc_draw_scripts(player, &ops));
        Object3d_Draw();
        CHECK(pc_pending_uploads() == (frame == 1 ? 9 : 9 - budget));
        if (integrated && getenv("GX_MODEL_TRACE")) {
            printf("budget %u pending %u\n", budget, pc_pending_uploads());
            /* The EUR observer reads camera record 0 at 0218fd10.
             * The active GX matrix may now belong to the last model. */
            printf("view %d %d 0", frame - 1, frame);
            for (int i = 0; i < 12; i++)
                printf(" %u", (unsigned)Object3d_GetView(0)->view.m[i]);
            puts("");
            for (int i = 0; i < 112; i++)
                if (objects[i].on) {
                    Context *t = &objects[i];
                    unsigned anim;
                    memcpy(&anim, &t->simpleflags, 4);
                    unsigned fields[] = {t->x,
                                         t->y,
                                         t->z,
                                         t->rx | ((unsigned)t->ry << 16),
                                         t->rz,
                                         t->sx,
                                         t->sy,
                                         t->sz,
                                         t->flags,
                                         t->colors[0] | ((unsigned)t->colors[1] << 16),
                                         t->colors[2] | ((unsigned)t->colors[3] << 16),
                                         t->a,
                                         t->enabled,
                                         t->scale,
                                         t->hidden,
                                         t->flags2,
                                         anim,
                                         !!t->parent};
                    printf("model %d %d %d", frame - 1, frame, i);
                    for (int k = 0; k < 18; k++)
                        printf(" %u", fields[k]);
                    puts("");
                }
        }
        pc_move_resident_textures();
        if (frame == 1)
            for (unsigned i = 0; i < budget; i++)
                CHECK(TextureVram_ProcessUpload());
    }
    player->current = 0;
    if (budget == 4)
        CHECK(!check_focus_draw(slot));
    if (integrated) {
        if (budget == 8)
            CHECK(!check_board_attacks());
        if (budget == 9)
            CHECK(!check_message_timing());
        CHECK(Script_Close(slot) && player->users == 1 && other->script);
        CHECK(Script_Close(other) && !player->users && !player->state);
        CHECK(ScriptPlayer_Finish());
        CHECK(!slot->script && !other->script);
        *board = (BoardMessage){0};
        gSave.language = language;
        gSharedState.unkb84 = key;
    } else {
        pc_release_parts(slot, &model_pools);
        pc_release_parts(other, &model_pools);
        *other = (PcScriptSlot){0};
        *slot = (PcScriptSlot){0};
    }
    while (TextureVram_ProcessUpload()) {
    }
    for (int i = 0; i < 3; i++)
        Object3d_Update();
    pc_bind_geometry(NULL);
    gObject3dState = (PcObject3dState){0};
    CHECK(Script_FreeModelPool() && Script_FreeLightPool() && Script_FreeCameraPool() && !duel_live_bytes(0));
    return 0;
}
static int check_models(void) {
    CHECK(TextureVram_Init(3, 16, 0x18000, 0, 0x3000));
    CHECK(Object3d_InitView(0, 0) && Object3d_InitView(1, 1));
    unsigned tally[4] = {0};
    char path[64], previous[64] = {0}, member[136];
    unsigned archives = 0, models = 0, files = 0, size, crc;
    int baseline = duel_live_bytes(0);
    void *buf = NULL;
    FILE *f = fopen("archive-check.txt", "r");
    CHECK(f);
    while (fscanf(f, "%63s %135s %u %x", path, member, &size, &crc) == 4) {
        if (strcmp(previous, path)) {
            if (buf)
                duel_free(buf);
            strcpy(previous, path);
            buf = duel_file_load(path, 4, 0);
            CHECK(buf);
            archives++;
        }
        size_t length = duel_block_length(buf), n;
        CHECK(length > 16 && !duel_arc_member(buf, length - 1, member, &n));
        CHECK(!duel_arc_member(buf, length, "ARC:/missing.file", &n));
        unsigned char *p = duel_arc_member(buf, length, member, &n);
        CHECK(p && size == n);
        unsigned actual = ~0u;
        for (size_t i = 0; i < n; i++) {
            actual ^= p[i];
            for (unsigned j = 0; j < 8; j++)
                actual = (actual >> 1) ^ ((0u - (actual & 1)) & 0xedb88320u);
        }
        CHECK(~actual == crc);
        int before = duel_live_bytes(0);
        CHECK(!duel_model_open(p, n < 95 ? n : 95));
        if (n >= 4 && !memcmp(p, "YIMD", 4)) {
            CHECK(duel_model_check(p, n));
            if (check_instance(p, n)) {
                fprintf(stderr, "model %s\n", path);
                return 1;
            }
            models++;
        } else {
            CHECK(!duel_model_open(p, n));
            CHECK(!check_animation((u8 *)p, n, tally));
        }
        CHECK(duel_live_bytes(0) == before);
        files++;
    }
    if (buf)
        duel_free(buf);
    CHECK(feof(f) && !ferror(f) && !fclose(f));
    CHECK(archives == 362 && files == 918 && models == 362 && duel_live_bytes(0) == baseline);
    CHECK(tally[0] == 261 && tally[1] == 74 && tally[2] == 189 && tally[3] == 32);
    puts("EUR 556 animations: decode, first update and release OK");
    printf("EUR original GX callback %u lists %u bytes CRC %08x\n", lists_sent, submitted_bytes,
           ~display_crc);
    CHECK(lists_sent == 2548 && submitted_bytes == 3733188 && ~display_crc == 0x32f73fea);
    puts("EUR 362 NARC archives, 918 payload CRCs, 362 decoded YIMD models and cleanup OK");
    return 0;
}

#include "board_graphics.inc"
#include "field_marks.inc"
#include "field_setup.inc"
#include "review_field_uploads.inc"
#include "phase_buttons.inc"
#include "panels.inc"
#include "field_map.inc"
#include "arrow.inc"
#include "font.inc"
static int check_menu_update(void);
#include "sound.inc"
#include "card_details.inc"
#include "life_draw.inc"
#include "field_keys.inc"
#include "result_draw.inc"
#include "menu_input.inc"
#include "menu_update.inc"
#include "message_timing.inc"
#include "video_entry.inc"
#include "duel_entry.inc"
#include "opening_pixels.inc"
#include "display_layers.inc"
#include "raster_grid.inc"
#include "janken_input.inc"
int main(int argc, char **argv) {
    CHECK((argc == 4 || argc == 5 || argc == 6) && !check_scripts(argv[3], argv[2]) && duel_records_load(argv[2]) &&
          !card_open_eur(argv[3]) && card_open_eur(argv[1]));
    if (duel_script_header(PC_SHOP_BACKGROUND))
        CHECK(!check_shop_slots());
    if (duel_script_header(PC_CARD_LIST))
        CHECK(!check_card_slots());
    if (argc == 6)
        return opening_pixels(argv[4],argv[5]);
    if (argc == 5)
        return check_duel_entry(argv[4]);
    CHECK(!check_display_layers());
    CHECK(!check_sound());
    CHECK(!check_janken_input());
    CHECK(!check_raster_grid());
    CHECK(!check_face_order());
    CHECK(!check_font());
    FILE *rom = fopen(argv[1], "rb");
    CHECK(rom && exercise_card_tables());
    unsigned char expected[0x640];
    unsigned checked = 0;
    unsigned char seen[1460] = {0};
    unsigned short Card_GetIndex(int);
    for (int id = 3999; id < 7040; id++) {
        unsigned index = Card_GetIndex(id);
        if (!index && id != 3999)
            continue;
        CHECK(index < 1460 && !seen[index]);
        seen[index] = 1;
        unsigned char *mark = (unsigned char *)&gSave + 0xf6c + index;
        *mark = 0x91;
        size_t n = index ? 0x434 : 0x640;
        CHECK(!fseek(rom, 34646016L + (index ? 0x640 + (index - 1) * 0x434 : 0), SEEK_SET));
        CHECK(fread(expected, 1, n, rom) == n);
        void *p = Card_LoadSmallPicture(id);
        CHECK(*mark == 0x93 && duel_block_length(p) == n && !memcmp(p, expected, n));
        GraphicsLoadRequest obj;
        GraphicsLoad_Init(&obj);
        obj.file = p;
        obj.layer = 4;
        obj.tileOffset = 0x280;
        obj.paletteOffset = -1;
        PcSpriteView view;
        CHECK(pc_graphics_load(&obj, &view) && view.count == 1 && view.data == (u8 *)p + n - 1028);
        CHECK(!memcmp(host_obj_tiles[0] + 0x280, expected + n - 1024, 1024));
        void Card_SetDuelUseMark(int, int);
        Card_SetDuelUseMark(id, 1);
        CHECK(*mark == 0x97 && Card_HasMark(id, 2));
        Card_SetDuelUseMark(id, 0);
        CHECK(*mark == 0x93 && !Card_HasMark(id, 2) && Card_HasMark(id, 1));
        Memory_Free(p);
        int slot = index % 7;
        int tile = Ov002_LoadSmallCardTiles(NULL, slot, index ? id : 0);
        CHECK(tile == 0x12800 + slot * 1024 &&
              !memcmp(host_obj_tiles[1] + tile, expected + n - 1024, 1024));
        if (!index)
            CHECK(!memcmp(extended_obj[1], expected + 28, 512));
        checked++;
    }
    fclose(rom);
    CHECK(checked == 1460);
    CHECK(!check_details());
    void CardData_Free(void);
    CardData_Free();
    CHECK(!duel_live_bytes(0));
    extern u8 host_io[8192];
    for (int mode = 0; mode < 4; mode++) {
        u8 *options = (u8 *)&gSave + 4;
        *options = (*options & ~24) | (mode << 3);
        CHECK(pc_field_layout() == (unsigned)mode);
        for (int kind = 0; kind < 3; kind++) {
            int duration = kind == 2 ? 48 : kind ? 56 : 40;
            PcFieldSequence seq = {.state = kind == 2 ? 4 : 3, .index = kind ? 3 : 0};
            for (int frame = 1; frame <= duration; frame++) {
                CHECK(seq.state);
                if (kind == 2)
                    Ov002_UpdateNextTurnBanner(&seq);
                else
                    Ov002_UpdatePhaseBanner(&seq);
                int32_t matrix[4];
                memcpy(matrix, gOv002_SubBg3Transform, sizeof matrix);
                if (frame == 1)
                    CHECK(matrix[0] == (kind == 2 ? 480 : 136));
                if (frame == 16) {
                    CHECK(matrix[0] == 256 && matrix[1] == (256 << 16));
                    CHECK(matrix[2] == (mode % 2 ? 12 : -12) * 256);
                    CHECK(matrix[3] == (mode / 2 ? -72 : -88) * 256);
                }
                if (kind == 2 && frame == 47) {
                    memcpy(matrix, gOv002_SubBg2Transform, sizeof matrix);
                    CHECK(matrix[0] == 480);
                }
            }
            CHECK(!seq.state && !(host_io[0x1001] & 12));
        }
    }
    gSave.language = 3;
    if (getenv("GX_TEST_DECKS")) {
        extern int exercise_decks(const char *);
        CHECK(exercise_decks(getenv("GX_TEST_DECKS")));
    }
    PcLifeHud display = {.visible = 1, .character = {1, 2}, .second = 3};
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    Ov002_EnableDuelStatus(&display, 1);
    CHECK(display.enabled && display.visible && display.held);
    CHECK(Layer_GetSpriteMapping(4) == 0 && Layer_GetSpriteMapping(9) == 2);
    CHECK((host_io[1] & 0x1e) == 0x10 && host_io[0x245] == 0x82 && host_io[0x246] == 0x8a);
    Ov002_SetDuelStatusVisible(&display, 0);
    CHECK(!display.visible && !(host_io[1] & 0x1e) && host_io[0x245] == 0x80 && host_io[0x246] == 0x80);
    for (int type = 1; type <= 3; type++) {
        gSharedState.duelType = type;
        gSharedState.duelResult = type;
        display.countdown = 1;
        Ov002_SetDuelStatusVisible(&display, 1);
        CHECK(display.visible && !duel_live_bytes(0));
    }
    extern int Duel_IsShadowDuel(void);
    extern char *SysWork_GetStoryEvent(void);
    gSharedState.duelType = 0;
    gSharedState.duelResult = 0;
    SysWork_GetStoryEvent()[0x14] = 0x38;
    gSave.system.chapter = 44;
    CHECK(Duel_IsShadowDuel());
    gSave.system.chapter = 45;
    CHECK(!Duel_IsShadowDuel());
    gSave.system.chapter = 44;
    gSharedState.duelType = 3;
    CHECK(!Duel_IsShadowDuel());
    gSharedState.duelType = 0;
    PcLifeHud *hud = &gOv002_DuelStatus;
    *hud = (PcLifeHud){.visible = 1, .character = {1, 2}, .second = 0};
    for (int type = 0; type < 3; type++) {
        gSharedState.duelType = type;
        hud->enabled = 0;
        sound_calls = 0;
        BoardMessage *message = &gOv002_DuelEffects;
        message->mode = -1;
        message->waiting = 1;
        message->flag = 42;
        PcFieldSequence start = {0};
        pc_open_round(&start, 1, 0, unexpected_close);
        if (type) {
            for (int tick = 1; tick <= 114; tick++) {
                CHECK(start.state == 1);
                Ov002_AnimateRoundBanner(&start, trace_effect, unexpected_close);
                CHECK(sound_calls == 1 && last_id == 0x8a);
            }
        }
        CHECK(start.state == 2 && !start.step && !start.timer);
        CHECK(message->mode == 0x1a && !message->waiting &&
              message->flag == 42);
        for (int frame = 1; frame <= 104; frame++) {
            CHECK(start.state == 2 && !hud->enabled);
            pc_animate_start(&start, trace_effect);
            CHECK(sound_calls == !!type + (frame >= 13));
        }
        CHECK(!start.state && hud->enabled && last_id == 136);
    }
    gSharedState.duelType = 0;
    for (int state = 6; state <= 9; state++) {
        PcFieldSequence result = {.state = state};
        hud->visible = 0;
        sound_calls = 0;
        for (int tick = 1; tick <= 138; tick++) {
            CHECK(result.state == state && !hud->visible);
            pc_update_field(&result, trace_effect);
            CHECK(sound_calls == (tick >= 5));
        }
        CHECK(last_id == (state == 6 ? 0x8d : state == 7 ? 0x8b : 0x8c));
        CHECK(!result.state && hud->visible && !duel_live_bytes(0));
    }
    puts("EUR chapter boundary, three modes, title 114, start 104, results 138 and effect requests OK "
         "(no audio)");
    card_begin_batch();
    void *a = File_Load("/duel2d/cursor.LZ5bg", 4, 0);
    void *b = duel_file_load("duel2d/cursor.LZ5bg", 4, 2);
    size_t n = duel_block_length(a);
    CHECK(n > 16 && n == duel_block_length(b) && a != b && !memcmp(a, b, n));
    CHECK(duel_live_bytes(0) == (int)n && duel_live_bytes(2) == (int)n);
    ((unsigned char *)a)[0] ^= 1;
    CHECK(memcmp(a, b, n));
    GraphicsLoadRequest load;
    memset(&load, 0xff, sizeof load);
    CHECK(!GraphicsLoad_Init(&load) && !load.file && !load.layer && load.width == 32 &&
          load.height == 32);
    load.file = b;
    load.layer = 9;
    load.tileOffset = 0x1ffff;
    load.paletteOffset = -1;
    CHECK(!pc_graphics_load(&load, NULL));
    load.tileOffset = 0;
    ((u8 *)a)[20] = 0;
    ((u8 *)a)[21] = 0;
    load.file = a;
    CHECK(!pc_graphics_load(&load, NULL));
    Memory_Free(a);
    duel_free(b);
    card_submit();
    /* EUR dialog_base: 256 colours, three rows of 32 tiles. */
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    extern u8 host_io[8192], host_vram[0xa4000];
    for (int screen = 0; screen < 2; screen++) {
        u16 control = 0x1e80;
        memcpy(host_io + 4096 * screen + 12, &control, 2);
        GraphicsLoad_Init(&load);
        load.file = File_Load("duel2d/dialog_base.LZ5bg", 4, 0);
        load.layer = 2 + screen * 5;
        CHECK(duel_block_length(load.file) == 6904);
        CHECK(!GraphicsLoad_Run(&load));
        u8 *memory = host_vram + screen * 0x80000;
        const u8 *src = load.file;
        CHECK(!memcmp(memory + 0xf000, src + 568, 192));
        CHECK(!memcmp(memory, src + 760, 6144));
        CHECK(!memcmp(host_palette + screen * 1024, src + 28, 512));
        if (screen) {
            extern u8 host_sub_bg_ext[0x8000];
            PcRequestTarget target = {.mode = 7, .flag = 1, .palette_slot = 2};
            u8 original[512];
            memcpy(original, host_sub_bg_ext, sizeof original);
            memset(host_sub_bg_ext+0x4000, 0, 512);
            pc_upload_request(&target, load.file);
            CHECK(!memcmp(host_sub_bg_ext+0x4000, src+28, 512));
            CHECK(!memcmp(host_sub_bg_ext, original, sizeof original));
        }
        /* No rectangle: the original loader selects the screen block at
         * (0,0), not a second displacement on top of BGxCNT. */
        memset(memory+0xf000,0xff,192);
        memset(memory+0xf800,0xff,192);
        load.map = 0x800;
        CHECK(pc_graphics_load(&load, NULL));
        CHECK(!memcmp(memory+0xf000,src+568,192));
        CHECK(memory[0xf800]==0xff && memory[0xf801]==0xff);
        /* Explicit 32-cell boundary preserves the first destination. */
        load.useArea = 1;
        load.right = 32;
        load.bottom = 3;
        CHECK(pc_graphics_load(&load, NULL));
        CHECK(!memcmp(memory+0xf800,src+568,192));
        load.map = 3;
        CHECK(!pc_graphics_load(&load, NULL));
        load.map = 0x100000;
        CHECK(!pc_graphics_load(&load, NULL));
        load.map = 0;
        if (!screen) {
            u8 banks[2], saved[192];
            memcpy(banks,host_io+0x245,2);
            host_io[0x245] = 0x81;
            host_io[0x246] = 0x89;
            memcpy(saved,host_obj_tiles[0]+0x7000,sizeof saved);
            load.map = 0x800;
            CHECK(pc_graphics_load(&load,NULL));
            CHECK(!memcmp(saved,host_obj_tiles[0]+0x7000,sizeof saved));
            CHECK(!memcmp(host_obj_tiles[0],src+760,6144));
            memcpy(host_io+0x245,banks,2);
            load.map = 0;
        }
        load.useArea = 0;
        load.right = load.bottom = 0;
        /* A sheet can be staged before switching to 256 colors. The map,
         * unlike the tile transfer, must agree with the current mode. */
        u16 staged = 0x1e00;
        memcpy(host_io + 4096 * screen + 12, &staged, 2);
        CHECK(!pc_graphics_load(&load, NULL));
        load.map = -1;
        load.paletteOffset = 512;
        load.extendedSlot = 0;
        CHECK(!pc_graphics_load(&load, NULL));
        load.extendedSlot = 7;
        u8 before[1024];
        memcpy(before, host_palette + screen * 1024, sizeof before);
        memory[0] ^= 1;
        CHECK(pc_graphics_load(&load, NULL));
        CHECK(!memcmp(memory, src + 760, 6144));
        CHECK(!memcmp(before, host_palette + screen * 1024, sizeof before));
        memcpy(host_io + 4096 * screen + 12, &control, 2);
        Memory_Free(load.file);
    }
    PcMenu *menu = pc_menu_state();
    menu->mode = -1;
    Ov002_LoadDialogCursor(menu);
    CHECK(!memcmp(menu->palette, host_palette + 0x740, 32));
    Ov002_LoadCardListSprites(menu);
    CHECK(gOv002_PortraitExpressionLetters[0] == 'n' && gOv002_PortraitExpressionLetters[1] == 's' &&
          gOv002_PortraitExpressionLetters[2] == 'a');
    const char *phases[] = {"dp", "sp", "m1", "bp", "m2", "ep"};
    extern void *GraphicsFile_GetSpriteTiles(void *);
    for (int local = 0; local < 2; local++) {
        gOv002_DuelInfo[1] = local;
        PcLifeHud hud = {.enabled = 1, .visible = 1, .first = local, .character = {1, 2}};
        for (int phase = 0; phase < 6; phase++) {
            hud.first = phase % 2;
            Ov002_LoadStatusPhase(&hud, phase);
            char path[96];
            snprintf(path, sizeof path, "duel2d/MOBJ/phase_s_%s.LZ5bg", phases[phase]);
            void *file = File_Load(path, 4, 0);
            u8 *tiles = GraphicsFile_GetSpriteTiles(file);
            for (int i = 0; i < 10; i++)
                CHECK(!memcmp(host_obj_tiles[0] + 0x2980 + i * 128, tiles + 128 * ((i % 2) * 5 + i / 2),
                              128));
            Memory_Free(file);
        }
        for (int side = 0; side < 2; side++) {
            for (int kind = 0; kind < 3; kind++) {
                Ov002_LoadDuelistPortrait(&hud, side, kind);
                CHECK(hud.portrait[side] == kind);
                char path[96];
                snprintf(path, sizeof path, "duel2d/MOBJ/chr_%03d%c.LZ5bg", side + 1, "nsa"[kind]);
                void *file = File_Load(path, 4, 0);
                u8 *tiles = GraphicsFile_GetSpriteTiles(file);
                CHECK(!memcmp(host_obj_tiles[0] + (side == local ? 0x400 : 0x1400), tiles, 0x1000));
                Memory_Free(file);
            }
        }
        Ov002_SetDuelistExpression(&hud, local, 1);
        CHECK(hud.timer[local] == 60 && hud.portrait[local] == 1);
        for (int frame = 0; frame < 59; frame++)
            Ov002_UpdateDuelStatus(&hud);
        CHECK(hud.timer[local] == 1 && hud.portrait[local] == 1);
        Ov002_UpdateDuelStatus(&hud);
        CHECK(!hud.timer[local] && !hud.portrait[local]);
    }
    CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
    CHECK(!check_texture_queue());
    CHECK(!check_texels());
    CHECK(!check_mesh());
    CHECK(!check_tracks());
    CHECK(!check_draw());
    CHECK(!check_shared_commands());
    CHECK(!check_lights());
    CHECK(!check_screen_scripts());
    CHECK(!check_camera_slots());
    CHECK(!check_camera_draw());
    CHECK(!check_gfd());
    CHECK(!check_frame_vram());
    CHECK(!check_g3());
    CHECK(!check_camera_script());
    CHECK(!check_models());
    CHECK(!check_model_controls());
    CHECK(!check_shape_reset() && !check_card_words());
    CHECK(!check_card_dispatch());
    CHECK(!check_shapes());
    CHECK(!check_card_input());
    CHECK(!check_board_graphics());
    CHECK(!check_field_marks());
    CHECK(!check_field_setup());
    CHECK(!check_field_uploads());
    CHECK(!check_field_map());
    CHECK(!check_field_keys());
    CHECK(!check_result_draw());
    CHECK(!check_menu_input());
    CHECK(!check_arrow());
    CHECK(!check_cursor());
    CHECK(!check_hud_turn());
    CHECK(!check_life_draw());
    /* Restore the duel layout after the standalone dialog test used
     * BG2 at 0xf000, outside the 32 KiB F+G mapping. */
    pc_prepare_focus_layers();
    for (unsigned budget = 0; budget <= 9; budget++)
        CHECK(!check_first_script(budget, 0));
    for (unsigned budget = 0; budget <= 9; budget++)
        CHECK(!check_first_script(budget, 1));
    puts("EUR board: 69 paths, two Script_Open/Start calls, production update, draw and release OK");
    puts("EUR opening: 67+12 script parts, 10 upload budgets and two updates each OK");
    CHECK(!check_bg_pool());
    CHECK(!check_bg_draw());
    CHECK(!check_bg_input());
    CHECK(!check_bg_commands(&model_pools));
    CHECK(!check_sprite_commands_pool());
    CHECK(!check_phase_buttons());
    CHECK(!check_panels());
    CHECK(!check_pool());
    CHECK(!check_commands());
    CHECK(!check_geometry_state());
    CHECK(!check_focus_layers() && !check_text_layers() && !duel_live_bytes(0));
    CHECK(!check_video_entry());
    /* File_OpenForLanguage retries English only on a missing localized name. */
    unsigned saved_language = gSave.language;
    gSave.language = 3;
    void *english = func_02006c0c("/Duel2D/level_up_e.LZ5bg", 4, 0);
    void *french = func_02006c0c("/Duel2D/nextturn_f0.LZ5bg", 4, 0);
    CHECK(english && french && !func_02006c0c("/Duel2D/level_up_f.LZ5bg", 4, 0));
    CHECK(func_02006c0c("/duel2d/level_up_#.LZ5bg", 4, 0) == english);
    CHECK(func_02006c0c("/duel2d/nextturn_#0.LZ5bg", 4, 0) == french);
    card_next_overlay();
    gSave.language = 2;
    CHECK(func_02006c0c("/duel2d/level_up_#.LZ5bg", 4, 0) == english);
    gSave.language = 4;
    void *italian = func_02006c0c("/duel2d/level_up_#.LZ5bg", 4, 0);
    CHECK(italian && italian != english && !func_02006c0c("/missing_#.LZ5bg", 4, 0));
    gSave.language = saved_language;
    puts("EUR language priority, English retry and reloaded cache OK");
    printf("EUR %u thumbnail reads vs ROM, marks, %zu cursor bytes, independent groups, both OBJ "
           "banks, portraits, timers and phases OK\n",
           checked, n);
    return 0;
}
