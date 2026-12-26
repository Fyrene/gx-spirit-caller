#include "duel_video.h"
#include "controls.h"
#include "mesh.h"
#include "raster.h"
#include "scanout.h"
typedef struct {
    unsigned count[2], hash;
} FaceStats;
static int record_face(void *arg, const PcFace *f) {
    FaceStats *stats = arg;
    if (f->count != 3 && f->count != 4)
        return 0;
    stats->count[f->count - 3]++;
    for (unsigned i = 0; i < f->count; i++)
        for (int j = 0; j < 4; j++)
            stats->hash = (stats->hash ^ (unsigned)f->vertex[i].clip[j]) * 16777619u;
    return 1;
}
#include "duel_host.h"
extern int data_ov002_022ce950[];
extern int Card_GetAttack(int), Card_GetDefence(int);
#include "defeat.inc"
#include "map_result.inc"
#include "recruit.inc"
#include "janken_route.inc"
#include "continue.inc"

extern int check_save_script(const char *file);
extern int replay_room(const char *file, const char *keys);
extern int replay_map(const char *keys);
/* Recorded handoff from RPS, outside the game. Only button pulses after
 * startup. No command, AI response, seed correction or board edit. */
static int check_duel_entry(const char *path) {
    CHECK(pc_read_handoff(path));
    if (getenv("GX_EXPECT_SETUP")) {
        FILE *reference = fopen(getenv("GX_EXPECT_SETUP"), "rb");
        unsigned char expected[556];
        CHECK(reference && fread(expected, sizeof expected, 1, reference) == 1 && !fclose(reference));
        CHECK(!memcmp(expected, (unsigned char *)&gSharedState + offsetof(SharedState, random), sizeof expected));
        CHECK(gSharedState.opponentLevel == 3 && gSharedState.deckNameLanguages[1] == 3);
        CHECK(!strcmp(gSharedState.deckNames[1], "Bug Bug 64"));
        puts("ROM deck, level, name and 556-byte opening state matched");
    }
    const char *defeat = getenv("GX_TEST_DEFEAT");
    const char *match = getenv("GX_MAP_RESULT");
    if (match) {
        CHECK(!defeat && getenv("GX_FLIP_KEYS") && getenv("GX_AFTER_DICE") &&
              getenv("GX_CONTINUE_KEYS") && getenv("GX_MAP_KEYS"));
        fail_voice = 1;
    }
    int held = defeat && !strcmp(defeat,"hold");
    if (defeat && !held)
        fail_voice = 1;
    const char *room = getenv("GX_ROOM_SAVE");
    CHECK(pc_begin_duel(observer()));
    if (room && !match) {
        CHECK(!replay_room(room, getenv("GX_ROOM_KEYS")));
        CHECK(pc_end_duel());
        CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
        return 0;
    }
    if (getenv("GX_TEST_SAVE_SCRIPT"))
        return check_save_script(getenv("GX_TEST_SAVE_SCRIPT"));
    if (getenv("GX_MAP_KEYS"))
        CHECK(!replay_map(getenv("GX_MAP_KEYS")));
    const int request = getenv("GX_TEST_JANKEN") != NULL;
    const int attacker = request ? 5019 : 4915, defender = request ? 4568 : 4060;
    if (request) {
        CHECK(!play_janken());
        CHECK(gSharedState.firstPlayer == 0 && gSharedState.random == 43557);
        if (getenv("GX_EXPECT_REQUEST")) {
            FILE *reference = fopen(getenv("GX_EXPECT_REQUEST"), "rb");
            unsigned char expected[556];
            CHECK(reference && fread(expected, sizeof expected, 1, reference) == 1 && !fclose(reference));
            CHECK(!memcmp(expected, (unsigned char *)&gSharedState + offsetof(SharedState, random), sizeof expected));
        }
    }
    CHECK(gSharedState.duelStep == 3);
    CHECK(data_02194340.users == 2 && data_ov002_022ce950[514] == 3);
    Ov002Duel *duel = &data_ov002_022cf16c;
    CHECK(((uintptr_t)duel & 7) == 0);
    enum { accept = 1, back = 2, right = 16, left = 32 };
    static const struct {
        int tick, buttons;
    } inputs[] = {{350, accept}, {480, left},    {500, left},    {520, accept},  {570, accept},
                  {820, back},   {865, right},   {900, accept},  {2000, accept}, {2140, back},
                  {2190, right}, {2240, accept}, {2440, accept}, {2490, accept}, {2600, accept}};
    int delay = getenv("GX_DELAY_DRAW") ? 17 : 0;
    size_t next = 0;
    int draw = 0, summoned = 0, ai = 0, returned = 0, target = 0, hit = 0, resolved = 0;
    FaceStats stats = {0};
    extern unsigned char host_vram[], host_tex_palette[];
    PcTextureMemory memory = {host_vram, host_tex_palette, 0x40000, 65536};
    unsigned formats = 0, hash = 2166136261u;
    size_t samples = 0;
    for (int i = 1; i <= 3200; i++) {
        unsigned keys = 0;
        if (next < sizeof inputs / sizeof inputs[0] && i == inputs[next].tick + delay)
            keys = inputs[next++].buttons;
        CHECK(!pc_duel_step(keys, 0, 0, 0));
        CHECK(!trace_board(duel, i));
        if (getenv("GX_TEST_JANKEN") && (keys || i % 100 == 0)) {
            Ov002Player *p = duel->players;
            fprintf(stderr, "t %d k%u turn%u phase%u selection %d/%d action %d id%d hand", i, keys,
                    duel->turnCount, duel->phase, duel->selectionKind, duel->selectionActive,
                    duel->selectedAction, duel->selectedId);
            for (unsigned j = 0; j < p->handCount; ++j)
                fprintf(stderr, " %u", p->hand[j].id);
            fprintf(stderr, " slots %u/%u grave %u/%u\n", p->slots[2].card.id,
                    p[1].slots[2].card.id, p->graveCount, p[1].graveCount);
        }
        CHECK(pc_geometry_front());
        const PcGeometryFrame *front = pc_geometry_front();
        size_t bad;
        if (!pc_mesh(front, record_face, &stats, &bad)) {
            fprintf(stderr, "mesh tick %d word %zu op %x\n", i, bad,
                    bad < front->length ? front->words[bad] : 0);
            return 1;
        }
        int snapshot = i == 500 || i == 800 || i == 1500 || i == 2400 || i == 2715 || i == 2800;
        if (snapshot || getenv("GX_ALL_3D")) {
            static PcSurface surface;
            static PcScreen sub;
            if (!pc_present_duel(&surface, &sub, &bad)) {
                fprintf(stderr, "raster tick %d word %zu\n", i, bad);
                return 1;
            }
            unsigned pixels = 0, sum = 2166136261u;
            FILE *file = NULL;
            if (snapshot && getenv("GX_DUMP_3D")) {
                char name[48];
                snprintf(name, sizeof name, "duel-3d-%04d.ppm", i);
                file = fopen(name, "wb");
                CHECK(file && fprintf(file, "P6\n256 192\n255\n") > 0);
            }
            for (int y = 0; y < 192; y++)
                for (int x = 0; x < 256; x++) {
                    PcTexel c = surface.pixel[y][x];
                    if (c.alpha)
                        pixels++;
                    sum = (sum ^ (c.rgb555 | ((unsigned)c.alpha << 16))) * 16777619u;
                    if (file)
                        for (int channel = 0; channel < 3; channel++) {
                            unsigned v = (c.rgb555 >> (channel * 5)) & 31;
                            CHECK(fputc(v * 255 / 31, file) != EOF);
                        }
                }
            CHECK(!file || !fclose(file));
            printf("3D %d nonzero alpha %u checksum %08x\n", i, pixels, sum);
            sum = 2166136261u;
            file = NULL;
            if (snapshot && getenv("GX_DUMP_3D")) {
                char name[48];
                snprintf(name, sizeof name, "duel-sub-%04d.ppm", i);
                file = fopen(name, "wb");
                CHECK(file && fprintf(file, "P6\n256 192\n255\n") > 0);
            }
            for (int y = 0; y < 192; y++)
                for (int x = 0; x < 256; x++) {
                    unsigned c = sub.pixel[y][x];
                    sum = (sum ^ c) * 16777619u;
                    if (file)
                        for (int j = 0; j < 3; j++)
                            CHECK(fputc(((c >> (5 * j)) & 31) * 255 / 31, file) != EOF);
                }
            CHECK(!file || !fclose(file));
            printf("2D %d checksum %08x\n", i, sum);
        }

        for (size_t batch = 0; batch < front->count; batch++) {
            const PcGeometryBatch *b = &front->batches[batch];
            unsigned fmt = (b->texture >> 26) & 7;
            if (!fmt)
                continue;
            formats |= 1u << fmt;
            int w = 8 << ((b->texture >> 20) & 7), h = 8 << ((b->texture >> 23) & 7);
            for (int j = 0; j < 3; j++) {
                int s = j == 0 ? 0 : j == 1 ? w / 2 : w - 1;
                int t = j == 0 ? 0 : j == 1 ? h / 2 : h - 1;
                PcTexel texel;
                CHECK(pc_texel(memory, b->texture, b->palette, s, t, &texel));
                hash ^= texel.rgb555 | ((unsigned)texel.alpha << 16);
                hash *= 16777619u;
                samples++;
            }
        }
        int monster = duel->players[0].slots[2].card.id;
        int foe = duel->players[1].slots[2].card.id;
        if (i >= 300 && i < 350 + delay)
            CHECK(duel->players[0].handCount == 5);
        if (!draw && duel->players[0].handCount == 6)
            draw = i;
        if (draw && !summoned && monster == attacker && duel->phase == 2)
            summoned = i;
        if (summoned && !ai && duel->turnCount == 1 && duel->turnPlayer == 1 && foe == defender)
            ai = i;
        if (ai && !returned && duel->turnCount == 2 && !duel->turnPlayer && !duel->phase)
            returned = i;
        if (returned && !target && duel->phase == 3 && duel->selectionKind == 7 &&
            duel->selectionActive)
            target = i;
        if (target && !hit && duel->selectedAction == 11 && duel->battleStep == 7)
            hit = i;
        if (hit && !resolved && duel->battleStep == 1 && duel->selectionKind == 3 &&
            duel->selectionActive)
            resolved = i;
        CHECK(pc_finish_tick());
    }
    printf("triangles %u quads %u clip %08x\n", stats.count[0], stats.count[1], stats.hash);
    CHECK(stats.count[0] && stats.count[1]);
    printf("texture probes %zu formats %x hash %08x\n", samples, formats, hash);
    CHECK(formats == 0x76);
    printf("delay %d draw %d summon %d AI %d return %d target %d damage step %d resumed %d\n", delay,
           draw, summoned, ai, returned, target, hit, resolved);
    printf("%d base ATK %d vs %d base DEF %d, LP %d/%d\n", attacker, Card_GetAttack(attacker),
           defender, Card_GetDefence(defender), duel->players[0].lifePoints, duel->players[1].lifePoints);
    CHECK(next == sizeof inputs / sizeof inputs[0] && draw == 354 + delay && resolved > hit &&
          hit > 2600 + delay);
    if (request) {
        CHECK(duel->players[0].slots[2].card.id == 5019 && !duel->players[1].slots[2].card.id);
        CHECK(duel->players[0].graveCount == 5 && duel->players[1].graveCount == 1);
        CHECK(duel->players[1].grave[0].id == 4568);
    } else {
        CHECK(duel->players[0].slots[2].card.id == 4915 && duel->players[1].slots[2].card.id == 4060);
    }
    CHECK(duel->players[0].lifePoints == 8000 && duel->players[1].lifePoints == 8000);
    if (defeat || getenv("GX_TEST_RECRUIT"))
        CHECK(!check_recruit(duel, delay));
    if (getenv("GX_CONTINUE_KEYS")) {
        CHECK(request && !defeat && !getenv("GX_TEST_RECRUIT"));
        CHECK(!continue_campaign(duel, getenv("GX_CONTINUE_KEYS")));
        if (match)
            CHECK(!play_map_result(duel, match));
    }
    if (match) {
        trace_return();
        CHECK(pc_resume_campaign() && !pc_result_ready());
        CHECK(pc_scene_mode() == 4 && pc_current_scene() == Ov011_RunMapScene);
        CHECK(!gSharedState.step && gSharedState.result == 1 && gSharedState.choice == 2);
        trace_return();
    }
    if (!match)
        CHECK(pc_end_duel());
    if ((defeat && !held) || match) {
        extern char *GetSystemWork(void);
        extern int pc_commit_duel_result(void);
        const unsigned char *system = (const unsigned char *)GetSystemWork();
        CHECK(gSharedState.duelStep == 0 && gSharedState.duelResult == 2);
        CHECK(gSharedState.random == (u16)gSharedState.frame);
        CHECK(((read32(system + 0x8d0) >> 12) & 15) == 1);
        if (gSharedState.unkbbc[1]) {
            CHECK(gSharedState.unkbbc[1] == 69 && ((read32(system + 0x8d0) >> 4) & 255) == 69);
            CHECK(system[64 * 24 + 0x15] == 1);
            CHECK(((read32(system + 64 * 24 + 0x10) >> 4) & 255) == 1);
        }
        CHECK(!pc_commit_duel_result());
        puts("Main scene recorded defeat once and reset the local duel step");
    }
    if (match) {
        static PcSurface main_screen;
        static PcScreen sub_screen;
        const char *path = getenv("GX_RETURN_SCREENS");
        FILE *images = path ? fopen(path, "wb") : NULL;
        CHECK(!path || images);
        size_t handoff_word = 0;
        CHECK(pc_present_duel(&main_screen, &sub_screen, &handoff_word));
        CHECK(pc_finish_tick());
        for (int tick = 0; tick < 120; ++tick) {
            size_t bad = 0;
            CHECK(pc_scene_mode() == 4 && gSharedState.step == (tick < 2 ? tick : 2));
            if (tick < 3 || tick == 119)
                trace_return();
            if (tick < 3 || tick == 119)
                fprintf(stderr, "resume %d mode %d step %d frame %d\n", tick, pc_scene_mode(),
                        gSharedState.step, gSharedState.frame);
            CHECK(!pc_duel_step(0, 0, 0, 0));
            if (images) {
                CHECK(gSharedState.frame == 90155 + tick);
                CHECK(fwrite(pc_visible_display(), sizeof(PcDisplay), 1, images) == 1);
            }
            CHECK(pc_present_duel(&main_screen, &sub_screen, &bad));
            CHECK(pc_finish_tick());
        }
        CHECK(!images || !fclose(images));
        if (room)
            CHECK(!replay_room(room, getenv("GX_ROOM_KEYS")));
        CHECK(pc_end_duel());
    }
    CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
    if (getenv("GX_EXPECT_STACK")) {
        /* Unwind the two captured modes only after the live board was released. */
        if (!match)
            CHECK(Scene_Pop() == 4 && gSharedState.result == 1 && gSharedState.choice == 2);
        if (!room)
            CHECK(Scene_Pop() == 6 && gSharedState.result == 1 && gSharedState.choice == 2);
        CHECK(Scene_Pop() == -1);
    }
    return 0;
}
