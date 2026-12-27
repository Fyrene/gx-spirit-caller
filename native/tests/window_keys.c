/* External Win32 integration test. Only address the child created here.
 * The game receives ordinary window messages, with no direct state access. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct {
    DWORD pid;
    HWND handle;
} Target;
static BOOL CALLBACK find_child(HWND h, LPARAM arg) {
    Target *t = (Target *)arg;
    DWORD pid;
    char name[64];
    GetWindowThreadProcessId(h, &pid);
    if (pid == t->pid && GetClassNameA(h, name, sizeof name) && !strcmp(name, "GXNativeDuel")) {
        t->handle = h;
        return FALSE;
    }
    return TRUE;
}
static int post(Target *t, unsigned message, unsigned key) {
    DWORD pid = 0;
    if (!t->handle)
        EnumWindows(find_child, (LPARAM)t);
    if (!t->handle)
        return 0;
    GetWindowThreadProcessId(t->handle, &pid);
    return t->pid == pid && PostMessageA(t->handle, message, key, 0);
}

/* Match the board test's first 15 presses, then read the existing
 * second attack recording. No injection of board state or RNG. */
typedef struct { unsigned tick, key; } RecordedKey;
static int read_board(RecordedKey *keys, size_t capacity, size_t *length, unsigned *end) {
    FILE *stream = fopen(getenv("GX_CONTINUE_KEYS"), "r");
    if (!stream) return 0;
    unsigned tick, mask, last = 3200;
    while (fscanf(stream, "%u %u", &tick, &mask) == 2) {
        if (*end || tick <= last + 1 || tick > 40000 || *length == capacity) break;
        last = tick;
        if (!mask) {
            *end = tick;
            continue;
        }
        unsigned key = mask == 1 ? 'Z' : mask == 2 ? 'X' : mask == 16 ? VK_RIGHT : 0;
        if (!key) break;
        keys[(*length)++] = (RecordedKey){tick, key};
    }
    int valid = feof(stream) && *end == 9600 && *length == 42;
    return !fclose(stream) && valid;
}

