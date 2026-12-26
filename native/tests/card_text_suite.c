/* Keep the game's full scene header separate from the legacy input
 * and sprite readers that still have their own declarations. */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#define CHECK(test)                                                                                    \
    do {                                                                                               \
        if (!(test)) {                                                                                 \
            fprintf(stderr, "Card text line %d: %s\n", __LINE__, #test);                               \
            abort();                                                                                   \
        }                                                                                              \
    } while (0)
#include "card_text_check.inc"
void check_card_text_suite(void) {
    check_card_text();
    check_card_selection();
}
