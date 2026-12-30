#include "texel.h"
static int check_texels(void) {
    static unsigned char image[0x40004];
    unsigned char pal[64] = {31, 0, 0, 124, 0xe0, 3, 0xff, 127, 7};
    PcTextureMemory mem = {image, pal, sizeof image, sizeof pal};
    PcTexel v;
    unsigned fmt = 5u << 26;
    image[0] = image[0x40000] = 0xe4;
    for (unsigned i = 0; i < 4; i++) {
        image[0x20001] = image[0x30001] = i << 6;
        static const unsigned expected[] = {992, 15 + 15 * 1024, 992, 19 + 11 * 1024};
        CHECK(pc_texel(mem, fmt, 0, 2, 0, &v) && v.rgb555 == expected[i] && v.alpha == 31);
        CHECK(pc_texel(mem, fmt | 0x8000, 0, 3, 0, &v) && v.alpha == (i < 2 ? 0 : 31));
        if (i == 3)
            CHECK(v.rgb555 == 11 + 19 * 1024);
    }
    /* A red ramp near white exposes truncation before the weighted mix. */
    unsigned char ramp[] = {31, 68, 30, 16};
    PcTextureMemory block_mem = {image, ramp, sizeof image, sizeof ramp};
    CHECK(pc_texel(block_mem, fmt, 0, 3, 0, &v));
    /* Mode 3 expands the weighted RGB555 result. Red reaches 31,
     * hence 63 in RGB6. The reverse weight gives blue 12 -> 24. */
    CHECK(v.rgb555 == 31 + 9 * 1024);
    CHECK(pc_channel6(v, 0) == 63 && pc_channel6(v, 2) == 18);
    CHECK(pc_texel(block_mem, fmt, 0, 2, 0, &v));
    CHECK(v.rgb555 == 31 + 12 * 1024);
    CHECK(pc_channel6(v, 0) == 63 && pc_channel6(v, 2) == 24);
    image[0x20001] = 1 << 6;
    CHECK(pc_texel(block_mem, fmt, 0, 2, 0, &v));
    CHECK(pc_channel6(v, 0) == 62 && pc_channel6(v, 2) == 21);
    block_mem.palette_bytes = 2;
    CHECK(pc_texel(block_mem, fmt, 0, 0, 0, &v) && pc_channel6(v, 2) == 35);
    CHECK(!pc_texel(block_mem, fmt, 0, 2, 0, &v));
    image[0x20000] = 1;
    CHECK(pc_texel(mem, fmt, 0, 0, 0, &v) && v.rgb555 == 992);
    mem.bytes = 0x20001;
    CHECK(!pc_texel(mem, fmt, 0, 0, 0, &v));
    mem.bytes = sizeof image;
    CHECK(pc_texel(mem, 2u << 26, 1, 0, 0, &v) && v.rgb555 == 7);
    CHECK(pc_texel(mem, (2u << 26) | (1u << 29), 0, 0, 0, &v) && !v.alpha);
    image[0] = 0x21;
    CHECK(pc_texel(mem, 3u << 26, 0, 1, 0, &v) && v.rgb555 == 992);
    CHECK(pc_channel6(v, 0) == 1 && pc_channel6(v, 1) == 63);
    image[0] = 0xa1;
    CHECK(pc_texel(mem, 1u << 26, 0, 0, 0, &v) && v.alpha == 22 && v.rgb555 == 31744);
    CHECK(pc_texel(mem, 6u << 26, 0, 0, 0, &v) && v.alpha == 20 && v.rgb555 == 31744);
    image[0] = 1;
    image[7] = 2;
    CHECK(pc_texel(mem, 4u << 26, 0, -1, -1, &v) && v.rgb555 == 31744);
    CHECK(pc_texel(mem, (4u << 26) | (1 << 16), 0, -1, 0, &v) && v.rgb555 == 992);
    CHECK(pc_texel(mem, (4u << 26) | (5 << 16), 0, -1, 0, &v) && v.rgb555 == 31744);
    image[1] = 128;
    CHECK(pc_texel(mem, 7u << 26, 0, 0, 0, &v) && v.rgb555 == 1 && v.alpha == 31);
    CHECK(pc_channel6(v, 0) == 3 && pc_channel6(v, 2) == 1);
    CHECK(!pc_texel(mem, 4u << 26, 9, 0, 0, &v));
    puts("Texture samples: indexed, alpha, direct, compressed, repeat and flip OK");
    return 0;
}
