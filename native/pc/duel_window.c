#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "card.h"
#include "records.h"
#include "script_data.h"
#include "duel_host.h"
#include "game/ov002_duel.h"
#include "story_scene.h"
#include "save/backup.h"
#include <string.h>
#include "effect_audio.h"
#include "effect_output.h"
extern Ov002Duel data_ov002_022cf16c;

static PcScreen sub;
static PcSurface main_screen;
static unsigned image[384][256];
static unsigned keys;
static int touched, tx, ty, quit;
static BITMAPINFO format;

/* With output disabled, report an unavailable
 * voice to the real sound manager instead of claiming playback. */
static PcVoice *no_output(const PcSoundRecord *r, unsigned k, int i, int v, int f) {
    (void)r;
    (void)k;
    (void)i;
    (void)v;
    (void)f;
    return NULL;
}
static PcVoice *no_defer(int i, unsigned k, int v, int f) { return no_output(NULL, k, i, v, f); }
static int no_busy(const PcVoice *v) {
    if (v)
        abort();
    return 0;
}
static void invalid_voice(PcVoice *v, int n) {
    (void)v;
    (void)n;
    abort();
}

static unsigned map_key(WPARAM key) {
    switch (key) {
    case 'Z':
        return 1;
    case 'X':
        return 2;
    case VK_BACK:
        return 4;
    case VK_RETURN:
        return 8;
    case VK_RIGHT:
        return 16;
    case VK_LEFT:
        return 32;
    case VK_UP:
        return 64;
    case VK_DOWN:
        return 128;
    case 'W':
        return 256;
    case 'Q':
        return 512;
    case 'S':
        return 1024;
    case 'A':
        return 2048;
    default:
        return 0;
    }
}

