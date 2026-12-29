#include "game/scene2d.h"
#include "duel_video.h"
#include "geometry_buffer.h"
#include "sound.h"
#include "scanout.h"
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
void pc_finish_vblank_wait(void) {
    int elapsed = gSharedState.vblanks;
    gSharedState.interruptFlags = 0;
    gSharedState.extraFrames = elapsed - 1;
    gSharedState.vblanks = 0;
    gSave.playTime += elapsed;
    ++gSharedState.frame;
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
