#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "effect_audio.h"
#include "effect_output.h"

/* Only the window thread touches the game sound manager. WinMM owns
 * submitted samples until it returns each buffer in queue order. */
enum { BLOCKS = 4, SAMPLES = 256 };
static HWAVEOUT device;
static WAVEHDR buffers[BLOCKS];
static int16_t pcm[BLOCKS][SAMPLES * 2];
static unsigned next, prepared;

static int check(MMRESULT status, const char *operation) {
    if (status == MMSYSERR_NOERROR)
        return 1;
    fprintf(stderr, "waveOut%s failed (%u)\n", operation, (unsigned)status);
    return 0;
}

void pc_output_close(void) {
    if (!device)
        return;
    check(waveOutReset(device), "Reset");
    while (prepared)
        check(waveOutUnprepareHeader(device, &buffers[--prepared], sizeof(WAVEHDR)), "UnprepareHeader");
    check(waveOutClose(device), "Close");
    device = NULL;
    pc_effect_detach();
}

int pc_output_pump(void) {
    for (unsigned i = 0; i < BLOCKS; ++i) {
        WAVEHDR *b = &buffers[next];
        if (b->dwFlags & WHDR_INQUEUE)
            break;
        pc_audio_stereo(pcm[next], SAMPLES);
        if (!check(waveOutWrite(device, b, sizeof *b), "Write"))
            return 0;
        next = (next + 1) % BLOCKS;
    }
    return 1;
}

int pc_output_open(void) {
    WAVEFORMATEX fmt = {WAVE_FORMAT_PCM, 2, PC_EFFECT_HZ, PC_EFFECT_HZ * 4, 4, 16, 0};
    if (!check(waveOutOpen(&device, WAVE_MAPPER, &fmt, 0, 0, CALLBACK_NULL), "Open"))
        return 0;
    next = 0;
    if (!check(waveOutPause(device), "Pause"))
        goto fail;
    for (; prepared < BLOCKS; ++prepared) {
        WAVEHDR *b = &buffers[prepared];
        *b = (WAVEHDR){0};
        b->lpData = (LPSTR)pcm[prepared];
        b->dwBufferLength = sizeof pcm[prepared];
        if (!check(waveOutPrepareHeader(device, b, sizeof *b), "PrepareHeader"))
            goto fail;
    }
    /* Prime the queue before any game events have been issued. */
    if (pc_output_pump() && check(waveOutRestart(device), "Restart"))
        return 1;
fail:
    pc_output_close();
    return 0;
}
