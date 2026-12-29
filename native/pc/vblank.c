#include "game/scene2d.h"
#include "duel_video.h"
#include "geometry_buffer.h"
#include "sound.h"
#include "video_clock.h"
#include "duel_host.h"
#include "texture_queue.h"
#include "script_request.h"
#include <string.h>
extern unsigned char host_io[8192];
extern unsigned char gOv002_DuelScene[];

/* A queued draw cannot change pixels already being scanned. Publish both
 * engines and their routing together at the next vertical blank. */
static PcDisplay displays[2];
static unsigned visible, pending;
void pc_reset_display(void) {
    visible = pending = 0;
    memset(displays, 0, sizeof displays);
}
void pc_queue_display(const PcSurface *main_screen, const PcScreen *sub_screen, int main_on_top) {
    PcDisplay *back = &displays[visible ^ 1];
    PcScreen *main = main_on_top ? &back->upper : &back->lower;
    PcScreen *sub = main_on_top ? &back->lower : &back->upper;
    *sub = *sub_screen;
    for (unsigned y = 0; y < 192; ++y)
        for (unsigned x = 0; x < 256; ++x)
            main->pixel[y][x] = main_screen->pixel[y][x].rgb555;
    pending = 1;
}
const PcDisplay *pc_visible_display(void) {
    return &displays[visible];
}

/* Single-threaded video loop. A callback replacement during dispatch
 * takes effect on the next blank. No pointer is stored at SharedState+4. */
static void (*handler)(void);
/* VBlank_HandleInterrupt counts every display interval, including those
 * elapsed while the game was still updating. Main_RunLoop consumes that
 * count once after the wait. The overlay caps catch-up independently. */
void pc_reset_vblank_clock(void) {
    gSharedState.interruptFlags = 0;
    gSharedState.vblanks = 0;
}
/* Catch-up updates advance the logical counter without manufacturing
 * another IRQ, LCD swap, audio callback or transfer window. */
void pc_advance_logical_frame(void) { ++gSharedState.frame; }

void pc_finish_vblank_wait(void) {
    int elapsed = gSharedState.vblanks;
    gSharedState.interruptFlags = 0;
    gSharedState.extraFrames = elapsed - 1;
    gSharedState.vblanks = 0;
    gSave.playTime += elapsed;
    pc_advance_logical_frame();
}
void VBlank_SetCallback(void (*callback)(void)) { handler = callback; }

/* The SDK's short spin ends in OS_WaitIrq(1, 1). Dispatch the next
 * VBlank without advancing the foreground update or polling keys. */
void Os_WaitForVBlank(void) { pc_vblank(); }

void VBlank_ClearCallback(void) { handler = NULL; }
static void pc_tick_display_clock(void);
void pc_vblank(void) {
    /* The scene can reset the count while loading. Callbacks see the IRQ
     * and the updated count before Main_RunLoop consumes either field. */
    gSharedState.interruptFlags |= 1u;
    ++gSharedState.vblanks;
    pc_tick_display_clock();
    pc_geometry_vblank();
    if (pending) {
        visible ^= 1;
        pending = 0;
    }
    /* EUR callback314 (sound) precedes callback30c (display). */
    pc_sound_vblank();
    if (handler)
        handler();
}

void Ov002_ApplyDuelTransformsOnVBlank(void) {
    /* BG2/BG3 affine transforms for both screens. The first word doubles
     * as the publication flag. The remaining words survive consumption. */
    for (int i = 0; i < 4; i++) {
        unsigned char *command = gOv002_DuelScene + 0x88 + 16 * i;
        unsigned first;
        memcpy(&first, command, 4);
        if (first) {
            memcpy(host_io + (i / 2) * 0x1000 + 0x20 + 16 * (i % 2), command, 16);
            memset(command, 0, 4);
        }
    }
}

/* The SDK tick counter divides the bus clock by 64. Derive ticks from
 * the same display clock as the rest of the local engine. */
static unsigned long long cycles;
static int ticking;
void OS_InitTick(void) {
    if (!ticking) {
        cycles = 0;
        ticking = 1;
    }
}
unsigned long long OS_GetTick(void) { return cycles / 64; }
static void pc_tick_display_clock(void) {
    if (ticking)
        cycles += 263u * 2130u;
}

/* Capture a complete pair before the wait. Only pc_vblank may publish it.
 * A retired list can be absent while the 2D engines are still active. */
int pc_video_present(PcSurface *main_screen, PcScreen *sub_screen, size_t *bad_word,
                     int draw_geometry) {
    extern unsigned char host_vram[], host_tex_palette[];
    const uint8_t *oam;
    const PcGeometryFrame *frame = pc_geometry_for_scan(&oam);
    PcTextureMemory memory = {host_vram, host_tex_palette, 0x40000, 65536};
    int released = pc_result_ready() && !frame && !(host_io[1] & 1);
    if (released || (!draw_geometry && !(frame && (host_io[0] & 8))))
        memset(main_screen, 0, sizeof *main_screen);
    else if (!frame || !pc_render_geometry(main_screen, frame, memory, bad_word))
        return 0;
    if (!pc_scan_main_oam(main_screen, oam) || !pc_scan_sub(sub_screen))
        return 0;
    pc_queue_display(main_screen, sub_screen, host_io[0x305] & 128);
    return 1;
}

/* Main_RunLoop consumes all elapsed interrupts once, then opens one
 * transfer window. DMA completion never advances the logical clock. */
int pc_finish_tick(void) {
    pc_sound_update();
    LoadQueue_Run(1);
    pc_vblank();
    pc_finish_vblank_wait();
    pc_move_resident_textures();
    return pc_finish_transfers();
}

/* Main_RunLoop checks the scanline before starting each transfer. There
 * is no ARM scanline clock on PC. Stop admitting work at the observed
 * saturation point of a bulk upload window (two full 0x4000 chunks).
 * Smaller entries share that window. Never split a GX transfer here.
 * This models saturation only, not CPU stalls or missed display periods. */
int pc_finish_transfers(void) {
    enum { BulkWindowBytes = 2 * 0x4000 };
    unsigned bytes = 0;
    int n = 0;
    int finish = gSharedState.finishLoads;
    while ((finish || bytes < BulkWindowBytes) &&
           (pc_process_upload(&bytes) || Object3d_UploadAdjustedPalette() ||
            LoadQueue_Run(2) || (finish && LoadQueue_Run(1)))) {
        if (++n >= 512)
            return 0;
    }
    gSharedState.finishLoads = 0;
    return 1;
}
