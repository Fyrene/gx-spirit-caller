#include "controls.h"
static int check_field_keys(void) {
    extern void func_ov002_022a74e0(char *);
    extern unsigned char data_ov002_022d0f2c[];
    extern unsigned short data_ov002_022d1a9c[];
    extern char data_ov002_022d1410[];
    extern u8 host_io[8192], host_vram[0xa4000];
    PcFieldMenu *b = (void *)data_ov002_022d1410, saved = *b;
    int *busy = (int *)(data_ov002_022d0f2c + 0xd4), was = *busy;
    int local = data_ov002_022cd73c[1], active = data_ov002_022d1a9c[0];
    u8 *opts = (u8 *)&gSave + sizeof gSave.playTime, old = *opts;
    u32 field = gSharedState.unkb84;
    PcSoundDriver d = {capture_voice, capture_fade, capture_delay, capture_busy};
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, d));
    data_ov002_022d1a9c[0] = 0;
    memset(b, 0, sizeof *b);
    int before = loads;
    for (int side = 0; side < 2; side++) {
        data_ov002_022cd73c[1] = side;
        for (int player = 0; player < 2; player++) {
            b->hands[player].count = 5;
            b->cursor = 22 + player;
            *busy = 1;
            duel_keys_update(0);
            duel_keys_update(0x20);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 22 + player);
            *busy = 0;
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == (0x4000 + 22 + player + 64 * (side == player ? 4 : 1)) &&
                  b->pressed == b->cursor);
            duel_keys_update(0x10);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 0x4000 + 22 + player && voices[4].key == 0x9300038);
        }
    }
    CHECK(loads == before + 8 && load_flags == 0x1403);
    for (int player = 0; player < 2; player++) {
        memcpy(b->hands[player].nodes + 0xa0, &player, sizeof player);
        for (unsigned layout = 0; layout < 4; layout++) {
            *opts = (old & ~24) | (layout << 3);
            int forward = player == data_ov002_022cd73c[1] ? 0x40 : 0x80;
            b->cursor = 22 + player + 2 * 64;
            duel_keys_update(0);
            duel_keys_update(forward);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 0x4000 + 14 + player);
            duel_keys_update(forward ^ 0xc0);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 0x4000 + 22 + player + 2 * 64);
            b->cursor = 4 + player;
            duel_keys_update(forward);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 0x4000 + 4 + (player ^ 1));
            b->hands[player].count = 0;
            b->cursor = 14 + player;
            duel_keys_update(forward ^ 0xc0);
            func_ov002_022a74e0((char *)b);
            /* An empty hand projects x=140 onto the opposite hand's middle card. */
            CHECK(b->cursor == 0x4000 + 22 + (player ^ 1) + 2 * 64);
            b->hands[player ^ 1].count = 1;
            b->cursor = 14 + player;
            duel_keys_update(0);
            duel_keys_update(forward ^ 0xc0);
            func_ov002_022a74e0((char *)b);
            CHECK(b->cursor == 0x4000 + 22 + (player ^ 1));
            b->hands[player].count = 5;
            b->hands[player ^ 1].count = 5;
        }
    }
    pc_sound_close();
    data_ov002_022d1a9c[0] = 1;
    *opts &= ~24;
    u16 baseline[768];
    for (unsigned field_id = 0; field_id < 49; field_id++) {
        gSharedState.unkb84 = field_id;
        for (unsigned k = 0; k < 4; k++) {
            duel_keys_update(4);
            duel_keys_update(4 | (k % 2 ? 0x40 : 0x10));
            func_ov002_022a74e0((char *)b);
            unsigned layout = ((unsigned[]){1, 3, 2, 0})[k];
            CHECK(pc_field_layout() == layout && (host_io[0x1001] & 3) == 3);
            u16 *bg = (u16 *)(host_vram + 0x80000 + 0x1d * 2048);
            if (k == 0)
                memcpy(baseline, bg, sizeof baseline);
            else
                for (unsigned i = 0; i < 768; i++)
                    CHECK(bg[i] == baseline[(i + (layout & 2) * 32) % 768]);
        }
    }
    duel_keys_update(0);
    *opts = old;
    gSharedState.unkb84 = field;
    data_ov002_022d1a9c[0] = active;
    data_ov002_022cd73c[1] = local;
    *busy = was;
    *b = saved;
    puts("EUR keys: busy gate, mirrored hands, wrap, 49 fields x 4 layouts OK");
    return 0;
}
