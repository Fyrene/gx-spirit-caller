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

int main(int argc, char **argv) {
    if (argc != 6)
        return 2;
    int extended = getenv("GX_TEST_RECRUIT") != NULL;
    char cmd[4096];
    int n = snprintf(cmd, sizeof cmd, "\"%s\" \"%s\" \"%s\" \"%s\" \"%s\" %u", argv[1], argv[2],
                     argv[3], argv[4], argv[5], extended ? 8600u : 3500u);
    if (n < 0 || (size_t)n >= sizeof cmd)
        return 2;
    SECURITY_ATTRIBUTES security = {sizeof security, NULL, TRUE};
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
    CloseHandle(child.hThread);
    Target t = {child.dwProcessId, NULL};
    static const struct {
        unsigned tick, key;
    } input[] = {{300, 'Z'},       {500, VK_LEFT},   {600, VK_LEFT}, {700, 'Z'},  {800, 'Z'},
                 {1000, 'X'},      {1100, VK_RIGHT}, {1200, 'Z'},    {2200, 'Z'}, {2400, 'X'},
                 {2500, VK_RIGHT}, {2600, 'Z'},      {2800, 'Z'},    {2900, 'Z'}, {3000, 'Z'},
                 {3600, 'X'}, {3700, VK_RIGHT}, {3800, 'Z'}, {4000, 'X'}, {4100, VK_RIGHT}, {4200, 'Z'},
                 {4900, 'Z'}, {5100, 'X'}, {5200, VK_RIGHT}, {5300, 'Z'}, {5500, 'X'},
                 {5600, VK_RIGHT}, {5700, 'Z'}, {5900, 'X'}, {6000, VK_RIGHT}, {6100, 'Z'},
                 {6300, 'Z'}, {7500, 'Z'}, {7800, 'Z'}, {8100, 'Z'}};
    size_t limit = extended ? sizeof input / sizeof input[0] : 15;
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
        unsigned tick, keys, turn, side, phase, hand, a, b, battle, action;
        if (sscanf(line,
                   "tick %u keys %u turn %u side %u phase %u hand %u field %u/%u battle %u action %u",
                   &tick, &keys, &turn, &side, &phase, &hand, &a, &b, &battle, &action) != 10)
            continue;
        if (a == 4915 && !turn)
            summon = 1;
        if (summon && turn == 1 && side == 1)
            ai = 1;
        if (ai && turn == 2 && !side && b == 4060)
            back = 1;
        if (back && phase == 3 && battle >= 6 && action == 11)
            hit = 1;
        if (hit && battle == 1 && phase == 3)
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
        if (at < limit && tick == input[at].tick) {
            down = input[at++].key;
            if (!post(&t, WM_KEYDOWN, down))
                return 7;
        }
    }
    CloseHandle(reader);
    DWORD code = 1;
    if (WaitForSingleObject(child.hProcess, 10000) == WAIT_OBJECT_0)
        GetExitCodeProcess(child.hProcess, &code);
    CloseHandle(child.hProcess);
    printf("window exit %lu pulses %zu summon %d AI %d return %d combat %d resume %d\n", code, at,
           summon, ai, back, hit, resume);
    if (extended)
        printf("lost %d recruited %d returned %d\n", lost, recruited, returned);
    return code || !resume || at != limit || down || (extended && !returned);
}
