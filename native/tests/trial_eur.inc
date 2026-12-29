#include "links/posture.h"
#include "trial/summon.h"
#include "trial/fusion.h"
int Ov002_GetNormalSummonOrSetMask(int, int);

static int check_summon_trials(void) {
    Ov002Duel *d = &gOv002_Duel;
    PcCommandQueue *q = &gOv002_CommandQueue;
    PcCommandQueue old = *q;
    REQUIRE((uintptr_t)&pc_fusion_work + sizeof pc_fusion_work == (uintptr_t)gOv002_FusionMaterials);
    REQUIRE((uintptr_t)&pc_fusion_work == (uintptr_t)&gOv002_Chain + 0x69c);
    for (int side = 0; side < 2; side++) {
        memset(d, 0, sizeof *d);
        memset(q, 0, sizeof *q);
        unsigned char bytes[202] = {0};
        for (int owner = 0; owner < 2; owner++)
            for (int i = 0; i < 5; i++)
                d->players[owner].slots[i] = (Ov002Slot){.card = {.id = 4007 + i, .player = owner},
                                                         .chain = i,
                                                         .counter = 100 * owner + i,
                                                         .flags = 1234 + i};
        Ov002_AiSaveMonsterRows(bytes + 1, side);
        memset(d, 0, sizeof *d);
        d->players[side].slots[5].serial = 123;
        Ov002_AiRestoreMonsterRows(bytes + 1, side);
        REQUIRE(!bytes[0] && !bytes[201] && d->players[side].slots[5].serial == 123);
        for (int owner = 0; owner < 2; owner++)
            for (int i = 0; i < 5; i++) {
                const Ov002Slot *s = &d->players[owner].slots[i];
                REQUIRE(s->card.player == owner && s->card.id == 4007 + i && s->chain == i &&
                        s->counter == (unsigned)(100 * owner + i) && s->flags == (unsigned)(1234 + i));
            }
        memset(d, 0, sizeof *d);
        d->turnPlayer = side;
        d->phase = 3;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        Ov002Player *p = &d->players[side];
        int mode = -1;
        REQUIRE(Ov002_AiPickMonsterToSummonOrSet(side, &mode) == -1 && mode == -1);
        REQUIRE(Ov002_AiPickSummonForBattle(side, -1) == -1);
        REQUIRE(!Ov002_AiHasDiscardCandidate(side));
        REQUIRE(Ov002_AiFindFallbackTribute(side, 0) == -1);
        Ov002CardStats stats = {0};
        Ov002_AiPredictSummonedStats(side, 4007, 0, NULL, &stats);
        REQUIRE(stats.attack == 3000 && stats.defense == 2500 && !p->slots[0].card.id);
        p->slots[2] = (Ov002Slot){.active = 1, .card = {.id = 4007, .player = side}};
        p->slots[4] = (Ov002Slot){.active = 1, .card = {.id = 4009, .player = side}};
        REQUIRE(Ov002_AiFindWeakestMonster(side, side, -1, 1, 0) == 4);
        REQUIRE(Ov002_AiFindWeakestMonster(side, side, 4, 1, 0) == 2);
        u16 cost = (2 << 8) | side;
        Ov002Player before[2];
        memcpy(before, d->players, sizeof before);
        /* 0227b174 floors the opposing score at 1500. A 1200 attacker
           misses it by 300, above the normal margin of 100. */
        REQUIRE(Ov002_AiChooseSummonPosition(side, 4009, 0, 1, &cost, 0) == 1);
        REQUIRE(!memcmp(before, d->players, sizeof before) && cost == ((2 << 8) | side));
        REQUIRE(Ov002_AiChooseSummonPosition(side, 4007, 0, 0, NULL, 1) == 0);
        REQUIRE(!memcmp(before, d->players, sizeof before));
        Ov002_AiPredictSummonedStats(side, 4009, 1, &cost, &stats);
        REQUIRE(stats.attack == 1200 && stats.defense == 1000 &&
                !memcmp(before, d->players, sizeof before));
        memset(p->slots, 0, sizeof p->slots);
        p->hand[0] = (Ov002CardWord){.id = 4009, .index = 3, .player = side};
        p->handCount = 1;
        d->records[6 + side].id = 4009;
        REQUIRE(Ov002_GetNormalSummonOrSetMask(side, 6 + side) & 0x10);
        REQUIRE(Ov002_AiPickMonsterToSummonOrSet(side, &mode) == 0);
        REQUIRE(mode == 0 || mode == 1);
        REQUIRE(!p->slots[0].card.id && p->hand[0].id == 4009 && p->handCount == 1);
        d->turnCount = 1;
        memcpy(before, d->players, sizeof before);
        REQUIRE(Ov002_AiPickSummonForBattle(side, 1) == -1);
        REQUIRE(Ov002_AiPickSummonForBattle(side, 0) == 0);
        REQUIRE(!memcmp(before, d->players, sizeof before));
        int entries[4];
        for (int i = 0; i < 4; ++i) {
            Ov002CardWord copy = {.player = side, .index = 12 + i};
            d->records[2 * (12 + i) + side].id = i == 3 ? 0x18f9 : 0x18a6 + i;
            memcpy(&entries[i], &copy, sizeof copy);
        }
        REQUIRE(Ov002_CheckFusionMaterialArray(0x19ef, 4, entries));
        REQUIRE(pc_fusion_work.id == 0x19ef && pc_fusion_work.count == 4);
        d->records[30 + side].id = 4007;
        REQUIRE(!Ov002_CheckFusionMaterialArray(0x19ef, 4, entries));
        p->deckCount = 1;
        p->deck[0] = p->hand[0];
        memset(q, 0, sizeof *q);
        Ov002_QueueSendDeckTop(side, 3, 0, 1);
        REQUIRE(q->count && q->entries[0].number == (0x56 | (side << 15)) && q->entries[0].kind == 1 &&
                q->entries[0].id == 1);
        Ov002Node node = {.kind = 2, .pair = 0x1598};
        REQUIRE(Ov002_IsReaperTargetingNode(&node, NULL));
        node.pair = 0;
        REQUIRE(!Ov002_IsReaperTargetingNode(&node, NULL));
        p->slots[0] = (Ov002Slot){.card = {.id = 0x1596, .player = side}, .active = 1, .chain = 4};
        d->nodes[4] = (Ov002Node){.kind = 2, .pair = 0x1598};
        d->flags = 1;
        d->battleStep = 8;
        REQUIRE(!Ov002_RecheckReaperDestruction());
        d->battleStep = 9;
        REQUIRE(Ov002_RecheckReaperDestruction() == 1);
    }
    *q = old;
    puts("EUR AI summons, tributes, both monster rows, deck limits and effect nodes OK");
    return 0;
}