int main(int argc, char **argv) {
    if (argc != 6)
        return 2;
    int extended = getenv("GX_TEST_RECRUIT") != NULL;
    int defeat = getenv("GX_TEST_DEFEAT") != NULL;
    int clear = getenv("GX_TEST_CLEAR_CONTINUE") != NULL;
    if (clear && getenv("GX_TEST_CONTINUE"))
        return 2;
    int play = clear && !strcmp(argv[5], "--play");
    int resume_game = clear || getenv("GX_TEST_CONTINUE") != NULL;
    int request = resume_game || getenv("GX_TEST_JANKEN") != NULL;
    if (resume_game && (!getenv("GX_WINDOW_TRACE") || !getenv("GX_MAP_KEYS") ||
                        getenv("GX_CONTINUE_KEYS") ||
                        (clear ? !play && strncmp(argv[5], "--boot-test=", 12)
                               : strncmp(argv[5], "--title-test=", 13))))
        return 2;
    if (defeat + extended + request > 1)
        return 2;
    /* The map input comes from the private test recording. The child
     * still receives only window messages, including held directions. */
    unsigned map[8192], frames = 0;
    if (getenv("GX_MAP_KEYS")) {
        FILE *stream = fopen(getenv("GX_MAP_KEYS"), "r");
        if (!stream || !request)
            return 2;
        unsigned button;
        while (fscanf(stream, "%u", &button) == 1) {
            if (frames == sizeof map / sizeof *map)
                return 2;
            switch (button) {
            case 0: map[frames++] = 0; break;
            case 1: map[frames++] = 'Z'; break;
            case 2: map[frames++] = 'X'; break;
            case 16: map[frames++] = VK_RIGHT; break;
            case 32: map[frames++] = VK_LEFT; break;
            case 64: map[frames++] = VK_UP; break;
            case 128: map[frames++] = VK_DOWN; break;
            default: return 2;
            }
        }
        if (!feof(stream) || fclose(stream) || !frames || map[0] || map[frames - 1])
            return 2;
    }
    unsigned board_offset = 100 * ((frames + 99) / 100);
    RecordedKey recorded[96] = {
        {350,'Z'}, {480,VK_LEFT}, {500,VK_LEFT}, {520,'Z'}, {570,'Z'},
        {820,'X'}, {865,VK_RIGHT}, {900,'Z'}, {2000,'Z'}, {2140,'X'},
        {2190,VK_RIGHT}, {2240,'Z'}, {2440,'Z'}, {2490,'Z'}, {2600,'Z'}
    };
    size_t recorded_count = 15;
    unsigned stop = 0, board = 0;
    int roll = 0, requested = 0, damaged = 0, resumed = 0;
    if (getenv("GX_CONTINUE_KEYS") &&
        (!frames || !getenv("GX_WINDOW_TRACE") ||
         !read_board(recorded, sizeof recorded / sizeof *recorded, &recorded_count, &stop)))
        return 2;
    char cmd[4096];
    int n;
    if (play)
        n = snprintf(cmd, sizeof cmd, "\"%s\" --play \"%s\" \"%s\" \"%s\" %u",
                     argv[1], argv[2], argv[3], argv[4], frames);
    else
        n = snprintf(cmd, sizeof cmd, "\"%s\" \"%s\" \"%s\" \"%s\" \"%s\" %u", argv[1], argv[2],
                     argv[3], argv[4], argv[5],
                     resume_game ? frames
                     : stop     ? stop + 600 + board_offset
                     : request  ? 4300u + board_offset
                     : defeat   ? 16500u
                     : extended ? 8600u
                                : 3500u);
    if (n < 0 || (size_t)n >= sizeof cmd)
        return 2;
    SECURITY_ATTRIBUTES security = {sizeof security, NULL, TRUE};
    /* The trace child waits only for completion of this frame's posts.
     * Its keyboard state still comes exclusively from window messages. */
    HANDLE ack = NULL;
    if (stop || resume_game) {
        ack = CreateEventA(&security, FALSE, FALSE, NULL);
        char value[32];
        if (!ack || snprintf(value, sizeof value, "%llu", (unsigned long long)(UINT_PTR)ack) < 1 ||
            !SetEnvironmentVariableA("GX_WINDOW_TRACE_ACK", value))
            return 3;
    }
    HANDLE reader, writer;
    if (!CreatePipe(&reader, &writer, &security, 0) ||
        !SetHandleInformation(reader, HANDLE_FLAG_INHERIT, 0))
        return 3;
    STARTUPINFOA si = {.cb = sizeof si,
                       .dwFlags = STARTF_USESTDHANDLES,
                       .hStdInput = GetStdHandle(STD_INPUT_HANDLE),
                       .hStdOutput = writer,
                       .hStdError = GetStdHandle(STD_ERROR_HANDLE)};
    PROCESS_INFORMATION child;
    if (!CreateProcessA(argv[1], cmd, NULL, NULL, TRUE, 0, NULL, NULL, &si, &child))
        return 4;
    CloseHandle(writer);
    if (ack) SetEnvironmentVariableA("GX_WINDOW_TRACE_ACK", NULL);
    CloseHandle(child.hThread);
    Target t = {child.dwProcessId, NULL};
    static const struct Pulse {
        unsigned tick, key;
    } input[] = {{300, 'Z'},       {500, VK_LEFT},   {600, VK_LEFT}, {700, 'Z'},       {800, 'Z'},
                 {1000, 'X'},      {1100, VK_RIGHT}, {1200, 'Z'},    {2200, 'Z'},      {2400, 'X'},
                 {2500, VK_RIGHT}, {2600, 'Z'},      {2800, 'Z'},    {2900, 'Z'},      {3000, 'Z'},
                 {3600, 'X'},      {3700, VK_RIGHT}, {3800, 'Z'},    {4000, 'X'},      {4100, VK_RIGHT},
                 {4200, 'Z'},      {4900, 'Z'},      {5100, 'X'},    {5200, VK_RIGHT}, {5300, 'Z'},
                 {5500, 'X'},      {5600, VK_RIGHT}, {5700, 'Z'},    {5900, 'X'},      {6000, VK_RIGHT},
                 {6100, 'Z'},      {6300, 'Z'},      {7500, 'Z'},    {7800, 'Z'},      {8100, 'Z'}};
    static const struct Pulse decline[] = {
        {7500, 'X'},       {8100, 'Z'},       {8300, 'X'},  {8400, VK_RIGHT}, {8500, VK_RIGHT},
        {8600, 'Z'},       {8800, 'Z'},       {10400, 'Z'}, {10600, 'X'},     {10700, VK_RIGHT},
        {10800, VK_RIGHT}, {10900, 'Z'},      {11100, 'Z'}, {12700, 'Z'},     {12900, 'X'},
        {13000, VK_RIGHT}, {13100, VK_RIGHT}, {13200, 'Z'}, {13400, 'Z'},     {15100, 'Z'}};
    size_t common = sizeof input / sizeof input[0] - 3;
    size_t limit = defeat     ? common + sizeof decline / sizeof decline[0]
                   : extended ? sizeof input / sizeof input[0]
                              : 15;
    if (stop) limit = recorded_count;
    unsigned finished = 0, handoff = 0;
    unsigned opening = 0;
    /* The clear-save check stops on the island, before any duel. */
    static const unsigned expected_scenes[] = {1, 2, 6, 4};
    unsigned scenes = 0, previous = 0;
    unsigned last = 0, player_turn = 0, mismatches = 0;
    int outcome = 0;

    int lost = 0, recruited = 0, returned = 0;

    size_t at = 0, length = 0;
    unsigned down = 0;
    int summon = 0, ai = 0, back = 0, hit = 0, resume = 0;
    char line[512], c;
    DWORD bytes = 0;
    while (ReadFile(reader, &c, 1, &bytes, NULL) && bytes) {
        if (c == '\r')
            continue;
        if (c != '\n') {
            if (length + 1 >= sizeof line)
                return 5;
            line[length++] = c;
            continue;
        }
        line[length] = 0;
        length = 0;
        puts(line);
        fflush(stdout);
        int winner, r0, r1, life, foe, step;
        if (sscanf(line, "finished %u winner %d result %d/%d LP %d/%d step %d", &finished, &winner, &r0,
                   &r1, &life, &foe, &step) == 7) {
            outcome = winner == 2 && !r0 && r1 == 1 && !life && foe == 8000 && step == 3;
            continue;
        }
        if (sscanf(line, "handoff %u", &handoff) == 1)
            continue;
        unsigned tick, keys, turn, side, phase, hand, a, b, battle, action;
        if (resume_game) {
            /* Include the initialization tick even without a new display. */
            if (sscanf(line, "opening %u keys %u", &tick, &keys) != 2 &&
                sscanf(line, "tick %u keys %u turn %u side %u", &tick, &keys, &turn, &side) != 4)
                continue;
            if (tick != last + 1 || tick > frames) return 9;
            if (clear) {
                unsigned scene;
                if (sscanf(line, "opening %*u keys %*u step %*u scene %u", &scene) != 1)
                    return 9;
                if (scene != previous) {
                    if (scenes >= sizeof expected_scenes / sizeof *expected_scenes ||
                        expected_scenes[scenes] != scene)
                        ++mismatches;
                    ++scenes;
                    previous = scene;
                }
            }
            unsigned observed = keys == 1 ? 'Z' : keys == 2 ? 'X' : keys == 16 ? VK_RIGHT :
                                keys == 32 ? VK_LEFT : keys == 64 ? VK_UP :
                                keys == 128 ? VK_DOWN : keys ? 0xffff : 0;
            if (map[tick - 1] != observed) ++mismatches;
            last = tick;
            if (!strncmp(line, "tick ", 5) && turn == 1 && side == 0 && !player_turn)
                player_turn = tick;
            unsigned next = tick < frames ? map[tick] : 0;
            if (down != next) {
                if (down && !post(&t, WM_KEYUP, down)) return 6;
                if (next && !post(&t, WM_KEYDOWN, next)) return 7;
                down = next;
            }
            if (!SetEvent(ack)) return 9;
            continue;
        }
        if (request && sscanf(line, "opening %u keys %u", &tick, &keys) == 2) {
            if (tick < frames) {
                unsigned next = map[tick];
                if (down != next) {
                    if (down && !post(&t, WM_KEYUP, down))
                        return 6;
                    if (next && !post(&t, WM_KEYDOWN, next))
                        return 7;
                    down = next;
                }
                if (ack && !SetEvent(ack)) return 9;
                continue;
            }
            if (down && keys) {
                if (!post(&t, WM_KEYUP, down))
                    return 6;
                down = 0;
            }
            if (tick == frames + 111 + 90 * opening) {
                if (!post(&t, WM_KEYDOWN, 'Z'))
                    return 7;
                down = 'Z';
                ++opening;
            }
            if (ack && !SetEvent(ack)) return 9;
            continue;
        }
        if (stop) {
            int active, kind, selected, menu, id;
            unsigned value;
            if (sscanf(line, "board %u request %d/%d reply %u LP %d/%d selection %d/%d id %d",
                       &board, &active, &kind, &value, &life, &foe, &selected, &menu, &id) == 9) {
                if (active && kind == 22 && !requested) requested = board;
                if (requested && !active && value == 5 && !roll) roll = board;
                if (roll && life == 8000 && foe == 7200 && !damaged) damaged = board;
                if (damaged && selected && menu == 3 && id == 4815 && !resumed) resumed = board;
                if (!SetEvent(ack)) return 9;
                continue;
            }
        }
        if (sscanf(line,
                   "tick %u keys %u turn %u side %u phase %u hand %u field %u/%u battle %u action %u",
                   &tick, &keys, &turn, &side, &phase, &hand, &a, &b, &battle, &action) != 10)
            continue;
        if (a == (request ? 5019u : 4915u) && !turn)
            summon = 1;
        if (summon && turn == 1 && side == 1)
            ai = 1;
        if (ai && turn == 2 && !side && b == (request ? 4568u : 4060u))
            back = 1;
        if (back && phase == 3 && battle >= 6 && action == 11)
            hit = 1;
        if (hit && battle == 1 && phase == 3 && (!request || (a == 5019 && !b)))
            resume = 1;
        if (resume && turn == 5 && side && !a)
            lost = 1;
        if (lost && turn == 5 && a == 4358)
            recruited = 1;
        if (recruited && turn == 6 && !side && !phase && a == 4358)
            returned = 1;
        if (down && keys) {
            if (!post(&t, WM_KEYUP, down))
                return 6;
            down = 0;
        }
        if (at < limit) {
            struct Pulse pulse;
            if (stop) {
                /* The tick line precedes its board line. Post a key for
                 * the following update, one after the current update. */
                if (recorded[at].tick != board + 2) continue;
                pulse = (struct Pulse){tick, recorded[at].key};
            } else
                pulse = defeat && at >= common ? decline[at - common] : input[at];
            if (request && !stop)
                pulse.tick += 600 + board_offset;
            if (tick != pulse.tick)
                continue;
            ++at;
            down = pulse.key;
            if (!post(&t, WM_KEYDOWN, down))
                return 7;
        }
    }
    CloseHandle(reader);
    if (ack) CloseHandle(ack);
    DWORD code = 1;
    if (WaitForSingleObject(child.hProcess, 10000) == WAIT_OBJECT_0)
        GetExitCodeProcess(child.hProcess, &code);
    CloseHandle(child.hProcess);
    if (resume_game) {
        if (clear) {
            printf("Clear exit %lu frames %u mismatches %u scenes %u\n", code, last, mismatches, scenes);
            return code || last != frames || mismatches || down ||
                   scenes != sizeof expected_scenes / sizeof *expected_scenes;
        }
        printf("Continue exit %lu frames %u mismatches %u player turn %u\n",
               code, last, mismatches, player_turn);
        return code || last != frames || mismatches || !player_turn || down;
    }
    printf("window exit %lu pulses %zu summon %d AI %d return %d combat %d resume %d\n", code, at,
           summon, ai, back, hit, resume);
    if (request && opening != 5)
        return 8;
    if (stop) {
        printf("board %u dice %d roll-five %d damage %d resumed %d\n",
               board, requested, roll, damaged, resumed);
        if (board < stop || !requested || roll <= requested || damaged <= roll ||
            resumed <= damaged || resumed > (int)stop) return 9;
    }
    if (extended)
        printf("lost %d recruited %d returned %d\n", lost, recruited, returned);
    if (defeat)
        return code || !resume || !lost || recruited || !outcome || !finished || finished >= 16500 ||
               down || at < limit - 1 || handoff != finished + 16;
    return code || !resume || at != limit || down || (extended && !returned);
}
