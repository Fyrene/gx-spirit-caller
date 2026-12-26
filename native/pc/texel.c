#include "texel.h"

static unsigned coordinate(int x, unsigned size, unsigned repeat, unsigned flip) {
    if (!repeat)
        return x < 0 ? 0 : (unsigned)x >= size ? size - 1 : (unsigned)x;
    unsigned u = (unsigned)x & (size - 1);
    return flip && ((unsigned)x & size) ? size - 1 - u : u;
}

static unsigned word(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }

static int color(PcTextureMemory m, unsigned address, PcTexel *out, unsigned alpha) {
    if (!m.palette || address + 2 > m.palette_bytes)
        return 0;
    *out = (PcTexel){word(m.palette + address) & 32767, alpha};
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
    if (index < 2 || !(mode & 1))
        return color(m, addr + 2 * index, out, 31);
    if (!m.palette || addr + 4 > m.palette_bytes)
        return 0;
    unsigned a = word(m.palette + addr), b = word(m.palette + addr + 2);
    unsigned weight = mode == 1 ? 4 : index == 2 ? 5 : 3;
    unsigned rgb = 0;
    for (unsigned shift = 0; shift < 15; shift += 5) {
        unsigned v = ((a >> shift) & 31) * weight + ((b >> shift) & 31) * (8 - weight);
        rgb |= (v >> 3) << shift;
    }
    *out = (PcTexel){rgb, 31};
    return 1;
}

int pc_texel(PcTextureMemory m, unsigned tex, unsigned pal, int s, int t, PcTexel *out) {
    unsigned fmt = (tex >> 26) & 7;
    if (!fmt) {
        *out = (PcTexel){32767, 31};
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
        *out = (PcTexel){raw & 32767, raw >> 15 ? 31 : 0};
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
