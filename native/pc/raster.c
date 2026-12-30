#include "raster.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
/* Host raster stage for the fixed-function model lists. Keep subpixel
 * coordinates through clipping. Interpolate attributes using reciprocal w. */
enum { X, Y, Z, W, U, V, R, G, B, CHANNELS };
typedef struct {
    double val[CHANNELS];
} Point;
typedef struct {
    PcSurface *surface;
    const PcGeometryFrame *frame;
    PcTextureMemory memory;
} Pass;

static int ch(unsigned col, int c) { return (col >> (c * 5)) & 31; }
static void shade(Point *p, const PcVertex *v, const PcFace *f) {
    for (int i = 0; i < 3; i++)
        p->val[R + i] = ch(v->lit ? v->specular >> 16 : v->color, i);
    if (!v->lit)
        return;
    for (int i = 0; i < 4; i++) {
        if (!(f->polygon & (1u << i)))
            continue;
        const PcEyeLight *light = &f->material->light[i];
        unsigned color = f->material->light_color[i];
        int64_t dot = 0, half = 0;
        for (int k = 0; k < 3; k++) {
            dot += (int64_t)light->direction[k] * v->normal[k];
            half -= (int64_t)light->half_vector[k] * v->normal[k];
        }
        /* The diffuse term negates the shifted dot product. The half
         * vector is negated before the shift. Both use 12 fractional bits. */
        int64_t diffuse = dot < 0 ? -(dot >> 12) : 0;
        half >>= 12;
        int spec = 0;
        if (half > 0 && !(v->specular & 32768)) {
            /* The shininess table is cleared. Without the table, truncate
             * the square before doubling, then saturate to twelve bits. */
            spec = half >= 4096 ? 4095 : 2 * (int)((half * half) >> 12) - 4096;
            if (spec < 0)
                spec = 0;
        }
        for (int k = 0; k < 3; k++) {
            int intensity = ch(color, k);
            p->val[R + k] += (intensity * ch(v->diffuse >> 16, k) >> 5) +
                             (intensity * ch(v->diffuse, k) * diffuse >> 17) +
                             (intensity * ch(v->specular, k) * spec >> 17);
        }
    }
    for (int i = 0; i < 3; i++)
        p->val[R + i] = fmin(31, p->val[R + i]);
}

static Point mix(Point a, Point b, double t) {
    for (int k = 0; k < CHANNELS; k++)
        a.val[k] += (b.val[k] - a.val[k]) * t;
    return a;
}
static int clip(Point *in, Point *out, int n, int axis, int sign) {
    int count = 0;
    Point a = in[n - 1];
    double da = a.val[W] + sign * a.val[axis];
    for (int i = 0; i < n; i++) {
        Point b = in[i];
        double db = b.val[W] + sign * b.val[axis];
        if ((da < 0) != (db < 0)) {
            if (count == 16)
                return -1;
            /* Compute the intersection from the inside endpoint in float.
             * Rounding W here affects both edges of later texture spans. */
            Point hit = da >= 0 ? a : b;
            const double *outside = da >= 0 ? b.val : a.val;
            float x0 = (float)hit.val[axis], x1 = (float)outside[axis];
            float plane0 = -sign * (float)hit.val[W], plane1 = -sign * (float)outside[W];
            float delta = (plane1 - plane0) - (x1 - x0);
            if (delta == 0) {
                /* A crossing can collapse when converted to float. */
                hit = mix(a, b, da / (da - db));
            } else {
                float t = (x0 - plane0) / delta;
                for (int j = 0; j < CHANNELS; j++) {
                    float start = (float)hit.val[j];
                    hit.val[j] = start + ((float)outside[j] - start) * t;
                }
            }
            hit.val[axis] = -sign * hit.val[W];
            out[count++] = hit;
        }
        if (db >= 0) {
            if (count == 16)
                return -1;
            out[count++] = b;
        }
        a = b;
        da = db;
    }
    return count;
}

