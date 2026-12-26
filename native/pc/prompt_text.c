#include "prompt_text.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Ov002_FormatText and 0229cf10 each expand only the first matching
 * token. A card name is data, never a printf format. */
void pc_expand_text(char out[256], const char *format, const char *token, const char *value)
{
    if (!format) { out[0]=0; return; }
    const char *pos = strstr(format, token);
    size_t prefix = pos ? (size_t)(pos - format) : strlen(format);
    size_t insert = pos ? strlen(value) : 0;
    size_t suffix = pos ? strlen(pos + 2) : 0;
    if (prefix + insert + suffix >= 256) {
        fputs("Duel message exceeds 255 bytes\n", stderr);
        abort();
    }
    memcpy(out, format, prefix);
    memcpy(out + prefix, value, insert);
    if (pos) memcpy(out + prefix + insert, pos + 2, suffix);
    out[prefix + insert + suffix] = 0;
}
