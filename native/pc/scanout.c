#include "video_clock.h"
#include "bg_banks.h"
#include "graphics.h"
#include <string.h>
#include <stdlib.h>

typedef uint8_t Byte;
extern Byte host_io[8192], host_palette[2048], host_vram[0xa4000], host_oam[2048];
extern Byte host_obj_tiles[2][0x40000], extended_obj[2][8192], host_sub_bg_ext[0x8000];
static unsigned half(const Byte *p) { return p[0] | ((unsigned)p[1] << 8); }
static unsigned word(const Byte *p) { return half(p) | (half(p + 2) << 16); }
static unsigned ink(const Byte *p, int x, int y, int wide) {
    unsigned at = (y & 7) * 8 + (x & 7);
    return wide ? p[at] : (p[at >> 1] >> ((at & 1) * 4)) & 15;
}
typedef struct {
    uint16_t top, below;
    uint8_t rank, layer, second, semi, behind, mask;
} Pixel;
static void put(Pixel *p, unsigned color, int layer, int priority, int semi) {
    if (!(p->mask & (1u << layer)))
        return;
    int rank = priority * 5 + (layer == 4 ? 0 : layer + 1);
    if (rank >= p->rank) {
        if (rank < p->behind) {
            p->behind = rank;
            p->below = color & 32767;
            p->second = layer;
        }
        return;
    }
    p->behind = p->rank;
    p->below = p->top;
    p->second = p->layer;
    p->top = color & 32767;
    p->layer = layer;
    p->rank = rank;
    p->semi = semi;
}
static unsigned blend(const Pixel *p, const Byte *io, unsigned low) {
    if (!(p->mask & 32))
        return p->top;
    unsigned control = half(io + 0x50);
    unsigned effect = (control >> 6) & 3;
    if (p->semi && (control & (256u << p->second)))
        effect = 1;
    else if (!(control & (1u << p->layer)))
        return p->top;
    if (!effect || (effect == 1 && !(control & (256u << p->second))))
        return p->top;
    int a = io[0x52] & 31, b = io[0x53] & 31, c = io[0x54] & 31;
    /* A 3D BG0 sample carries a five-bit alpha. Keep its full precision
     * through composition with the second target (even for odd weights). */
    int geometry = p->layer == 0 && p->semi;
    /* Semi-transparent tiled OBJ use BLDALPHA. Bitmap OBJ instead
     * carry their own coefficient (1..15 maps to 2..16). */
    if (!geometry && p->semi > 1) {
        a = p->semi;
        b = 16 - a;
    }
    if (a > 16)
        a = 16;
    if (b > 16)
        b = 16;
    if (c > 16)
        c = 16;
    unsigned out = 0;
    for (int shift = 0; shift <= 10; shift += 5) {
        int v = (p->top >> shift) & 31, w = (p->below >> shift) & 31;
        if (effect == 1 && geometry) {
            unsigned channel = 2 * v + ((low >> (shift/5)) & 1);
            v = ((p->semi + 1) * channel + (31 - p->semi) * 2 * w) >> 6;
        } else if (effect == 1)
            v = (a * v + b * w) >> 4;
        if (effect == 2)
            v += ((31 - v) * c) >> 4;
        if (effect == 3)
            v -= (v * c) >> 4;
        out |= (v > 31 ? 31 : v) << shift;
    }
    return out;
}
static int origin(const Byte *p) { return (int)((word(p) & 0xfffffff) ^ 0x8000000) - 0x8000000; }
static int bg(Pixel *line, const Byte *io, unsigned display, int layer, int y) {
    int engine = io != host_io;
    const Byte *vram = pc_bg_base(engine);
    size_t mask = pc_bg_length(engine) - 1;
    unsigned control = half(io + 8 + layer * 2);
    unsigned map = ((control >> 8) & 31) * 2048, tiles = ((control >> 2) & 15) * 16384;
    int affine = (layer >= 2 && (display & 7) == 5) || (layer == 3 && (display & 7) == 3);
    int wide = affine || ((control & 128) != 0);
    int size = control >> 14;
    int w = affine ? 128 << size : 256 << (size & 1);
    int h = affine ? w : 256 << (size >> 1);
    int bitmap = affine && (control & 128);
    if (bitmap) {
        static const int dimensions[][2] = {{128,128},{256,256},{512,256},{512,512}};
        w = dimensions[size][0];
        h = dimensions[size][1];
        map = ((control >> 8) & 31) * 16384;
    }
    /* BG mosaic repeats the screen-space sample at the top left of each
     * block. Apply it before scroll/affine mapping, not to the composited LCD. */
    unsigned mosaic = (control & 0x40) ? io[0x4c] : 0;
    int block_width = (mosaic & 15) + 1;
    if (mosaic >> 4)
        y -= y % (int)((mosaic >> 4) + 1);
    int dx = 256, dy = 0, x0 = (int)half(io + 16 + 4 * layer) * 256,
        y0 = (y + (int)half(io + 18 + 4 * layer)) * 256;
    if (affine) {
        const Byte *matrix = io + 0x20 + 16 * (layer - 2);
        dx = (int16_t)half(matrix);
        dy = (int16_t)half(matrix + 4);
        x0 = origin(matrix + 8) + y * (int16_t)half(matrix + 2);
        y0 = origin(matrix + 12) + y * (int16_t)half(matrix + 6);
    }
    for (int x = 0; x < 256; x++) {
        int sample = block_width == 1 ? x : x - x % block_width;
        int u = (x0 + sample * dx) >> 8, v = (y0 + sample * dy) >> 8;
        if (affine && !(control & 8192) && ((unsigned)u >= (unsigned)w || (unsigned)v >= (unsigned)h))
            continue;
        u &= w - 1;
        v &= h - 1;
        if (bitmap) {
            unsigned pixel = (unsigned)(v * w + u);
            if (control & 4) {
                unsigned direct = half(vram + ((map + 2 * pixel) & mask));
                if (direct & 0x8000)
                    put(line + x, direct & 32767, layer, control & 3, 0);
            } else {
                unsigned index = vram[(map + pixel) & mask];
                if (index)
                    put(line + x, half(host_palette + 1024 * engine + 2 * index), layer, control & 3, 0);
            }
            continue;
        }
        unsigned entry =
            affine ? (v / 8) * (w / 8) + u / 8
                   : ((v / 256) * (w / 256) + u / 256) * 1024 + ((v / 8) & 31) * 32 + ((u / 8) & 31);
        unsigned cell = half(vram + ((map + 2 * entry) & mask));
        unsigned tile = (tiles + (cell & 1023) * (wide ? 64 : 32)) & mask;
        int color = ink(vram + tile, cell & 1024 ? 7 - u : u, cell & 2048 ? 7 - v : v, wide);
        if (!color)
            continue;
        unsigned slot = layer < 2 && (control & 8192) ? layer + 2 : layer;
        const Byte *pal = host_palette + engine * 1024;
        if (wide && (display & (1u << 30)))
            pal = (engine ? host_sub_bg_ext + 8192 * slot : pc_main_bg_slot(slot)) + 512 * (cell >> 12);
        else if (!wide)
            pal += 32 * (cell >> 12);
        put(line + x, half(pal + 2 * color), layer, control & 3, 0);
    }
    return 1;
}
typedef struct {
    uint16_t color[256];
    Byte rank[256];
} ObjMosaic;

