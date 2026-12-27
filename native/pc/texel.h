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
    uint8_t low; /* Retain the sixth R/G/B bits until the final 2D mix. */
} PcTexel;
static inline PcTexel pc_rgb555(unsigned color, unsigned alpha) {
    unsigned low = ((color & 0x001f) != 0) | (((color & 0x03e0) != 0) << 1) |
                   (((color & 0x7c00) != 0) << 2);
    return (PcTexel){color, alpha, low};
}
static inline unsigned pc_channel6(PcTexel pixel, unsigned k) {
    return ((pixel.rgb555 >> (5*k)) & 31) * 2 + ((pixel.low >> k) & 1);
}
/* s,t are integer texel coordinates after the material transform.
 * Returns zero for unavailable storage, including truncated block tables. */
int pc_texel(PcTextureMemory memory, unsigned texture, unsigned palette, int s, int t, PcTexel *out);
