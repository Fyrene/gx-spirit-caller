#include <stdio.h>
#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "resource test line %d\n", __LINE__);                                      \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
#include "frame_vram.h"
int check_frame_vram(void) {
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
    CHECK(data_021020f4 && data_021020fc && data_021020f8 && data_02102100);
    unsigned first = data_021020f4(0x20000, 1);
    CHECK(first == 0xa0000000u && !data_021020f4(16, 1));
    CHECK(!data_021020f8());
    CHECK(!data_021020f4(16, 1));
    CHECK(data_021020f4(0x10000, 0) == 0x10006000u && !data_021020f4(16, 0));
    NNS_GfdResetFrmTexVramState();
    CHECK(data_021020f4(0, 0) == 0x17ffe);
    CHECK(data_021020f4(1, 1) == 0x80010000u);
    CHECK(data_021020f4(17, 1) == 0x80020002u);
    NNS_GfdInitFrmTexVramManager(4, 0);
    CHECK(data_021020f4(0x20000, 1) == first && data_021020f4(0x20000, 1) == 0xa0008000u);
    CHECK(data_021020f4(16, 0) == 0x1fffe);
    unsigned palette = data_021020fc(8, 1, 1);
    CHECK(palette == 0x10000);
    CHECK(!data_02102100());
    CHECK(data_021020fc(8, 0, 1) == 0x10002 && data_021020fc(8, 0, 0) == 0x10ffe);
    NNS_GfdResetFrmPlttVramState();
    CHECK(data_021020fc(0x8000, 0, 0) == 0x10000000 && !data_021020fc(8, 0, 0));
    puts("frame VRAM: two and four banks, paired compression, palette directions and reset OK");
    return 0;
}
int check_camera_vram(void) {
    CHECK(data_021a08e4.end == 0x8000 && !data_021a08e4.cur);
    CHECK(data_0210210c[2] == data_02102120 + 2);
    for (int i = 0; i < 5; i++)
        CHECK(!data_02102120[i].start && data_02102120[i].enabled == (i < 3));
    return 0;
}