/* Rasterize OBJ windows first. Both passes use the same transformed
 * texel coordinates; transparent indices do not contribute coverage. */
static int objects(Pixel *line, unsigned display, int y, int engine, Byte *coverage,
                   ObjMosaic *anchors, const Byte *oam) {
    if (!engine && pc_fg_background())
        return 1;
    static const Byte shapes[3][4][2] = {{{8, 8}, {16, 16}, {32, 32}, {64, 64}},
                                         {{16, 8}, {32, 8}, {32, 16}, {64, 32}},
                                         {{8, 16}, {8, 32}, {16, 32}, {32, 64}}};
    unsigned mosaic = coverage ? 0 : host_io[engine * 4096 + 0x4d];
    unsigned width = (mosaic & 15) + 1, height = (mosaic >> 4) + 1;
    int first_row = mosaic && (unsigned)y % height == 0;
    if (first_row)
        memset(anchors->rank, 255, sizeof anchors->rank);
    unsigned boundary = (display & 16) ? 32u << ((display >> 20) & 3) : 32;
    for (int i = 0; i < 128; i++) {
        const Byte *obj = oam + 8 * i;
        unsigned a = half(obj), b = half(obj + 2), c = half(obj + 4);
        if ((a >> 14) == 3 || (a & 768) == 512)
            continue;
        const Byte *size = shapes[a >> 14][b >> 14];
        int w = size[0], h = size[1], scale = (a & 768) == 768 ? 2 : 1, wide = (a >> 13) & 1;
        int row = (y - (int)a) & 255;
        if (row >= h * scale)
            continue;
        unsigned mode = (a >> 10) & 3;
        if ((mode == 2) != (coverage != NULL))
            continue;
        if (mode == 3 && !(c >> 12))
            continue;
        const Byte *m = oam + 32 * ((b >> 9) & 31) + 6;
        for (int col = 0; col < w * scale; col++) {
            unsigned x = (b + col) & 511;
            if (x >= 256)
                continue;
            int u = col, v = row;
            if (a & 256) {
                int i = col - w * scale / 2, j = row - h * scale / 2;
                u = (((int16_t)half(m) * i + (int16_t)half(m + 8) * j) >> 8) + w / 2;
                v = (((int16_t)half(m + 16) * i + (int16_t)half(m + 24) * j) >> 8) + h / 2;
                if ((unsigned)u >= (unsigned)w || (unsigned)v >= (unsigned)h)
                    continue;
            } else {
                if (b & 4096)
                    u = w - 1 - u;
                if (b & 8192)
                    v = h - 1 - v;
            }
            unsigned rgb, semi = mode == 1;
            unsigned mask = engine ? 0x1ffff : 0x3ffff;
            if (mode == 3) {
                unsigned base = c & 1023, offset;
                if (display & 64) {
                    unsigned boundaryBytes = display & (1u << 22) ? 256 : 128;
                    offset = base * boundaryBytes + 2 * (v * w + u);
                } else {
                    unsigned pitch = display & 32 ? 256 : 128;
                    unsigned columns = pitch / 8;
                    offset = 2 * ((base / columns * 8 + v) * pitch + base % columns * 8 + u);
                }
                rgb = half(host_obj_tiles[engine] + (offset & mask));
                if (!(rgb & 0x8000))
                    continue;
                semi = (c >> 12) + 1;
            } else {
                unsigned stride = wide ? 64 : 32;
                unsigned tile = (c & 1023) * boundary + (v / 8) * ((display & 16) ? w / 8 * stride : 1024) +
                                (u / 8) * stride;
                int color = ink(host_obj_tiles[engine] + (tile & mask), u, v, wide);
                if (!color)
                    continue;
                if (coverage) {
                    coverage[x] = 1;
                    continue;
                }
                const Byte *pal = host_palette + 512 + engine * 1024;
                if (wide && (display >> 31))
                    pal = extended_obj[engine] + 512 * (c >> 12);
                else if (!wide)
                    pal += 32 * (c >> 12);
                rgb = half(pal + 2 * color);
            }
            int rank = 5 * ((c >> 10) & 3);
            /* OBJ mosaic uses LCD coordinates across sprite boundaries.
             * Preserve the current coverage and reuse the foremost opaque
             * sample at the block origin, before blending with the BG. */
            if (mosaic && (a & 0x1000)) {
                unsigned origin_x = x - x % width;
                if (first_row && x == origin_x && rank < anchors->rank[x]) {
                    anchors->rank[x] = rank;
                    anchors->color[x] = rgb;
                }
                if (anchors->rank[origin_x] == 255)
                    continue;
                rgb = anchors->color[origin_x];
            }
            if (line[x].layer == 4) {
                if (rank < line[x].rank) {
                    line[x].rank = rank;
                    line[x].top = rgb & 32767;
                    line[x].semi = semi;
                }
                continue;
            }
            if (line[x].second == 4 && rank < line[x].rank)
                line[x].behind = 255;
            put(line + x, rgb, 4, (c >> 10) & 3, semi);
        }
    }
    return 1;
}
/* WIN0 precedes WIN1. The second coordinate is excluded, including
 * when the interval wraps around the eight-bit display coordinate. */
