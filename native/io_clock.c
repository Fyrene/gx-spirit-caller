// Transfer service for synchronous reads spanning display updates. Units are
// 33.514 MHz ticks, not instruction counts. No CPU or frame data is replayed.
#include <stdint.h>
#include <stdio.h>
enum { LINE=2130, FRAME=263*LINE, MS=0x82ea };
static uint64_t elapsed,remaining;
static unsigned opens,blocks,decoded;
static int active;
#ifdef GX_MAP_QUEUE
#include "card_task.inc"
#else
static void card_progress(void) {}
#endif
void card_begin_batch(void) {
    elapsed=0;
    opens=blocks=decoded=0;
    active=1;
}
void card_submit(void) {
    remaining=elapsed;
    active=0;
    fprintf(stderr,"card files=%u sectors=%u expanded=%u ticks=%llu\n",
            opens,blocks,decoded,(unsigned long long)elapsed);
}
int card_complete(void) {
    remaining=remaining>FRAME?remaining-FRAME:0;
    return !remaining;
}
// Approximate service costs from the small NCER/NANR reads and consecutive
// 512-byte SCR_Text reads on the independent EUR run. The same costs apply
// regardless of file name, scene, language, or the queued operation count.
void card_open_cost(unsigned size) {
    if (active) { opens++; elapsed+=size<=512 ? MS/2 : MS*2; card_progress(); }
}
void card_sector_cost(void) { if (active) { blocks++; elapsed+=MS*90/1000; card_progress(); } }
void card_expand_cost(unsigned bytes) {
    if (active) { decoded+=bytes; elapsed+=8ull*bytes; card_progress(); }
}
static unsigned scanline(void) { return active?(192+elapsed/LINE)%263:0; }
/* Main_Init sets these once, before FS_Init. Suspending a transfer or
 * ending a batch changes accounting only. OS_InitThread stores the word
 * 1 at 021a63cc, which File_Read consumes as an integer predicate. */
static uint32_t thread_ready;
static uint16_t tick_ready, alarm_ready;
void card_init_read_services(void) {
    if (!thread_ready) thread_ready=1;
    if (!tick_ready) tick_ready=1;
    if (!alarm_ready) alarm_ready=1;
}
int OS_IsThreadAvailable(void) { return thread_ready; }
unsigned OS_IsAlarmAvailable(void) { return alarm_ready; }
unsigned Os_IsTickInitialised(void) { return tick_ready; }
#ifdef GX_DIRECT
#include "pc/effect_audio.h"
/* The first word at 021a524c is the capture active flag, not a pointer
 * to the transfer clock. Capture mode zero still owns the channel. */
int Snd_IsCaptureActive(void) { return pc_capture_active(); }
#include "../src/main/Sound_WakeAndCheckLoadOrLowBufferThunk.c"
#else
void *Snd_IsCaptureActive(void) { return &active; }
int Sound_WakeAndCheckLoadOrLowBufferThunk(void *lock) { (void)lock; return 0; }
#endif
void func_02091768(int millis) {
    if (!active) return; /* No batch to charge for this wait. */
    elapsed+=((uint64_t)millis*MS>>6)<<6;
    card_progress();
}
#ifdef GX_DIRECT
#include "pc/sector_read.inc"
#else
#include "build/read_card.inc"
#endif
// A synchronous command already occupies its issuing display interval.
// Suspend the foreground loop only for subsequent crossed VBlanks.
static unsigned stalled;
void card_finish_frame(void) {
    if (!active) return;
    if (opens) fprintf(stderr,"foreground files=%u sectors=%u expanded=%u ticks=%llu\n",
            opens,blocks,decoded,(unsigned long long)elapsed);
    stalled=elapsed/FRAME;
    active=0;
}
int card_frame_stalled(void) {
    if (!stalled) return 0;
    stalled--;
    return 1;
}
