#include "commands/screen.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* 02094688 advances from low to high addresses. Reproduce the observable
 * writes without touching bytes before or after either byte range. */
void func_ov002_0229cd70(void *dst, const void *src, int bytes)
{
    if (bytes < 0)
        abort();
    if (!bytes)
        return;

    uintptr_t gap = (uintptr_t)dst - (uintptr_t)src;
    if (!gap || gap >= (size_t)bytes) {
        memmove(dst, src, (size_t)bytes);
        return;
    }

    unsigned char *out = dst;
    const unsigned char *in = src;
    if (gap == 1) {
        /* An odd destination gets one byte before the halfword loop.
         * The loop then reads the next source byte ahead of each store. */
        if ((uintptr_t)out & 1) {
            *out++ = *in++;
            --bytes;
        }
        memmove(out, in, (size_t)bytes);
    } else {
        /* The gap spans every complete load/store unit. A later load
         * therefore sees bytes written by previous iterations. */
        for (int i = 0; i < bytes; ++i)
            out[i] = in[i];
    }
}