static int fragment(Pass *pass, const PcFace *f, int x, int y, Point p, float span_w) {
    PcSurface *s = pass->surface;
    unsigned attr = f->polygon;
    double w = 1 / p.val[W];
    unsigned z;
    if (pass->frame->w_buffer) {
        z = (unsigned)fmin(16777215, fmax(0, w));
    } else {
        /* SoftRasterizer compares expanded Z15, including ties on
         * overlapping surfaces. The far endpoint uses 24 bits less two. */
        unsigned z15 = (unsigned)fminf(32767, fmaxf(0, (float)p.val[Z] * 32767));
        z = z15 == 32767 ? 0xfffffc : z15 << 9;
    }
    unsigned old = s->depth[y][x];
    if ((attr & 0x4000) ? fabs((double)old - z) > 512 : z >= old)
        return 1;
    PcTexel sample;
    int u = span_w ? (int)floorf((float)p.val[U] * span_w / 16) : (int)floor(p.val[U] * w / 16);
    int v = span_w ? (int)floorf((float)p.val[V] * span_w / 16) : (int)floor(p.val[V] * w / 16);
    if (!pc_texel(pass->memory, f->texture, f->palette, u, v, &sample))
        return 0;
    unsigned alpha = (((attr >> 16 & 31) + 1) * (sample.alpha + 1) - 1) >> 5;
    if (!alpha)
        return 1;
    unsigned id = attr >> 24 & 63;
    if (alpha < 31 && s->blended[y][x] == id)
        return 1;
    PcTexel *dst = &s->pixel[y][x];
    unsigned rgb = 0, low = 0;
    for (int k = 0; k < 3; k++) {
        unsigned c = (unsigned)fmin(63, fmax(0, floorf((float)p.val[R + k] + 0.5f)));
        unsigned tex = pc_channel6(sample, k);
        unsigned value = ((c + 1) * (tex + 1) - 1) >> 6;
        if (alpha < 31 && dst->alpha && (pass->frame->display & 8))
            value = (value * (alpha + 1) + pc_channel6(*dst, k) * (31 - alpha)) >> 5;
        rgb |= (value >> 1) << (5 * k);
        low |= (value & 1) << k;
    }
    if (alpha == 31 || (attr & 0x800))
        s->depth[y][x] = z;
    s->blended[y][x] = alpha == 31 ? 255 : id;
    dst->rgb555 = rgb;
    dst->low = low;
    if (alpha > dst->alpha)
        dst->alpha = alpha;
    return 1;
}

typedef struct {
    PcFace face;
    float low, high;
    size_t index;
    int translucent;
} OrderedFace;
typedef struct {
    OrderedFace *items;
    size_t count, capacity;
    int manual;
} Order;

static int collect(void *arg, const PcFace *f) {
    Order *s = arg;
    if (s->count == s->capacity) {
        if (s->capacity > SIZE_MAX / 2 / sizeof *s->items)
            return 0;
        size_t capacity = s->capacity ? 2 * s->capacity : 64;
        OrderedFace *items = realloc(s->items, capacity * sizeof *items);
        if (!items)
            return 0;
        s->items = items;
        s->capacity = capacity;
    }
    OrderedFace *item = s->items + s->count;
    item->index = s->count++;
    item->face = *f;
    unsigned fmt = f->texture >> 26 & 7;
    item->translucent = (f->polygon >> 16 & 31) < 31 || fmt == 1 || fmt == 6;
    item->low = item->high = 0;
    if (!item->translucent || !s->manual) {
        for (unsigned i = 0; i < f->count; ++i) {
            const int *c = f->vertex[i].clip;
            float w = c[3] ? (float)c[3] : 4096.0f * 1e-8f;
            float y = 1.0f - ((float)c[1] + w) / (2 * w);
            if (!i || y < item->low)
                item->low = y;
            if (!i || y > item->high)
                item->high = y;
        }
    }
    return 1;
}

/* Sort before clipping. Equal-depth fragments keep the first writer,
 * so ties in both bounds must preserve submission order. In manual mode
 * translucent polygons have identical keys and retain their order. */
