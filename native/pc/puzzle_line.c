/* The DS string comparison prototype takes unsigned byte strings. Keep
 * that contract local to the complete parser. */
#include <string.h>
static int compare_keyword(const unsigned char *a, const unsigned char *b, size_t length) {
    return strncmp((const char *)a, (const char *)b, length);
}
#define strncmp compare_keyword
#include "../../src/overlay002/Ov002_ParsePuzzleLine.c"
#undef strncmp