static int inside(const Byte *bounds, int value) {
    int first = bounds[1], last = bounds[0];
    return first <= last ? value >= first && value < last : value >= first || value < last;
}
static Byte window_mask(const Byte *io, unsigned display, int x, int y, int covered) {
    if (!(display & 0xe000))
        return 63;
    for (unsigned w = 0; w < 2; w++)
        if ((display & (0x2000u << w)) && inside(io + 0x40 + 2 * w, x) && inside(io + 0x44 + 2 * w, y))
            return io[0x48 + w] & 63;
    return io[covered ? 0x4b : 0x4a] & 63;
}
static unsigned master(unsigned rgb, unsigned control) {
    unsigned mode = control >> 14, amount = control & 31;
    if (!amount || (mode != 1 && mode != 2))
        return rgb;
    if (amount > 16)
        amount = 16;
    unsigned result = 0;
    for (int shift = 0; shift <= 10; shift += 5) {
        unsigned c = (rgb >> shift) & 31;
        if (mode == 1)
            c += ((31 - c) * amount) >> 4;
        else
            c -= (c * amount) >> 4;
        result |= c << shift;
    }
    return result;
}
static int scan(PcScreen *out, PcSurface *geometry, const Byte *initial_oam) {
    ObjMosaic anchors;
    int engine = !geometry;
    const Byte *io = host_io + engine * 4096;
    unsigned display = word(io);
    if ((display & 7) != 0 && (display & 7) != 3 && (display & 7) != 5)
        return 0;
    for (int y = 0; y < 192; y++) {
        /* OAM can change while a latched list is scanned. Both OBJ
         * windows and ordinary objects sample the same row. With only
         * start/end observations, use the nearer display boundary,
         * without assigning a CPU duration to the submission. */
        const Byte *oam = geometry && 2 * y >= 192 ? host_oam : initial_oam;
        Pixel line[256];
        Byte coverage[256] = {0};
        if ((display & 0x9000) == 0x9000 && !objects(NULL, display, y, engine, coverage, NULL, oam))
            return 0;
        for (int x = 0; x < 256; x++)
            line[x] = (Pixel){.top = half(host_palette + engine * 1024) & 32767,
                              .rank = 255,
                              .behind = 255,
                              .layer = 5,
                              .mask = window_mask(io, display, x, y, coverage[x])};
        for (int layer = 3; layer >= 0; layer--) {
            if (!(display & (256u << layer)))
                continue;
            if (!layer && geometry && (display & 8)) {
                for (int x = 0; x < 256; x++) {
                    PcTexel sample = geometry->pixel[y][x];
                    if (sample.alpha)
                        put(line + x, sample.rgb555, 0, io[8] & 3, sample.alpha);
                }
            } else if (!bg(line, io, display, layer, y))
                return 0;
        }
        if ((display & 4096) && !objects(line, display, y, engine, NULL, &anchors, oam))
            return 0;
        for (int x = 0; x < 256; x++) {
            unsigned low = geometry ? geometry->pixel[y][x].low : 0;
            unsigned rgb = master(blend(line + x, io, low), half(io + 0x6c));
            if (geometry)
                geometry->pixel[y][x].rgb555 = rgb;
            else
                out->pixel[y][x] = rgb;
        }
    }
    return 1;
}

int pc_scan_sub(PcScreen *out) { return scan(out, NULL, host_oam + 1024); }
int pc_scan_main(PcSurface *geometry) { return scan(NULL, geometry, host_oam); }
int pc_scan_main_oam(PcSurface *geometry, const uint8_t *oam) {
    return scan(NULL, geometry, oam);
}
