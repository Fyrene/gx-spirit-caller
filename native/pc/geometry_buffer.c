#include "geometry_buffer.h"
#include "model_instance.h"
#include "script_light.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

extern unsigned char host_io[8192];
typedef struct {
    PcGeometryBatch *batches;
    unsigned *words;
    size_t count, capacity, length, allocated;
} Storage;
static _Thread_local Storage buffers[2];
static _Thread_local PcGeometryFrame front;
static _Thread_local int writing, bound, valid;

static unsigned reg(unsigned offset) {
    unsigned value;
    memcpy(&value, host_io + offset, sizeof value);
    return value;
}

static void *grow(void *old, size_t *capacity, size_t required, size_t stride) {
    if (required <= *capacity)
        return old;
    if (required > SIZE_MAX / stride / 2)
        abort();
    size_t next = 2 * required;
    void *p = realloc(old, next * stride);
    if (!p)
        abort();
    *capacity = next;
    return p;
}

static void submit(unsigned channel, const void *data, unsigned bytes) {
    Storage *s = &buffers[writing];
    size_t n = bytes / sizeof(unsigned);
    if (!bound || !n || (bytes & 3) || n > SIZE_MAX - s->length || s->count == SIZE_MAX)
        abort();
    s->batches = grow(s->batches, &s->capacity, s->count + 1, sizeof *s->batches);
    s->words = grow(s->words, &s->allocated, s->length + n, sizeof *s->words);
    PcGeometryBatch *b = s->batches + s->count++;
    b->start = s->length;
    b->length = n;
    b->dma = channel;
    b->polygon = reg(0x4a4);
    b->texture = reg(0x4a8);
    b->palette = reg(0x4ac);
    b->diffuse = reg(0x4c0);
    b->specular = reg(0x4c4);
    b->color = reg(0x480);
    b->mode = reg(0x440) & 3;
    b->viewport = reg(0x580);
    for (unsigned i = 0; i < 4; i++) {
        b->light_direction[i] = pc_lights[i].direction;
        b->light_color[i] = pc_lights[i].color;
    }
    memcpy(b->projection, camera_projection(), sizeof b->projection);
    memcpy(b->view, camera_view(), sizeof b->view);
    memcpy(b->vectors, camera_vectors(), sizeof b->vectors);
    memcpy(b->uv, camera_texture(), sizeof b->uv);
    camera_snapshot_slots(b->slots);
    memcpy(s->words + s->length, data, bytes);
    s->length += n;
}

void pc_geometry_begin(void) {
    if (bound)
        abort();
    bound = 1;
    pc_bind_geometry(submit);
}

void G3_SwapBuffers(int manual_sort, int w_buffer) {
    if (!bound || (unsigned)manual_sort > 1 || (unsigned)w_buffer > 1) {
        fputs("GX swap requires a geometry buffer and valid sort/depth modes\n", stderr);
        abort();
    }
    Storage *s = &buffers[writing];
    front = (PcGeometryFrame){s->batches, s->words, s->count, s->length,
                              reg(0x350), reg(0x354) & 32767, reg(0x60) & 65535,
                              manual_sort, w_buffer};
    valid = 1;
    writing ^= 1;
    buffers[writing].count = buffers[writing].length = 0;
}

const PcGeometryFrame *pc_geometry_front(void) { return valid ? &front : NULL; }

void pc_geometry_release(void) {
    if (bound)
        pc_bind_geometry(NULL);
    for (int i = 0; i < 2; i++) {
        free(buffers[i].words);
        free(buffers[i].batches);
        buffers[i] = (Storage){0};
    }
    front = (PcGeometryFrame){0};
    writing = valid = bound = 0;
}
