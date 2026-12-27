#include "game/ov006_core.h"
#include <string.h>

/* In the wide digits of Shift-JIS. */
int Ov006_PrintWideNumber(void *unused, u8 *out, int number) {
    (void)unused;
    int digits[16];
    unsigned rest = number >= 0 ? (unsigned)number : 0u - (unsigned)number;
    int count = 0;
    int sign = (number < 0);
    int i;

    do {
        digits[count++] = rest % 10;
        rest /= 10;
    } while (rest > 0 && count < 16);
    if (number < 0) {
        memcpy(out, &gOv006_LetterTables[WIDE_DIGITS][WIDE_MINUS], sizeof(u16));
    }
    i = 0;
    if (count > 0) {
        const u16 *letters = gOv006_LetterTables[WIDE_DIGITS];

        do {
            int digit = digits[count - 1 - i];

            memcpy(out + (i + sign) * 2, &letters[digit], sizeof(u16));
            i++;
        } while (i < count);
    }
    out[(count + sign) * 2] = 0;
    return 1;
}
