#include "geometry_buffer.h"
static unsigned submitted, swaps;
static int swap_board(void) {
    const PcGeometryFrame *old = pc_geometry_front();
    unsigned sort = swaps & 1, w = (swaps >> 1) & 1;
    if (old)
        CHECK(old->count && old->words && old->batches);
    G3_SwapBuffers(sort, w);
    const PcGeometryFrame *f = pc_geometry_front();
    CHECK(f && f->count && f->length && f->manual_sort == (int)sort && f->w_buffer == (int)w);
    size_t cursor = 0;
    for (size_t j = 0; j < f->count; j++) {
        const PcGeometryBatch *b = f->batches + j;
        CHECK(b->start == cursor && b->dma == 3 && b->length && b->length <= f->length - cursor);
        cursor += b->length;
        submitted++;
    }
    CHECK(cursor == f->length);
    swaps++;
    return 0;
}
static int check_exchange(void) {
    unsigned a[] = {0x20, 0x001f};
    pc_geometry_begin();
    CHECK(!pc_geometry_front());
    MI_SendGXCommand(3, a, sizeof a);
    a[1] = 0x7c00;
    CHECK(!swap_board());
    const PcGeometryFrame *f = pc_geometry_front();
    CHECK(f->words[1] == 0x001f);
    CHECK(!memcmp(f->batches->view, camera_view(), sizeof f->batches->view));
    MI_SendGXCommand(3, a, sizeof a);
    CHECK(f->words[1] == 0x001f);
    CHECK(!swap_board());
    CHECK(pc_geometry_front()->words[1] == 0x7c00);
    G3_SwapBuffers(0, 0);
    CHECK(!pc_geometry_front()->count && !pc_geometry_front()->length);
    pc_geometry_release();
    CHECK(!pc_geometry_front());
    submitted = swaps = 0;
    return 0;
}
