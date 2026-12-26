#include "mesh.h"
typedef struct {
    PcFace face[4];
    unsigned count;
} MeshTest;

static int capture_face(void *context, const PcFace *face) {
    MeshTest *test = context;
    if (test->count >= 4)
        return 0;
    test->face[test->count++] = *face;
    return 1;
}

static int check_mesh(void) {
    unsigned data[] = {0x40, 2, 0x24, 1023, 0x25, 1, 0x26, 2, 0x28, 1, 0x23, 4, 0, 0x41};
    PcGeometryBatch batch = {.length = sizeof data / sizeof data[0]};
    PcGeometryFrame frame = {.batches = &batch, .words = data, .length = batch.length, .count = 1};
    for (int i = 0; i < 4; i++)
        batch.projection[i * 5] = 4096;
    for (int i = 0; i < 3; i++)
        batch.view[i * 4] = 4096;
    batch.view[9] = 64;
    MeshTest test = {0};
    size_t failure;
    CHECK(pc_mesh(&frame, capture_face, &test, &failure) && test.count == 3);
    static const int order[3][3] = {{0, 65, 66}, {66, 65, 67}, {66, 67, 68}};
    for (int i = 0; i < 3; i++) {
        CHECK(test.face[i].count == 3);
        for (int j = 0; j < 3; j++) {
            CHECK(test.face[i].vertex[j].clip[0] == order[i][j]);
            CHECK(test.face[i].vertex[j].clip[3] == 4096);
        }
    }
    data[1] = 3;
    batch.length = 10;
    test.count = 0;
    CHECK(!pc_mesh(&frame, capture_face, &test, &failure));
    data[10] = 0x41;
    batch.length = 11;
    test.count = 0;
    CHECK(pc_mesh(&frame, capture_face, &test, &failure) && test.count == 1 && test.face[0].count == 4);
    CHECK(test.face[0].vertex[2].clip[0] == 67 && test.face[0].vertex[3].clip[0] == 66);
    data[10] = 0x23;
    CHECK(!pc_mesh(&frame, capture_face, &test, &failure) && failure == 10);
    data[0] = 0xff;
    CHECK(!pc_mesh(&frame, capture_face, &test, &failure) && failure == 0);
    puts("Model strips, winding, signed deltas and truncated lists OK");
    return 0;
}