static LRESULT CALLBACK window_proc(HWND win, UINT msg, WPARAM k, LPARAM l) {
    switch (msg) {
    case WM_KEYDOWN:
        if (k == VK_ESCAPE)
            quit = 1;
        keys |= map_key(k);
        return 0;
    case WM_KEYUP:
        keys &= ~map_key(k);
        return 0;
    case WM_KILLFOCUS:
        keys = 0;
        touched = 0;
        return 0;
    case WM_LBUTTONDOWN:
    case WM_MOUSEMOVE:
        if (k & MK_LBUTTON) {
            int x = (short)LOWORD(l), y = (short)HIWORD(l);
            touched = x >= 0 && x < 512 && y >= 384 && y < 768;
            if (touched) {
                tx = x / 2;
                ty = (y - 384) / 2;
                SetCapture(win);
            }
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        touched = 0;
        return 0;
    case WM_CAPTURECHANGED:
        touched = 0;
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(win, &paint);
        SetStretchBltMode(dc, COLORONCOLOR);
        int n =
            StretchDIBits(dc, 0, 0, 512, 768, 0, 0, 256, 384, image, &format, DIB_RGB_COLORS, SRCCOPY);
        EndPaint(win, &paint);
        if (n <= 0) {
            fputs("Windows display transfer failed\n", stderr);
            quit = 2;
        }
        return 0;
    }
    case WM_CLOSE:
        quit = 1;
        return 0;
    default:
        return DefWindowProcA(win, msg, k, l);
    }
}
static unsigned rgb(unsigned v) {
    unsigned r = v & 31, g = (v >> 5) & 31, b = (v >> 10) & 31;
    return (r * 255 / 31 << 16) | (g * 255 / 31 << 8) | (b * 255 / 31);
}
static HWND create_window(void) {
    HINSTANCE instance = GetModuleHandleA(NULL);
    WNDCLASSA wc = {.lpfnWndProc = window_proc,
                    .hInstance = instance,
                    .lpszClassName = "GXNativeDuel",
                    .hCursor = LoadCursorA(NULL, IDC_ARROW)};
    if (!RegisterClassA(&wc))
        return NULL;
    format.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                          .biWidth = 256,
                                          .biHeight = -384,
                                          .biPlanes = 1,
                                          .biBitCount = 32,
                                          .biCompression = BI_RGB};
    RECT rect = {0, 0, 512, 768};
    DWORD style = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    if (!AdjustWindowRect(&rect, style, FALSE))
        return NULL;
    return CreateWindowA(wc.lpszClassName, "GX Spirit Caller | duel EUR",
                         style | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left,
                         rect.bottom - rect.top, NULL, NULL, instance, NULL);
}
static int trace_opening(HANDLE ack, unsigned frame, unsigned keys) {
    printf("opening %u keys %u step %u scene %d\n", frame, keys, pc_duel_stage(), pc_scene_mode());
    fflush(stdout);
    if (!ack || WaitForSingleObject(ack, 10000) == WAIT_OBJECT_0)
        return 1;
    fputs("Opening trace acknowledgement failed\n", stderr);
    return 0;
}
int main(int argc, char **argv) {
    int play = argc > 1 && !strcmp(argv[1], "--play");
    if (argc < (play ? 4 : 5) || argc > 6) {
        fputs("gx-duel.exe --play ROM NEW-SAVE [PREVIOUS-SAVE]\n"
              "gx-duel.exe ROM records scripts (handoff|--boot|--boot-test=FILE|--title|--title-test=FILE|--resume-test=FILE) [frame-limit]\n", stderr);
        return 2;
    }
    const char *rom = play ? argv[2] : argv[1];
    const char *records = play ? "duel-records.bin" : argv[2];
    const char *scripts = play ? "pc-scripts.bin" : argv[3];
    const char *target = play ? argv[3] : getenv("GX_TEST_BACKUP_NEW");
    const char *source = NULL, *resume = NULL;
    int boot = play, title = play;
    if (play) {
        if (argc >= 5 && strcmp(argv[4], "-"))
            source = argv[4];
    } else {
        const char *entry = argv[4];
        if (!strncmp(entry, "--resume-test=", 14))
            resume = entry + 14;
        else if (!strncmp(entry, "--title-test=", 13))
            source = entry + 13;
        else if (!strncmp(entry, "--boot-test=", 12)) {
            source = entry + 12;
            boot = 1;
        } else
            boot = !strcmp(entry, "--boot");
        title = boot || source || !strcmp(entry, "--title");
    }
    unsigned long limit = 0;
    if (argc == 6) {
        char *end;
        limit = strtoul(argv[5], &end, 10);
        if (!limit || *end || limit > 1000000)
            return 2;
    }
    if (!duel_script_data_load(scripts) || !duel_check_input_contracts() ||
        !duel_records_load(records) || !card_open_eur(rom) ||
        !(title ? target != NULL : resume ? pc_continue_test(resume) : pc_read_handoff(argv[4]))) {
        fputs("Check EUR ROM, duel-records.bin, pc-scripts.bin, sfx.bin and input files\n", stderr);
        return 3;
    }
    if (play && (!duel_script_header(PC_CREDIT_PAIRS) || !duel_script_header(PC_CREDIT_ROLL))) {
        fputs("Full GXS6 script pack required. Prepare pc-scripts.bin with --credits.\n", stderr);
        return 3;
    }
    if (target && !(source ? pc_copy_campaign(source, target) : pc_backup_create(target))) {
        fputs("Cannot open campaign. Check input and use an unused output name.\n", stderr);
        return 3;
    }
    if (title && !(boot ? pc_start_boot() : pc_start_title()))
        return 3;
    fprintf(stderr, "Experimental campaign mode %d, backup %s.\n",
            pc_scene_mode(), target ? "enabled" : "off");
    fputs("Z/X, arrows, Enter, Backspace, W/Q, S/A. Esc "
          "exits.\n",
          stderr);
    PcSoundDriver driver = {no_output, invalid_voice, no_defer, no_busy, invalid_voice};
    const char *option = getenv("GX_TEST_SFX");
    int effects = option && !strcmp(option, "1");
    if (effects) {
        void *sdat = func_02006c0c("sound/sound_data.sdat", 4, 0);
        if (!sdat || !pc_effect_attach(sdat, card_length(sdat)) || !pc_output_open()) {
            fputs("Cannot open EUR effect audio\n", stderr);
            return 4;
        }
        if (atexit(pc_output_close)) {
            pc_output_close();
            return 4;
        }
        driver = pc_effect_driver();
    }
    if (title && !effects) {
        void *sdat = func_02006c0c("sound/sound_data.sdat", 4, 0);
        if (!sdat || !pc_effect_attach(sdat, card_length(sdat)) || atexit(pc_effect_detach))
            return 4;
        driver = pc_effect_driver();
    }
    fputs(effects ? "One-shot effects and PCM streams\n" : "Audio disabled\n", stderr);
    if (!pc_begin_duel(driver))
        return 4;
    HWND win = create_window();
    if (!win) {
        fprintf(stderr, "Window creation failed %lu\n", GetLastError());
        return 5;
    }
    LARGE_INTEGER freq, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    double next = (double)now.QuadPart;
    unsigned frame = 0;
    const int trace = limit && getenv("GX_WINDOW_TRACE");
    /* Optional external trace reader. An acknowledgement carries no
     * input data and is never requested during interactive play. */
    const char *event = trace ? getenv("GX_WINDOW_TRACE_ACK") : NULL;
    HANDLE ack = event ? (HANDLE)(UINT_PTR)strtoull(event, NULL, 10) : NULL;
    unsigned board_tick = 0;
    int reported = 0;
    MSG msg;
    while (!quit && (!limit || frame < limit)) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (quit)
            break;
        QueryPerformanceCounter(&now);
        if (now.QuadPart < next) {
            Sleep(1);
            continue;
        }
        double period = freq.QuadPart * (355.0 * 263 * 6 / 33513982.0);
        if (now.QuadPart - next > period)
            next = (double)now.QuadPart;
        next += period;
        ++frame;
        unsigned stage = pc_duel_stage();
        int loading = pc_board_loading_tick();
        int finished = pc_duel_step(keys, touched, tx, ty);
        /* Both overlay initialization calls service their own VBlank. */
        if (loading || (stage < 3 && pc_duel_stage() == 3)) {
            /* The title replay still needs to release this tick's keys.
             * No extra display, update, sound tick or VBlank here. */
            if (title && trace && !trace_opening(ack, frame, keys)) {
                quit = 2;
                break;
            }
            continue;
        }
        if (pc_handoff_due()) {
            if (limit) {
                printf("handoff %u\n", frame);
                fflush(stdout);
            }
            if (!pc_resume_campaign())
                break;
            /* Scan the released display banks before the next VBlank.
             * Otherwise the last duel image survives into the map. */
            reported = 0;
        }
        size_t bad = 0;
        if (!pc_present_duel(&main_screen, &sub, &bad)) {
            fprintf(stderr, "Display unsupported at tick %u, list word %zu\n", frame, bad);
            quit = 2;
            break;
        }
        if (title && !effects)
            pc_audio_silent_tick();
        const PcDisplay *display = pc_visible_display();
        for (int y = 0; y < 192; y++)
            for (int x = 0; x < 256; x++) {
                image[y][x] = rgb(display->upper.pixel[y][x]);
                image[y + 192][x] = rgb(display->lower.pixel[y][x]);
            }
        InvalidateRect(win, NULL, FALSE);
        UpdateWindow(win);
        if (!pc_finish_tick() || (effects && !pc_output_pump())) {
            quit = 2;
            break;
        }
        if (limit && pc_duel_stage() < 3) {
            if (!trace_opening(ack, frame, keys)) {
                quit = 2;
                break;
            }
            continue;
        }
        if (limit && (trace || keys || frame % 100 == 0 || frame == limit)) {
            const Ov002Duel *d = &data_ov002_022cf16c;
            printf("tick %u keys %u turn %u side %d phase %d hand %u field %u/%u battle %u action %d\n",
                   frame, keys, d->turnCount, d->turnPlayer, d->phase, d->players[0].handCount,
                   d->players[0].slots[2].card.id, d->players[1].slots[2].card.id, d->battleStep,
                   d->selectedAction);
            if (trace)
                printf("board %u request %d/%d reply %u LP %d/%d selection %d/%d id %d\n",
                       ++board_tick, d->requestActive, d->requestKind, d->replyValues[0],
                       d->players[0].lifePoints, d->players[1].lifePoints,
                       d->selectionActive, d->selectionKind, d->selectedId);
            fflush(stdout);
            if (ack && WaitForSingleObject(ack, 10000) != WAIT_OBJECT_0) {
                fputs("Board trace acknowledgement failed\n", stderr);
                quit = 2;
                break;
            }
        }
        if (limit && finished && !reported) {
            const Ov002Duel *d = &data_ov002_022cf16c;
            printf("finished %u winner %d result %d/%d LP %d/%d step %d\n", frame, d->winner,
                   d->players[0].result, d->players[1].result, d->players[0].lifePoints,
                   d->players[1].lifePoints, d->duelStep);
            reported = 1;
            fflush(stdout);
        }
    }
    if (ack) CloseHandle(ack);
    DestroyWindow(win);
    fprintf(stderr, "Closed after %u frames\n", frame);
    int done = pc_end_duel();
    if (target && !pc_backup_close())
        return 1;
    return !done || quit == 2;
}
