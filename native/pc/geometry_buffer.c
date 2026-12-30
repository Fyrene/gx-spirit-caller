#include "geometry_buffer.h"
#include "video_clock.h"
#include "texture_queue.h"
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
static _Thread_local PcGeometryFrame front, latched;
static _Thread_local int writing, bound, valid, latched_slot = -1;

extern unsigned char host_oam[2048];
static _Thread_local uint8_t scan_oam[1024];
static _Thread_local int have_scan_oam;

typedef struct { unsigned generation, writes, reset; } Residency;
static _Thread_local Residency submitted_resources, latched_resources;
static _Thread_local unsigned char submitted_banks[7], latched_banks[7];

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
    /* The main engine can already be scanning the latched list when
     * the next geometry starts. Preserve its OBJ attributes (including
     * affine slots) before later writes. Live OAM remains writable. */
    if (!s->count && latched_slot >= 0 && latched.count && writing != latched_slot) {
        memcpy(scan_oam, host_oam, sizeof scan_oam);
        have_scan_oam = 1;
    }
    /* A second submission before VBlank can reuse the old storage. */
    if (writing == latched_slot)
        latched_slot = -1;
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
        b->light[i] = pc_eye_lights[i];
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
    submitted_resources = (Residency){pc_texture_generation(), pc_texture_writes(), pc_texture_reset_id()};
    memcpy(submitted_banks, host_io + 0x240, sizeof submitted_banks);
    valid = 1;
    writing ^= 1;
    buffers[writing].count = buffers[writing].length = 0;
}

void pc_geometry_vblank(void) {
    have_scan_oam = 0;
    if (valid) {
        latched = front;
        latched_resources = submitted_resources;
        memcpy(latched_banks, submitted_banks, sizeof latched_banks);
        latched_slot = writing ^ 1;
    }
}

/* A leading batch without a bound image or palette may appear or
 * disappear while the animated batches behind it remain resident.
 * Only accept a complete matching binding sequence at the tail. */
static int same_bindings(void) {
    const PcGeometryFrame *a = &latched, *b = &front;
    if (a->batches[0].texture == b->batches[0].texture &&
        a->batches[0].palette == b->batches[0].palette)
        return 1;
    if (a->count > b->count) {
        a = &front;
        b = &latched;
    }
    size_t extra = b->count - a->count;
    if (!extra || !a->batches[0].texture ||
        latched_resources.writes != pc_texture_writes())
        return 0;
    for (size_t i = 0; i < extra; ++i)
        if (b->batches[i].texture || b->batches[i].palette)
            return 0;
    for (size_t i = 0; i < a->count; ++i) {
        const PcGeometryBatch *x = &a->batches[i], *y = &b->batches[i + extra];
        if (x->texture != y->texture || x->palette != y->palette || x->length != y->length)
            return 0;
    }
    return 1;
}

/* An empty latched list draws only the clear color. A nonempty
 * list may be retired when its resources are no longer available. */
static int continuing_list(void) {
    const PcGeometryFrame *prefix = front.count < latched.count ? &front : &latched;
    if (!prefix->count)
        return !latched.count;
    /* Keep a running animation on its published list even if commands
     * or batch counts change. A different initial binding may start a
     * replacement list while the previous resources are still resident. */
    if ((latched.display & front.display & 1) &&
        same_bindings() &&
        latched_resources.reset == pc_texture_reset_id() &&
        /* Unlinking alone does not overwrite the published list's texels. */
        (latched_resources.generation == pc_texture_generation() ||
         latched_resources.writes == pc_texture_writes()) &&
        !memcmp(latched_banks, host_io + 0x240, sizeof latched_banks))
        return 1;
    /* Otherwise retain the existing exact-prefix rule. */
    for (size_t i = 0; i < prefix->count; ++i) {
        const PcGeometryBatch *a = front.batches + i, *b = latched.batches + i;
        if (a->length != b->length || a->texture != b->texture || a->palette != b->palette)
            return 0;
    }
    return memcmp(front.words, latched.words, prefix->length * sizeof(*front.words)) == 0;
}

const PcGeometryFrame *pc_geometry_front(void) {
    if (latched_slot == writing && continuing_list())
        return &latched;
    return valid ? &front : NULL;
}

const PcGeometryFrame *pc_geometry_for_scan(const uint8_t **main_oam) {
    const PcGeometryFrame *frame = pc_geometry_front();
    *main_oam = have_scan_oam && frame == &latched && (host_io[0] & 8) &&
                (host_io[1] & 1) ? scan_oam : host_oam;
    return frame;
}

void pc_geometry_release(void) {
    have_scan_oam = 0;
    if (bound)
        pc_bind_geometry(NULL);
    for (int i = 0; i < 2; i++) {
        free(buffers[i].words);
        free(buffers[i].batches);
        buffers[i] = (Storage){0};
    }
    latched_slot = -1;
    front = latched = (PcGeometryFrame){0};
    writing = valid = bound = 0;
}
