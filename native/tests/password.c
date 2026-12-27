#include "game/ov009_core.h"
#include "controls.h"
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "password line %d\n", __LINE__); return 1; } } while (0)

int main(void) {
    static const int code[4][4] = {
        {1,2,3,KEY_CODE_EMPTY}, {4,5,6,KEY_CODE_ERASE_ALL},
        {7,8,9,KEY_CODE_OK}, {0,KEY_CODE_LEFT,KEY_CODE_RIGHT,KEY_CODE_OK}
    };
    Keypad keypad = {0};
    Button area = {33,21,190,136,0,0};
    /* Probe independent taps. A one-pixel continuous sweep is filtered by
     * the original Touch_Update before the keypad sees it. */
    for (int y = 20; y <= 157; ++y) {
        for (int x = 32; x <= 223; ++x) {
            Touch_Init();
            pc_sample_controls(0, 1, x, y);
            Ov009_FindTouchedKey(&keypad);
            int inside = x >= 33 && x <= 222 && y >= 21 && y <= 156;
            CHECK(Ov009_IsButtonTouched(&keypad, &area) == inside);
            int column = x < 78 ? 0 : x < 123 ? 1 : x < 168 ? 2 : 3;
            int expected = inside ? code[(y-21)/34][column] : KEY_CODE_NONE;
            CHECK(Ov009_GetKeyCode(&keypad) == expected);
        }
    }
    /* A held stylus crossing the column boundary, then a release. */
    Touch_Init();
    pc_sample_controls(0, 1, 77, 21);
    pc_sample_controls(0, 1, 78, 21);
    pc_sample_controls(0, 1, 79, 21);
    Ov009_FindTouchedKey(&keypad);
    CHECK(Ov009_GetKeyCode(&keypad) == 2);
    pc_sample_controls(0, 0, 79, 21);
    CHECK(!Ov009_IsButtonTouched(&keypad, &area));
    u16 colours[] = {0,0x1234,0x7fff}, dest[3];
    for (int f = 0; f <= 64; f += 32) {
        gSharedState.frame = f;
        Ov009_PulseColours(&keypad, dest, colours, 3, 0);
        for (int i = 0; i < 3; ++i)
            CHECK(dest[i] == (f == 32 ? 0x7fff : colours[i]));
    }
    puts("password: 26496 touch positions, release and palette pulse");
    return 0;
}
