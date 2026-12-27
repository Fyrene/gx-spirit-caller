#include "card.h"
#include <stdint.h>
#include <string.h>

/* The eight EUR references point to slots of 24 bytes, not host pointers. */
const char *gOv020_QuizFiles[8];
static char paths[8][24];

int pc_quiz_paths(void) {
    const uint32_t base = 0x021aa4a0;
    uint32_t refs[8];
    if (!card_overlay_data(20, 0x021adfbc - base, refs, sizeof refs)) return 0;
    for (int i = 0; i < 8; ++i) {
        if (refs[i] < base ||
            !card_overlay_data(20, refs[i] - base, paths[i], sizeof paths[i]) ||
            !memchr(paths[i], 0, sizeof paths[i]) || !strchr(paths[i], '#')) return 0;
        gOv020_QuizFiles[i] = paths[i];
    }
    return 1;
}
