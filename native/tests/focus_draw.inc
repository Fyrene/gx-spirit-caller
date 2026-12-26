#include "board_message.h"
extern char data_ov002_022d1910[], data_ov002_022d1410[], data_ov002_022d11bc[];
extern int func_ov002_022b84c0(void *, int *, int *);
static unsigned quad[49], sent;
static void capture_focus(unsigned dma, const void *ptr, unsigned bytes) {
    (void)dma;
    if (bytes == sizeof quad)
        memcpy(quad, ptr, bytes);
    sent += bytes;
}
static int check_focus_draw(PcScriptSlot *slot) {
    void *old = data_ov002_022d1b7c.scripts[0];
    data_ov002_022d1b7c.scripts[0] = slot;
    PcCardText text = gCardText;
    gCardText = (PcCardText){.active = 1, .background = 2, .foreground = 3};
    unsigned short saved;
    memcpy(&saved, data_ov002_022d1910 + 0x90, 2);
    int base, touch;
    memcpy(&base, data_ov002_022d1410 + 0x488, 4);
    memcpy(&touch, data_ov002_022d11bc, 4);
    CHECK(!touch && base >= 0 && base < 254);
    pc_bind_geometry(capture_focus);
    for (int k = 0; k < 3; k++) {
        PcCardObject *o = Script_FindObject(slot, 3, k + 46);
        CHECK(o);
        unsigned flags = o->flags;
        short value = o->state.values[0];
        unsigned short raw = 22 + 64 * (base + k);
        memcpy(data_ov002_022d1910 + 0x90, &raw, 2);
        PcCardFocus focus = {0};
        CHECK(func_ov002_022b84c0(NULL, &focus.texture, &focus.palette));
        o->flags = 4;
        func_02022260(o, 0, 0);
        sent = 0;
        gCardText.enabled = 0;
        func_ov002_022b540c(&focus);
        CHECK(!sent);
        gCardText.enabled = 1;
        o->flags |= 1024;
        func_ov002_022b540c(&focus);
        CHECK(!sent);
        o->flags = 4;
        func_02022260(o, 0, 256);
        func_ov002_022b540c(&focus);
        CHECK(!sent);
        func_02022260(o, 0, 0);
        func_ov002_022b540c(&focus);
        CHECK(sent == sizeof quad && quad[18] == 0x2a && quad[19] == 0x56402e00u - 512 * k);
        CHECK(quad[20] == 0x2b && quad[21] == (k == 2 ? 0xeb0u : k ? 0x150u : 0u));
        CHECK(quad[24] == 0x40 && quad[25] == 1 && quad[46] == 0x41 && quad[47] == 0x12 &&
              quad[48] == 1);
        for (int i = 0; i < 4; i++) {
            unsigned u = i == 1 || i == 2, v = i >= 2;
            CHECK(quad[27 + 5 * i] == ((u << 11) | (v << 27)));
            CHECK(quad[29 + 5 * i] == ((u ? 0x800u : 0xf800u) | ((v ? 0x800u : 0xf800u) << 16)));
        }
        o->flags = flags;
        o->state.values[0] = value;
    }
    memcpy(data_ov002_022d1910 + 0x90, &saved, 2);
    data_ov002_022d1b7c.scripts[0] = old;
    gCardText = text;
    pc_bind_geometry(count_geometry);
    puts("EUR focus: three textured quads and nine hidden cases OK");
    return 0;
}
