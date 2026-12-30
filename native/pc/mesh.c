#include "mesh.h"
#include <string.h>
extern const signed char gObject3dCommandParamCounts[256];

static int signed10(unsigned bits) { return (int)((bits & 1023) ^ 512) - 512; }
static int dot(const int *a, const int *b, unsigned n, unsigned stride) {
    uint64_t sum = 0;
    for (unsigned k = 0; k < n; k++)
        sum += (uint64_t)((int64_t)a[k] * b[stride * k]);
    return (int32_t)(sum >> 12);
}

static void multiply(int *matrix, const int *left, unsigned rows) {
    int temp[12];
    for (unsigned i = 0; i < rows; i++)
        for (unsigned j = 0; j < 3; j++) {
            unsigned extra = i == 3 ? (unsigned)matrix[9 + j] : 0;
            temp[i * 3 + j] = (int32_t)(extra + (unsigned)dot(left + 3 * i, matrix + j, 3, 3));
        }
    memcpy(matrix, temp, rows * 3 * sizeof(int));
}

typedef struct {
    PcFace face;
    PcVertex vertex;
    unsigned kind, seen, edge;
    int position[4];
    int open;
} Assembly;

static int emit(Assembly *a, const ViewSlot *view, const int *projection, PcFaceSink sink, void *arg) {
    if (!a->open)
        return 0;
    int eye[4] = {0, 0, 0, 4096};
    for (unsigned j = 0; j < 3; j++)
        eye[j] = dot(a->position, view->position + j, 4, 3);
    for (unsigned j = 0; j < 4; j++)
        a->vertex.clip[j] = dot(eye, projection + j, 4, 4);
    unsigned count = (a->kind & 1) ? 4 : 3;
    PcFace *f = &a->face;
    f->vertex[a->seen++] = a->vertex;
    if (a->seen != count)
        return 1;
    f->count = count;
    if (a->kind == 3) {
        PcVertex v = f->vertex[2];
        f->vertex[2] = f->vertex[3];
        f->vertex[3] = v;
    }
    if (!sink(arg, f))
        return 0;
    switch (a->kind) {
    case 2:
        /* Alternate winding, keeping the shared edge in opposite order. */
        f->vertex[a->edge] = f->vertex[2];
        a->edge ^= 1;
        a->seen = 2;
        break;
    case 3:
        f->vertex[0] = f->vertex[3];
        f->vertex[1] = f->vertex[2];
        a->seen = 2;
        break;
    default:
        a->seen = 0;
    }
    return 1;
}

