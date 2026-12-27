/* The EUR C uses a nonliteral sprintf even for a fixed path. Restrict
 * the reference side to the two ROM formats and the 32-byte path field. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static inline int checked_message_path(char *dest, const char *format, ...) {
    int length;
    if (strcmp(format, "/card128/0000.5tx") == 0) {
        length = snprintf(dest, 32, "%s", format);
    } else if (strcmp(format, "/card128/%04d.5tx") == 0) {
        va_list args;
        va_start(args, format);
        int id = va_arg(args, int);
        va_end(args);
        length = snprintf(dest, 32, "/card128/%04d.5tx", id);
    } else {
        abort();
    }
    if ((unsigned)length >= 32) abort();
    return length;
}
#define sprintf checked_message_path