static int by_y(const void *pa, const void *pb) {
    const OrderedFace *a = pa, *b = pb;
    if (a->translucent != b->translucent)
        return a->translucent - b->translucent;
    if (a->high != b->high)
        return a->high < b->high ? -1 : 1;
    if (a->low != b->low)
        return a->low < b->low ? -1 : 1;
    return (a->index > b->index) - (a->index < b->index);
}

static int face(Pass *pass, const PcFace *f) {
    unsigned alpha = f->polygon >> 16 & 31;
    if (!alpha || ((f->polygon >> 4) & 3))
        return 0;
    Point a[16], b[16];
    int n = (int)f->count;
    for (int i = 0; i < n; i++) {
        const PcVertex *v = f->vertex + i;
        for (int k = 0; k < 4; k++)
            a[i].val[k] = v->clip[k];
        a[i].val[U] = v->uv[0];
        a[i].val[V] = v->uv[1];
        shade(&a[i], v, f);
        /* GX expands nonzero vertex channels to odd RGB6 levels before
         * clipping and interpolation. Intermediate levels can be even. */
        for (int k = R; k <= B; ++k) {
            double c = a[i].val[k];
            a[i].val[k] = 2 * c + (c != 0);
        }
    }
    /* Clip X, Y, then Z. A corner generated by two planes inherits
     * attributes from the intersections with the first plane. */
    for (int axis = X; axis <= Z; axis++) {
        n = clip(a, b, n, axis, 1);
        if (n <= 0)
            return !n;
        n = clip(b, a, n, axis, -1);
        if (n <= 0)
            return !n;
    }
    int left = f->viewport & 255, bottom = f->viewport >> 8 & 255;
    int width = (int)(f->viewport >> 16 & 255) - left + 1,
        height = (int)(f->viewport >> 24) - bottom + 1;
    if (width <= 0 || height <= 0)
        return 0;
    double ymin = 192, ymax = 0;
    for (int i = 0; i < n; i++) {
        double *p = a[i].val;
        if (p[W] <= 0)
            return 1;
        /* Round the homogeneous viewport divide in float, before snapping
         * to the 1/16 grid. Reusing the double reciprocal below can move
         * an edge across a sample. Keep attribute interpolation separate. */
        float w = (float)p[W];
        float x = ((float)p[X] + w) / (2 * w);
        float y = ((float)p[Y] + w) / (2 * w);
        float z = ((float)p[Z] + w) / (2 * w);
        double inv = 1 / p[W];
        for (int j = 0; j < CHANNELS; j++)
            p[j] *= inv;
        p[W] = inv;
        p[Z] = z;
        p[X] = left + x * width;
        p[Y] = 192 - (bottom + y * height);
    }
    /* Determine facing before snapping to the 1/16-pixel grid.
     * Rounding can reverse the winding of a thin projected face. */
    float area = 0;
    for (int i = 0; i < n; i++) {
        const double *p = a[i].val, *q = a[i ? i - 1 : n - 1].val;
        area += ((float)p[Y] + (float)q[Y]) * ((float)p[X] - (float)q[X]);
    }
    int back = area < 0;
    if (!(f->polygon & (back ? 64 : 128)))
        return 1;
    for (int i = 0; i < n; i++) {
        double *p = a[i].val;
        p[X] = floor(p[X] * 16) / 16;
        p[Y] = floor(p[Y] * 16) / 16;
        ymin = fmin(ymin, p[Y]);
        ymax = fmax(ymax, p[Y]);
    }
    /* Carry Z, reciprocal W, texture and RGB6 interpolants between rows. */
    float edge[16][CHANNELS - Z], step[16][CHANNELS - Z];
    for (int y = (int)fmax(0, ceil(ymin)); y < 192 && y < ymax; y++) {
        Point l = {0}, r = {0};
        const float *lo = NULL, *hi = NULL;
        l.val[X] = 1e9;
        r.val[X] = -1e9;
        for (int i = 0; i < n; i++) {
            Point p = a[i], q = a[(i + 1) % n];
            if ((p.val[Y] <= y) == (q.val[Y] <= y))
                continue;
            Point h = mix(p, q, (y - p.val[Y]) / (q.val[Y] - p.val[Y]));
            /* Start at the fractional offset to the first covered row.
             * Re-evaluating the quotient on each row changes texel ties. */
            if (y == 0 || (p.val[Y] > y - 1 && q.val[Y] > y - 1)) {
                const double *top = p.val[Y] < q.val[Y] ? p.val : q.val;
                const double *bottom = top == p.val ? q.val : p.val;
                float scale = 1.0f / (float)(bottom[Y] - top[Y]);
                for (int k = 0; k < CHANNELS - Z; k++) {
                    float start = (float)top[Z + k];
                    step[i][k] = ((float)bottom[Z + k] - start) * scale;
                    edge[i][k] = start + (float)(y - top[Y]) * step[i][k];
                }
            } else {
                for (int k = 0; k < CHANNELS - Z; k++)
                    edge[i][k] += step[i][k];
            }
            /* Follow the directed edges. A twisted quad can cross
             * itself, leaving an inverted (empty) part of the span. */
            int left_edge = (q.val[Y] > p.val[Y]) == !back;
            if (left_edge && h.val[X] < l.val[X]) {
                l = h;
                lo = edge[i];
            }
            if (!left_edge && h.val[X] > r.val[X]) {
                r = h;
                hi = edge[i];
            }
        }
        /* Edge intersections retain subpixel precision. The horizontal
         * interpolator starts at the first covered integer column and
         * ends at the first excluded column, before viewport clipping. */
        int first = (int)ceil(l.val[X]), end = (int)ceil(r.val[X]);
        if (!lo || !hi || first >= end)
            continue;
        /* GX interpolates RGB6/W with the same float increments as
         * texture coordinates. Direct evaluation at x changes half ties.
         * Keep the independent depth sample for W-buffer comparisons. */
        float inv_width = 1.0f / (float)(end - first);
        float span[CHANNELS - Z], delta[CHANNELS - Z];
        for (int k = 0; k < CHANNELS - Z; k++) {
            span[k] = lo[k];
            delta[k] = (hi[k] - lo[k]) * inv_width;
        }
        for (int x = first; x < 256 && x < end; x++) {
            Point p = mix(l, r, (double)(x - first) / (end - first));
            float inv = span[W - Z];
            float span_w = inv > 0 ? 1.0f / inv : 0;
            p.val[Z] = span[0];
            if (span_w) {
                p.val[U] = span[U - Z];
                p.val[V] = span[V - Z];
                for (int k = R; k <= B; k++)
                    p.val[k] = span[k - Z] * span_w;
            } else {
                for (int k = R; k <= B; k++)
                    p.val[k] /= p.val[W];
            }
            for (int k = 0; k < CHANNELS - Z; k++)
                span[k] += delta[k];
            if (x < 0)
                continue;
            if (!fragment(pass, f, x, y, p, span_w))
                return 0;
        }
    }
    return 1;
}
int pc_render_geometry(PcSurface *s, const PcGeometryFrame *f, PcTextureMemory m, size_t *error) {
    PcTexel clear = pc_rgb555(f->clear & 32767, f->clear >> 16 & 31);
    memset(s->blended, 255, sizeof s->blended);
    for (int y = 0; y < 192; y++)
        for (int x = 0; x < 256; x++) {
            s->pixel[y][x] = clear;
            s->depth[y][x] = f->depth * 512 + (f->depth == 32767 ? 511 : 0);
        }
    Order order = {.manual = f->manual_sort};
    int ok = pc_mesh(f, collect, &order, error);
    if (ok && order.count > 1)
        qsort(order.items, order.count, sizeof *order.items, by_y);
    Pass pass = {s, f, m};
    for (size_t i = 0; ok && i < order.count; ++i)
        ok = face(&pass, &order.items[i].face);
    free(order.items);
    return ok;
}
