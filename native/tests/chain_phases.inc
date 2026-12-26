#include "links/dispatch.h"

/* Enter via the actual table. Exercise early exits as well as requests. */
static int check_phase(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    int side = t->side;
    int controller = data_ov002_022cd744[side];
    data_ov002_022cd744[side] = 1;
    const PcEffect *e = func_ov002_02257464(t);
    REQUIRE(e);
    int choice = 0;
    switch (t->id) {
    case 0x10f8: REQUIRE(e->choose == Choose_Ov002_ChooseMooyanCurry); choice = 1; break;
    case 0x19fe: REQUIRE(e->start == Start_Ov002_StartDandylion); break;
    case 0x159b: REQUIRE(e->start == Start_Ov002_StartDarkRoomOfNightmare); break;
    case 0x1300: REQUIRE(e->start == Start_Ov002_StartHornOfHeaven); break;
    case 0x1282: REQUIRE(e->start == Start_Ov002_StartJigenBakudan); break;
    case 0x147f: REQUIRE(e->start == Start_Ov002_StartJowgenTheSpiritualist); break;
    case 0x175a: REQUIRE(e->start == Start_Ov002_StartMystikWok); break;
    case 0x12a1: REQUIRE(e->start == Start_Ov002_StartParasiteParacide); break;
    case 0x10ac: REQUIRE(e->start == Start_Ov002_StartTheLittleSwordsmanOfAile); break;
    case 0x1766: REQUIRE(e->start == Start_Ov002_StartWallOfRevealingLight); break;
    case 0x0fe0: REQUIRE(e->start == Start_func_ov002_021f4cd4); break;
    case 0x1119: REQUIRE(e->start == Start_func_ov002_021f4e70); break;
    case 0x1174: REQUIRE(e->start == Start_func_ov002_021f4ed0); break;
    case 0x1190: REQUIRE(e->start == Start_func_ov002_021f5090); break;
    case 0x11a6: REQUIRE(e->start == Start_func_ov002_021f5180); break;
    case 0x1227: REQUIRE(e->start == Start_func_ov002_021f51dc); break;
    case 0x12d2: REQUIRE(e->start == Start_func_ov002_021f609c); break;
    case 0x1446: REQUIRE(e->start == Start_func_ov002_021f664c); break;
    case 0x1449: REQUIRE(e->start == Start_func_ov002_021f6704); break;
    case 0x1386: REQUIRE(e->start == Start_func_ov002_021f6754); break;
    case 0x144f: REQUIRE(e->start == Start_func_ov002_021f67d0); break;
    case 0x1527: REQUIRE(e->start == Start_func_ov002_021f77e4); break;
    case 0x128e: REQUIRE(e->start == Start_func_ov002_021f8214); break;
    case 0x158a: REQUIRE(e->start == Start_func_ov002_021f84ec); break;
    case 0x16be: REQUIRE(e->start == Start_func_ov002_021f85c4); break;
    case 0x186a: REQUIRE(e->start == Start_func_ov002_021f9dac); break;
    case 0x1415: REQUIRE(e->choose == Choose_func_ov002_02241fec); choice = 1; break;
    case 0x169d: REQUIRE(e->choose == Choose_func_ov002_02241a14); choice = 1; break;
    case 0x197d: REQUIRE(e->choose == Choose_func_ov002_022437b4); choice = 1; break;
    case 0x198b: REQUIRE(e->choose == Choose_func_ov002_022449e4); choice = 1; break;
    default: return 1;
    }
    int expected = 1;
    switch (t->id) {
    case 0x1227: case 0x1415: expected = -1; break;
    case 0x10f8: case 0x175a: case 0x1766: case 0x1446:
    case 0x186a: case 0x169d: expected = 0; break;
    }
    if (t->id == 0x1449) t->kind = 2;
    if (t->id == 0x0fe0 || t->id == 0x158a) {
        d->players[side].handCount = 1;
        d->players[side].hand[0] = (Ov002CardWord){.id=t->id,.player=side,.index=3};
    }
    if (t->id == 0x198b) {
        REQUIRE(pc_chain_dispatch(t, prev, choice) == 1);
        REQUIRE(q->count == 1 && q->entries[0].number == 10 && q->entries[0].kind == 30);
        *q = (PcCommandQueue){.active = 1};
        d->players[1 - side].slots[2].card = (Ov002CardWord){.id=5019,.player=1-side,.index=3};
    }
    int result = pc_chain_dispatch(t, prev, choice);
    if (result != expected) fprintf(stderr, "phase %04x got %d expected %d\n", t->id, result, expected);
    REQUIRE(result == expected);
    switch (t->id) {
    case 0x1174:
        /* Mode 2 always queues activation, even without a live slot. */
        REQUIRE(t->mode == 2 && q->count);
        break;
    case 0x10f8:
        REQUIRE(events->second_result == 1 && d->dialogResult == 0);
        REQUIRE(!pc_chain_dispatch(t, prev, choice));
        REQUIRE(t->target_base == 1 && t->target_slots[0] == side);
        REQUIRE(d->requestPlayer == 1 - side && d->requestValues[0] == t->id);
        REQUIRE(pc_chain_dispatch(t, prev, choice) == 1);
        break;
    case 0x0fe0: case 0x158a:
        REQUIRE(q->count);
        break;
    case 0x10ac: case 0x1386: case 0x11a6: case 0x175a: case 0x1300:
        REQUIRE(d->requestActive && d->requestPlayer == side && d->requestKind == 9);
        REQUIRE(d->requestValues[1] == (t->id == 0x1386 ? 2 : t->id == 0x175a ? 0 : 1));
        if (t->id == 0x10ac) REQUIRE(d->requestValues[0] == (side | 0x200));
        break;
    case 0x147f:
        REQUIRE(d->requestKind == 3 && d->requestPlayer == side && d->requestValues[1] == 1);
        break;
    case 0x1446:
        REQUIRE(events->first_result == 1);
        REQUIRE(!pc_chain_dispatch(t, prev, choice) && events->first_result == 2);
        REQUIRE(pc_chain_dispatch(t, prev, choice) == 1);
        break;
    case 0x198b:
        REQUIRE(q->count == 3);
        REQUIRE(q->entries[0].number == (0x35 | ((1 - side) << 15)) && q->entries[0].id == 1);
        REQUIRE(q->entries[1].number == 10 && q->entries[1].kind == 30);
        REQUIRE(q->entries[2].number == q->entries[0].number && !q->entries[2].id);
        break;
    case 0x159b: case 0x1119: case 0x1527: REQUIRE(q->count); break;
    case 0x197d: REQUIRE(!d->requestActive); break;
    }
    data_ov002_022cd744[side] = controller;
    return 0;
}