int pc_mesh(const PcGeometryFrame *frame, PcFaceSink sink, void *arg, size_t *error) {
    Assembly a = {.position = {0, 0, 0, 4096}};
    *error = 0;
    for (size_t list = 0; list < frame->count; list++) {
        const PcGeometryBatch *b = frame->batches + list;
        *error = b->start;
        if (b->start > frame->length || b->length > frame->length - b->start)
            return 0;
        /* A display list may select texture coordinates, load identity,
         * then return to the position/vector stack before drawing. */
        static const int identity[16] = {4096, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 4096, 0, 0, 0, 0, 4096};
        const int *uv_matrix = b->uv;
        unsigned matrix_mode = b->mode;

        ViewSlot view, saved[32];
        size_t depth = 0;
        memcpy(view.position, b->view, sizeof view.position);
        memcpy(view.direction, b->vectors, sizeof view.direction);
        a.face.material = b;
        a.face.texture = b->texture;
        a.face.palette = b->palette;
        a.face.polygon = b->polygon;
        a.face.viewport = b->viewport;
        a.vertex.color = b->color;
        a.vertex.lit = 0;
        a.vertex.diffuse = b->diffuse;
        a.vertex.specular = b->specular;
        size_t end = b->start + b->length;
        for (size_t j = b->start; j < end;) {
            *error = j;
            unsigned op = frame->words[j++];
            if (op > 255)
                return 0;
            int len = gObject3dCommandParamCounts[op];
            if (len < 0 || (size_t)len > end - j)
                return 0;
            const unsigned *p = frame->words + j;
            unsigned v = len ? p[0] : 0;
            j += (unsigned)len;
            switch (op) {
            case 0:
                break;
            case 0x10:
                if (v > 3)
                    return 0;
                matrix_mode = v;
                break;
            case 0x15:
                if (matrix_mode != 3)
                    return 0;
                uv_matrix = identity;
                break;
            case 0x11:
                if (depth == 32)
                    return 0;
                saved[depth++] = view;
                break;
            case 0x12:
                if (!v || v > depth)
                    return 0;
                depth -= v;
                view = saved[depth];
                break;
            case 0x14:
                if (v >= 32)
                    return 0;
                view = b->slots[v];
                break;
            case 0x19:
            case 0x1a: {
                int m[12];
                memcpy(m, p, op == 0x19 ? 48 : 36);
                multiply(view.position, m, op == 0x19 ? 4 : 3);
                if (matrix_mode == 2)
                    multiply(view.direction, m, 3);
                break;
            }
            case 0x1b:
            case 0x1c: {
                int m[12] = {4096, 0, 0, 0, 4096, 0, 0, 0, 4096};
                if (op == 0x1b)
                    for (int k = 0; k < 3; k++)
                        m[k * 4] = (int32_t)p[k];
                else
                    memcpy(m + 9, p, 12);
                multiply(view.position, m, op == 0x1b ? 3 : 4);
                break;
            }
            case 0x20:
                a.vertex.color = v & 32767;
                a.vertex.lit = 0;
                break;
            case 0x21: {
                /* Expand GX 1.9 to 1.12 before the matrix product. */
                int n[3] = {8 * signed10(v), 8 * signed10(v >> 10), 8 * signed10(v >> 20)};
                for (unsigned k = 0; k < 3; k++)
                    a.vertex.normal[k] = dot(n, view.direction + k, 3, 3);
                a.vertex.lit = 1;
                break;
            }
            case 0x22: {
                int uv[4] = {(int16_t)v, (int16_t)(v >> 16), 1, 1};
                unsigned mode = a.face.texture >> 30;
                if (mode > 1)
                    return 0;
                for (unsigned k = 0; k < 2; k++)
                    a.vertex.uv[k] = mode ? dot(uv, uv_matrix + k, 4, 4) : uv[k];
                break;
            }
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x28: {
                int *q = a.position;
                if (op == 0x24 || op == 0x28) {
                    for (unsigned k = 0; k < 3; k++) {
                        int x = signed10(v >> (10 * k));
                        q[k] = op == 0x24 ? x * 64 : (int16_t)(q[k] + x);
                    }
                } else {
                    q[op == 0x27 ? 1 : 0] = (int16_t)v;
                    q[op == 0x26 || op == 0x27 ? 2 : 1] = (int16_t)(v >> 16);
                    if (op == 0x23)
                        q[2] = (int16_t)p[1];
                }
                if (!emit(&a, &view, b->projection, sink, arg))
                    return 0;
                break;
            }
            case 0x29:
                a.face.polygon = v;
                break;
            case 0x2a:
                a.face.texture = v;
                break;
            case 0x2b:
                a.face.palette = v;
                break;
            case 0x30:
                a.vertex.diffuse = v;
                if (v & 32768) {
                    a.vertex.color = v & 32767;
                    a.vertex.lit = 0;
                }
                break;
            case 0x31:
                a.vertex.specular = v;
                break;
            case 0x40:
                if (a.open || v > 3)
                    return 0;
                a.kind = v;
                a.edge = 0;
                a.open = 1;
                a.seen = 0;
                break;
            case 0x41:
                if (!a.open)
                    return 0;
                a.open = 0;
                break;
            default:
                return 0;
            }
        }
        if (depth)
            return 0;
    }
    return !a.open;
}
