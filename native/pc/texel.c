#include "texel.h"

static unsigned coordinate(int x, unsigned size, unsigned repeat, unsigned flip) {
    if (!repeat)
        return x < 0 ? 0 : (unsigned)x >= size ? size - 1 : (unsigned)x;
    unsigned u = (unsigned)x & (size - 1);
    return flip && ((unsigned)x & size) ? size - 1 - u : u;
}

static unsigned word(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }

/* The uncompressed texture decoder expands every RGB5 component as
 * 2*c+1, including zero. Compressed blocks have their own RGB8 path. */
static PcTexel uncompressed(unsigned raw, unsigned alpha) {
    return (PcTexel){raw & 32767, alpha, 7};
}

static int color(PcTextureMemory m, unsigned address, PcTexel *out, unsigned alpha) {
    if (!m.palette || address + 2 > m.palette_bytes)
        return 0;
    *out = uncompressed(word(m.palette + address), alpha);
    return 1;
}

static int block(PcTextureMemory m, unsigned base, unsigned palette, unsigned width, unsigned x,
                 unsigned y, PcTexel *out) {
    unsigned offset = base + (y / 4) * width + (x / 4) * 4;
    if ((offset & 0x20000) || offset >= 0x60000 || offset + 4 > m.bytes)
        return 0;
    unsigned table = 0x20000 + (offset >> 1) - ((offset & 0x40000) >> 2);
    if (table + 2 > m.bytes)
        return 0;
    unsigned info = word(m.image + table);
    unsigned mode = info >> 14;
    unsigned index = (m.image[offset + (y & 3)] >> (2 * (x & 3))) & 3;
    unsigned addr = palette + 4 * (info & 16383);
    if (index == 3 && mode < 2) {
        *out = (PcTexel){0};
        return 1;
    }
    /* The EUR software renderer decodes compressed blocks to RGB8 before
     * interpolation. Preserve the sixth bit used by GX modulation and alpha.
     * Direct indices need just their own entry, including at the palette end. */
    unsigned weight = 8;
    if (index < 2 || !(mode & 1))
        addr += 2 * index;
    else
        weight = mode == 1 ? 4 : index == 2 ? 5 : 3;
    if (!m.palette || addr + (weight == 8 ? 2 : 4) > m.palette_bytes)
        return 0;
    unsigned a = word(m.palette + addr);
    unsigned b = weight == 8 ? a : word(m.palette + addr + 2);
    unsigned rgb = 0, low = 0;
    for (unsigned k = 0; k < 3; ++k) {
        unsigned x5 = (a >> (5 * k)) & 31, y5 = (b >> (5 * k)) & 31;
        unsigned x8 = (x5 << 3) | (x5 >> 2), y8 = (y5 << 3) | (y5 >> 2);
        unsigned value6 = (x8 * weight + y8 * (8 - weight)) >> 5;
        rgb |= (value6 >> 1) << (5 * k);
        /* The weighted 5:3 and 3:5 entries go through RGB555 before
         * expansion to RGB6. The half-sum keeps its interpolated bit. */
        low |= (weight == 5 || weight == 3 ? value6 >> 5 : value6 & 1) << k;
    }
    *out = (PcTexel){rgb, 31, low};
    return 1;
}

int pc_texel(PcTextureMemory m, unsigned tex, unsigned pal, int s, int t, PcTexel *out) {
    unsigned fmt = (tex >> 26) & 7;
    if (!fmt) {
        *out = pc_rgb555(32767, 31);
        return 1;
    }
    if (!m.image)
        return 0;
    unsigned width = 8u << ((tex >> 20) & 7), height = 8u << ((tex >> 23) & 7);
    unsigned x = coordinate(s, width, tex & (1 << 16), tex & (1 << 18));
    unsigned y = coordinate(t, height, tex & (1 << 17), tex & (1 << 19));
    unsigned pixel = y * width + x;
    unsigned base = (tex & 65535) * 8;
    unsigned palette = (pal & 8191) << (fmt == 2 ? 3 : 4);
    if (fmt == 5)
        return block(m, base, palette, width, x, y, out);
    if (fmt == 7) {
        unsigned address = base + pixel * 2;
        if (address + 2 > m.bytes)
            return 0;
        unsigned raw = word(m.image + address);
        *out = uncompressed(raw, raw >> 15 ? 31 : 0);
        return 1;
    }
    unsigned bits = fmt == 2 ? 2 : fmt == 3 ? 4 : 8;
    unsigned address = base + pixel * bits / 8;
    if (address >= m.bytes)
        return 0;
    unsigned value = (m.image[address] >> ((pixel * bits) & 7)) & ((1u << bits) - 1);
    if (fmt == 1) {
        unsigned a = value >> 5;
        return color(m, palette + 2 * (value & 31), out, (a << 2) | (a >> 1));
    }
    if (fmt == 6)
        return color(m, palette + 2 * (value & 7), out, value >> 3);
    return color(m, palette + 2 * value, out, !value && (tex & (1u << 29)) ? 0 : 31);
}