static int check_phase_cost(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    int side = t->side, other = 1 - side;
    PcCommandQueue *q = &data_ov002_022ce950;
    int controller = data_ov002_022cd744[side];
    data_ov002_022cd744[side] = 1;
    const PcEffect *e = func_ov002_02257464(t);
    REQUIRE(e);
    int choice = 0;
    switch (t->id) {
    case 0x10d6: REQUIRE(e->start == Start_Ov002_StartAxeOfDespair); break;
    case 0x12de: REQUIRE(e->start == Start_Ov002_StartDarkMagicCurtain); break;
    case 0x16f8: REQUIRE(e->start == Start_Ov002_StartDarkMagicianOfChaos); break;
    case 0x18ec: REQUIRE(e->start == Start_Ov002_StartForestGuardGreenBaboon); break;
    case 0x1626: REQUIRE(e->start == Start_Ov002_StartGatherYourMind); break;
    case 0x1571: REQUIRE(e->start == Start_Ov002_StartHelpoemer); break;
    case 0x13a7: REQUIRE(e->start == Start_Ov002_StartInjectionFairyLily); break;
    case 0x1a8d: REQUIRE(e->start == Start_Ov002_StartMiracleJurassicEgg); break;
    case 0x0fb6: REQUIRE(e->start == Start_func_ov002_021f4a4c); break;
    case 0x10df: REQUIRE(e->start == Start_func_ov002_021f4df4); break;
    case 0x1181: REQUIRE(e->start == Start_func_ov002_021f5058); break;
    case 0x1503: REQUIRE(e->start == Start_func_ov002_021f7798); break;
    case 0x18e0: REQUIRE(e->start == Start_func_ov002_021fa77c); break;
    case 0x1a6d: REQUIRE(e->start == Start_func_ov002_021fbba8); break;
    case 0x1af4: REQUIRE(e->start == Start_func_ov002_021fbe90); break;
    case 0x10f9: REQUIRE(e->choose == Choose_func_ov002_0223fd10); choice = 1; break;
    case 0x1119: REQUIRE(e->choose == Choose_func_ov002_0223fd54); choice = 1; break;
    case 0x1954: REQUIRE(e->choose == Choose_func_ov002_022447d4); choice = 1; break;
    case 0x1b2c: REQUIRE(e->choose == Choose_func_ov002_02244fc4); choice = 1; break;
    case 0x198e: REQUIRE(e->choose == Choose_Ov002_ChooseInfernoRecklessSummon); choice = 1; break;
    case 0x153d: REQUIRE(e->choose == Choose_Ov002_ChoosePyramidEnergy); choice = 1; break;
    case 0x16cd: REQUIRE(e->start == Start_Ov002_StartHeartOfTheUnderdog); break;
    case 0x18c5: REQUIRE(e->start == Start_Ov002_StartKingOfTheSkullServants); break;
    case 0x14dd: REQUIRE(e->start == Start_func_ov002_021f72e0); break;
    case 0x156d: REQUIRE(e->start == Start_func_ov002_021f7fe0); break;
    case 0x16cb: REQUIRE(e->start == Start_func_ov002_021f8760); break;
    case 0x183e: REQUIRE(e->start == Start_func_ov002_021f9bd0); break;
    case 0x1a1c: REQUIRE(e->start == Start_func_ov002_021fb21c); break;
    case 0x124f: REQUIRE(e->choose == Choose_func_ov002_022409ec); choice = 1; break;
    case 0x15c6: REQUIRE(e->choose == Choose_func_ov002_02243290); choice = 1; break;
    default: return 1;
    }
    int expected = 1;
    switch (t->id) {
    case 0x10d6: case 0x16f8: case 0x18ec: case 0x10df:
    case 0x18e0: case 0x16cd: case 0x18c5: case 0x156d: case 0x16cb:
        expected = -1;
        break;
    case 0x1181:
    case 0x153d: case 0x183e: case 0x1a1c: expected = 0; break;
    case 0x1503: t->kind = 5; break;
    case 0x1a6d: t->value = 1; break;
    case 0x12de: case 0x1af4: case 0x13a7: d->players[side].lifePoints = 7001; break;
    }
    if (t->id == 0x183e) {
        prev->id = 0x14e0;
        prev->target_slots[2] = 0x4711;
    }
    if (choice) {
        t->value = (other << 9) | (2 << 10);
        for (unsigned p = 0; p < 2; ++p) {
            d->players[p].slots[2].card = (Ov002CardWord){.id=5019,.index=3,.player=p};
            d->records[6+p].count = 2;
        }
    }
    int result = pc_chain_dispatch(t, prev, choice);
    if (result != expected) fprintf(stderr, "phase %04x got %d expected %d\n", t->id, result, expected);
    REQUIRE(result == expected);
    switch (t->id) {
    case 0x1181:
        /* No activation predicate. Ask for the AI decision before activation. */
        REQUIRE(data_ov002_022ce288.first_result == 1 && d->dialogResult == 1);
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1 && q->count);
        break;
    case 0x12de: case 0x1af4: case 0x13a7: {
        REQUIRE(q->count == 2);
        PcCommand cost = q->entries[1];
        REQUIRE(cost.number == (0x25 | (side << 15)) && cost.id == 2);
        REQUIRE(cost.kind == (t->id == 0x12de ? 3500 : t->id == 0x13a7 ? 2000 : 1000));
        break;
    }
    case 0x183e:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(t->target_slots[2] == 0x4711 && pc_chain_dispatch(t, prev, 0) == 1);
        break;
    case 0x153d:
        REQUIRE(pc_chain_dispatch(t, prev, 1) == 1);
        REQUIRE(t->target_base == 1 && t->target_slots[0] == 1);
        break;
    case 0x10f9: REQUIRE(t->target_base == 1 && t->target_slots[0] == side); break;
    case 0x1119: case 0x1954: case 0x1b2c: case 0x198e: case 0x124f: case 0x15c6: {
        int position;
        int target = t->id == 0x1119 ? side : other;
        REQUIRE(t->target_base == 1 && Ov002_IsTargetStillThere(t, 0, &position));
        REQUIRE(position == (target | 0x200));
        int queued = t->id == 0x1119 || t->id == 0x1b2c || t->id == 0x124f;
        REQUIRE(t->target_count == queued && q->count == (unsigned)queued);
        break;
    }
    case 0x1626: case 0x1571: case 0x0fb6:
        REQUIRE(q->count && q->entries[0].number == (0x36 | (side << 15)));
        REQUIRE(q->entries[0].id == t->id);
        break;
    case 0x1a1c:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(t->target_slots[2] == 1 && pc_chain_dispatch(t, prev, 0) == 1);
        break;
    }
    data_ov002_022cd744[side] = controller;
    return 0;
}
