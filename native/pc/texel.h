#pragma once
#include <stddef.h>
#include <stdint.h>
typedef struct {
    const uint8_t *image, *palette;
    size_t bytes, palette_bytes;
} PcTextureMemory;
typedef struct {
    uint16_t rgb555;
    uint8_t alpha;
} PcTexel;
/* s,t are integer texel coordinates after the material transform.
 * Returns zero for unavailable storage, including truncated block tables. */
int pc_texel(PcTextureMemory memory, unsigned texture, unsigned palette, int s, int t, PcTexel *out);
