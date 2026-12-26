#include "field_menu.h"
#include "game/ov002_duel.h"
extern void *func_ov002_021afb90(int);
extern unsigned short data_ov002_022d1a9c[];
static int mark_sounds;
static int mark_sound(int id, int b, int c, int d) {
    if (id != 0x36 || b != -1 || c || d != 1)
        abort();
    return ++mark_sounds;
}
static int mark_tiles(const char *name, int offset) {
    u8 *file = File_Load(name, 4, 0);
    CHECK(file);
    size_t n = card_length(file);
    size_t p = 16;
    while (p + 32 <= n && memcmp(file + p, "OBJD", 4)) {
        unsigned length;
        memcpy(&length, file + p + 4, 4);
        CHECK(length >= 8);
        p += length;
    }
    CHECK(p + 32 <= n);
    unsigned metadata, length;
    memcpy(&metadata, file + p + 12, 4);
    memcpy(&length, file + p + 28, 4);
    p += 32 + ((metadata + 3) & ~3u);
    CHECK(length && p + length <= n && offset + length <= 0x20000);
    CHECK(!memcmp(file + p, host_obj_tiles[1] + offset, length));
    Task_Invoke(file);
    return 0;
}
static int check_field_marks(void) {
    PcFieldMenu m = {0};
    unsigned *entry = func_ov002_021afb90(0);
    unsigned saved = *entry;
    *entry = 0x4021;
    func_ov002_022a7e00(&m.marks, 0, 0, 0, 1);
    CHECK(*entry == 0x21 && m.marks.count == 1 && m.marks.active == 1);
    CHECK(!mark_tiles("/Duel2D/fusion.LZ5bg", 0xae80));
    func_ov002_022a7f54(&m.marks, 0, 0, 0, 1);
    CHECK(*entry == 0x4021 && !m.marks.count && !m.marks.active && m.marks.selected == 1 &&
          m.marks.timer == 32);
    *entry = saved;
    func_ov002_022a7e00(&m.marks, 1, 0, 0, 0);
    func_ov002_022a7e00(&m.marks, 1, 0, 0, 0);
    CHECK(m.marks.count == 1 && m.marks.selected == -1);
    CHECK(!mark_tiles("/Duel2D/tribute.LZ5bg", 0xae80));
    func_ov002_022a7f54(&m.marks, 1, 0, 0, 0);
    CHECK(!m.marks.count && !m.marks.active);
    pc_chain_mark_add(&m, 1, 8, 2, mark_sound);
    CHECK(!mark_sounds && !m.chainCount);
    pc_chain_mark_add(&m, 1, 8, 1, mark_sound);
    pc_chain_mark_add(&m, 0, 3, 2, mark_sound);
    CHECK(mark_sounds == 2 && m.chain[0] == 17 && m.chain[1] == 6 && m.chainTimer == 16);
    CHECK(!mark_tiles("/Duel2D/chain_anime.LZ5bg", 0xb980));
    pc_chain_mark_remove(&m, 1, mark_sound);
    CHECK(mark_sounds == 2 && m.chainCount == 2);
    pc_chain_mark_remove(&m, 2, mark_sound);
    CHECK(mark_sounds == 3 && m.chainCount == 1 && m.chainTimer == -16);
    int old = data_ov002_022cf16c.selectionKind;
    unsigned short first = data_ov002_022d1a9c[0];
    data_ov002_022d1a9c[0] = 1;
    data_ov002_022cf16c.selectionKind = 1;
    func_ov002_022a822c((char *)&m);
    CHECK(!mark_tiles("/Duel2D/draw_icon_#.LZ5bg", 0xb980));
    data_ov002_022cf16c.selectionKind = 0;
    func_ov002_022a822c((char *)&m);
    CHECK(!mark_tiles("/Duel2D/cursor_sel.LZ5bg", 0xb980));
    data_ov002_022cf16c.selectionKind = old;
    data_ov002_022d1a9c[0] = first;
    func_ov002_022a8530((char *)&m);
    CHECK(!mark_tiles("/duel2d/operating.LZ5bg", 0xc980));
    return 0;
}
