#include "script-model.h"

static void check_materials(void)
{
    Context m = {0};
    const char bytes[] = "material";
    Dst_0200b250 src = {.a=5, .h4=128, .h6=128, .w8=bytes, .w10=bytes+1};
    for (int i=0; i<8; ++i) {
        m.entries[i].index = -1;
        m.entries2[i].index = -1;
        m.entries2[i].palette.f0 = bytes+2;
    }
    for (int i=0; i<8; ++i) {
        CHECK(pc_override_texture(&m, i, i+10, &src));
        CHECK(m.entries2[i].index == -1);
        CHECK(pc_override_palette(&m, i, i+20));
        CHECK(m.entries[i].texture.w8 == bytes && m.entries[i].texture.w10 == bytes+1);
        CHECK(m.entries[i].texture.w18 == i+10u && m.entries2[i].palette.f8 == i+20u);
        CHECK(m.entries2[i].palette.f0 == bytes+2);
    }
    CHECK(!pc_override_texture(&m, 8, 0, &src) && !pc_override_palette(&m, 8, 0));
    CHECK(pc_override_texture(&m, 7, 33, &src) && pc_override_palette(&m, 7, 34));
    m.entries[0].index = m.entries2[0].index = -1;
    CHECK(pc_override_palette(&m, 7, 35) && pc_override_texture(&m, 7, 36, &src));
    CHECK(m.entries[0].texture.w18 == 36 && m.entries2[0].palette.f8 == 35);
    CHECK(m.entries[7].texture.w18 == 33 && m.entries2[7].palette.f8 == 34);
}
