#include "links/dispatch.h"

/* Enter via the actual table. Exercise early exits as well as requests. */
static int check_phase(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &gOv002_Duel;
    LegacyEvents *events = &gOv002_Chain;
    PcCommandQueue *q = &gOv002_CommandQueue;
    int side = t->side;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 1;
    const PcEffect *e = Ov002_FindEffectRecord(t);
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
    case 0x0fe0: REQUIRE(e->start == Start_Ov002_StartDiscardSelfFromHand); break;
    case 0x1119: REQUIRE(e->start == Start_Ov002_StartMarkOnceWhileFaceUp); break;
    case 0x1174: REQUIRE(e->start == Start_Ov002_StartCheckSourceAndQueueActivation); break;
    case 0x1190: REQUIRE(e->start == Start_Ov002_StartOptionalPay2000); break;
    case 0x11a6: REQUIRE(e->start == Start_Ov002_StartChooseOneTribute); break;
    case 0x1227: REQUIRE(e->start == Start_Ov002_StartRequireSameFaceUpCard); break;
    case 0x12d2: REQUIRE(e->start == Start_Ov002_StartAddPlayerEffectForCopy); break;
    case 0x1446: REQUIRE(e->start == Start_Ov002_StartDiscardHandUnlessCostSkipped); break;
    case 0x1449: REQUIRE(e->start == Start_Ov002_StartTributeSelfOrClearEffect); break;
    case 0x1386: REQUIRE(e->start == Start_Ov002_StartChooseTwoTributes); break;
    case 0x144f: REQUIRE(e->start == Start_Ov002_StartChooseTwoRandomHandCards); break;
    case 0x1527: REQUIRE(e->start == Start_Ov002_StartMarkSelfSetThisTurn); break;
    case 0x128e: REQUIRE(e->start == Start_Ov002_StartSpendOwnSpellCounters); break;
    case 0x158a: REQUIRE(e->start == Start_Ov002_StartSendSelfFromHand); break;
    case 0x16be: REQUIRE(e->start == Start_Ov002_StartMarkCopy16BE); break;
    case 0x186a: REQUIRE(e->start == Start_Ov002_StartChooseSpellCounterAmount); break;
    case 0x1415: REQUIRE(e->choose == Choose_Ov002_ChooseLinkedCopyFromEffect); choice = 1; break;
    case 0x169d: REQUIRE(e->choose == Choose_Ov002_ChooseDeclaredCardName); choice = 1; break;
    case 0x197d: REQUIRE(e->choose == Choose_Ov002_ChooseAttribute); choice = 1; break;
    case 0x198b: REQUIRE(e->choose == Choose_Ov002_RevealFaceDownDefender); choice = 1; break;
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
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_cost(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side, other = 1 - side;
    PcCommandQueue *q = &gOv002_CommandQueue;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 1;
    const PcEffect *e = Ov002_FindEffectRecord(t);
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
    case 0x0fb6: REQUIRE(e->start == Start_Ov002_StartMarkOncePerTurn); break;
    case 0x10df: REQUIRE(e->start == Start_Ov002_StartOptionalLifePointCost); break;
    case 0x1181: REQUIRE(e->start == Start_Ov002_StartOptionalGraveReturnWithMark); break;
    case 0x1503: REQUIRE(e->start == Start_Ov002_StartSpiritReturnOrEffect); break;
    case 0x18e0: REQUIRE(e->start == Start_Ov002_StartOptionalRemoveGraveSelection); break;
    case 0x1a6d: REQUIRE(e->start == Start_Ov002_StartNeosFusionReturn); break;
    case 0x1af4: REQUIRE(e->start == Start_Ov002_StartMarkUseAndPayLifePoints); break;
    case 0x10f9: REQUIRE(e->choose == Choose_Ov002_ChooseOwnPlayer); choice = 1; break;
    case 0x1119: REQUIRE(e->choose == Choose_Ov002_ChooseAttackingSlot); choice = 1; break;
    case 0x1954: REQUIRE(e->choose == Choose_Ov002_ChooseStoreDefenderCopy); choice = 1; break;
    case 0x1b2c: REQUIRE(e->choose == Choose_Ov002_ChooseDefendingSlot); choice = 1; break;
    case 0x198e: REQUIRE(e->choose == Choose_Ov002_ChooseInfernoRecklessSummon); choice = 1; break;
    case 0x153d: REQUIRE(e->choose == Choose_Ov002_ChoosePyramidEnergy); choice = 1; break;
    case 0x16cd: REQUIRE(e->start == Start_Ov002_StartHeartOfTheUnderdog); break;
    case 0x18c5: REQUIRE(e->start == Start_Ov002_StartKingOfTheSkullServants); break;
    case 0x14dd: REQUIRE(e->start == Start_Ov002_StartRequireSpecialSummon); break;
    case 0x156d: REQUIRE(e->start == Start_Ov002_StartRequireSummonFromList); break;
    case 0x16cb: REQUIRE(e->start == Start_Ov002_StartOptionalExtraAttack); break;
    case 0x183e: REQUIRE(e->start == Start_Ov002_StartSerialSpell); break;
    case 0x1a1c: REQUIRE(e->start == Start_Ov002_StartMarkSelfDestroyOrSummon); break;
    case 0x124f: REQUIRE(e->choose == Choose_Ov002_ChooseSummonEventSlot); choice = 1; break;
    case 0x15c6: REQUIRE(e->choose == Choose_Ov002_ChooseStoreEventSlotCopy); choice = 1; break;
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
        REQUIRE(gOv002_Chain.first_result == 1 && d->dialogResult == 1);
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
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_list(PcTrigger *t, PcTrigger *prev, unsigned test) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side, other = 1 - side;
    PcCommandQueue *q = &gOv002_CommandQueue;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = test != 16;
    const PcEffect *e = Ov002_FindEffectRecord(t);
    REQUIRE(e);
    int choice = 0;
    switch (test) {
    case 0: REQUIRE(e->start == Start_Ov002_StartCursedSealOfTheForbiddenSpell); break;
    case 1: REQUIRE(e->start == Start_Ov002_StartMausoleumOfTheEmperor); break;
    case 2: REQUIRE(e->start == Start_Ov002_StartReturnOfTheDoomed); break;
    case 3: REQUIRE(e->start == Start_Ov002_StartSpellReproduction); break;
    case 4: REQUIRE(e->start == Start_Ov002_StartTypeZeroMagicCrusher); break;
    case 5: REQUIRE(e->start == Start_Ov002_StartDiscardCost); break;
    case 6: REQUIRE(e->start == Start_Ov002_StartTributeSelf); break;
    case 7: REQUIRE(e->start == Start_Ov002_StartRemoveThreeFromDeckTop); break;
    case 8: REQUIRE(e->start == Start_Ov002_StartSendHandCost); break;
    case 9: REQUIRE(e->start == Start_Ov002_StartMarkUseAndDiscardSpell); break;
    case 10: REQUIRE(e->start == Start_Ov002_StartSendSarcophagusSet); break;
    case 11: REQUIRE(e->start == Start_Ov002_StartOptionalLevelUp); break;
    case 12: REQUIRE(e->start == Start_Ov002_StartRemoveChosenGraveCards); break;
    case 13: REQUIRE(e->start == Start_Ov002_StartMarkUseAndSpendOneCounter); break;
    case 14: REQUIRE(e->choose == Choose_Ov002_ChooseAbyssalDesignator); choice = 1; break;
    case 15: REQUIRE(e->choose == Choose_Ov002_ChooseBookOfLife); choice = 1; break;
    case 16: REQUIRE(e->choose == Choose_Ov002_ChooseSeismicShockwave); choice = 1; break;
    case 17: REQUIRE(e->choose == Choose_Ov002_ChooseListTarget); choice = 1; break;
    case 18: REQUIRE(e->choose == Choose_Ov002_ChooseMonsterType); choice = 1; break;
    case 19: REQUIRE(e->choose == Choose_Ov002_ChooseThreeNamedGraveCopies); choice = 1; break;
    case 20: REQUIRE(e->choose == Choose_Ov002_ChooseGraveTargetByOtherPlayer); choice = 1; break;
    case 21: REQUIRE(e->choose == Choose_Ov002_ChooseRecordedCopyInGrave); choice = 1; break;
    case 22: REQUIRE(e->choose == Choose_Ov002_ChooseOpponentPicksOwnGraveOnEventFive); choice = 1; break;
    case 23: REQUIRE(e->start == Start_Ov002_StartSelectAndTributeMonster); break;
    case 24: REQUIRE(e->choose == Choose_Ov002_ChooseFlint); choice = 1; break;
    case 25: REQUIRE(e->choose == Choose_Ov002_ChoosePitchBlackPowerStone); choice = 1; break;
    case 26: REQUIRE(e->choose == Choose_Ov002_ChooseFieldTargetIfSourcePresent); choice = 1; break;
    case 27: REQUIRE(e->choose == Choose_Ov002_ChooseFieldTargetForOptionOne); choice = 1; break;
    case 28: REQUIRE(e->choose == Choose_Ov002_ChooseFieldTargetForOptionTwo); choice = 1; break;
    case 29: REQUIRE(e->choose == Choose_Ov002_ChooseSpiritFieldTarget); choice = 1; break;
    default: return 1;
    }
    int expected = 1;
    switch (test) {
    case 11: case 15: case 17: case 20: case 24: expected = -1; break;
    case 4: case 12: case 14: case 16: case 18: expected = 0; break;
    case 19: {
        static const u16 ids[] = {0x1288, 0x129b, 0x12b8};
        Ov002Player *p = &d->players[side];
        p->graveCount = 3;
        for (unsigned i = 0; i < 3; ++i)
            p->grave[i] = (Ov002CardWord){.id=ids[i], .index=i+1, .player=side};
        break;
    }
    }
    int result = pc_chain_dispatch(t, prev, choice);
    if (result != expected) fprintf(stderr, "case %u got %d expected %d\n", test, result, expected);
    REQUIRE(result == expected);
    switch (test) {
    case 4:
        REQUIRE(pc_chain_dispatch(t, prev, choice) == 1);
        /* fall through */
    case 0: case 2: case 3: case 5: case 8: case 9: {
        unsigned flags = test == 2 ? 0x11 : test == 3 ? 0x38 :
                         test == 5 ? 0x10 : test == 8 ? 0x30 : 0x18;
        REQUIRE(d->requestPlayer == side && d->requestKind == 2);
        REQUIRE(d->requestValues[0] == (test == 3 ? 2 : 1));
        REQUIRE(d->requestValues[1] == flags);
        break;
    }
    case 16:
        for (int i = 0; i < 3; ++i) {
            REQUIRE(d->selectionKind == 10 && d->selectionFilter == 0x02244b08);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(!fits(t, side, 5+i) && fits(t, other, 5+i));
            d->selectedPlayer = other;
            d->selectedArea = 5;
            d->selectedIndex = i;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(!fits(t, other, 5+i));
            REQUIRE(t->target_slots[i] == (other | ((5+i) << 8)));
            REQUIRE(pc_chain_dispatch(t, prev, 1) == (i == 2));
        }
        REQUIRE(q->count == 3 && t->target_base == 3);
        break;
    case 18:
        REQUIRE(d->requestKind == 13 && d->requestValues[0] == t->id);
        d->replyValues[0] = 4;
        REQUIRE(!pc_chain_dispatch(t, prev, 1) && t->target_slots[0] == 4);
        REQUIRE(!pc_chain_dispatch(t, prev, 1) && d->requestPlayer == other);
        REQUIRE(pc_chain_dispatch(t, prev, 1) == 1);
        break;
    case 19:
        REQUIRE(q->count == 3 && t->target_count == 3);
        for (unsigned i = 0; i < 3; ++i) {
            REQUIRE(q->entries[i].kind == 14 && q->entries[i].id == 2*(i+1) + side);
            REQUIRE(q->entries[i].flags == i + 1);
        }
        break;
    }
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_slots(PcTrigger *t, PcTrigger *prev, unsigned test) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 0;
    const PcEffect *e = Ov002_FindEffectRecord(t);
    REQUIRE(e);
    int choice = 0;
    switch (test) {
    case 0: REQUIRE(e->choose == Choose_Ov002_Choose7Completed); choice = 1; break;
    case 1: REQUIRE(e->choose == Choose_Ov002_ChooseDDTrapHole); choice = 1; break;
    case 2: REQUIRE(e->choose == Choose_Ov002_ChooseDarkSpiritOfTheSilent); choice = 1; break;
    case 3: REQUIRE(e->choose == Choose_Ov002_ChooseKunaiWithChain); choice = 1; break;
    case 4: REQUIRE(e->choose == Choose_Ov002_ChoosePenguinSoldier); choice = 1; break;
    case 5: REQUIRE(e->choose == Choose_Ov002_ChooseRiryoku); choice = 1; break;
    case 6: REQUIRE(e->start == Start_Ov002_StartCathedralOfNobles); break;
    case 7: REQUIRE(e->start == Start_Ov002_StartDeSpellGermWeapon); break;
    case 8: REQUIRE(e->start == Start_Ov002_StartElementalBurst); break;
    case 9: REQUIRE(e->start == Start_Ov002_StartHandOfNephthys); break;
    case 10: REQUIRE(e->start == Start_Ov002_StartTranscendentWings); break;
    case 11: REQUIRE(e->start == Start_Ov002_StartSelectAndSendSlot); break;
    case 12: REQUIRE(e->start == Start_Ov002_StartChooseTributesAndMarkUse); break;
    case 13: REQUIRE(e->start == Start_Ov002_StartChooseFusionAndTributeMaterials); break;
    case 14: REQUIRE(e->start == Start_Ov002_StartChooseTwoOrThreeTributes); break;
    case 15: REQUIRE(e->choose == Choose_Ov002_ChooseEquipTarget); choice = 1; break;
    case 16: REQUIRE(e->choose == Choose_Ov002_ChooseFieldTargetAndSaveId); choice = 1; break;
    case 17: REQUIRE(e->choose == Choose_Ov002_ChooseOptionalSecondFieldTarget); choice = 1; break;
    case 18: REQUIRE(e->choose == Choose_Ov002_ChooseUpToTwoWithSeparatePrompts); choice = 1; break;
    case 19: REQUIRE(e->choose == Choose_Ov002_ChooseAdjacentFreeMonsterZone); choice = 1; break;
    case 20: REQUIRE(e->choose == Choose_Ov002_ChooseTargetThenAdjacentZone); choice = 1; break;
    case 21: REQUIRE(e->choose == Choose_Ov002_ChooseCyberdarkKeel); choice = 1; break;
    case 22: REQUIRE(e->start == Start_Ov002_StartSilentMagicianLV4); break;
    case 23: REQUIRE(e->choose == Choose_Ov002_ChooseWaterDragon); choice = 1; break;
    case 24: REQUIRE(e->start == Start_Ov002_StartOptionalPaymentExceptStandby); break;
    case 25: REQUIRE(e->start == Start_Ov002_StartOptionalBattleLossPayment); break;
    case 26: REQUIRE(e->start == Start_Ov002_StartWaveMotionCannon); break;
    case 27: REQUIRE(e->start == Start_Ov002_StartOptionalRemoveSelfFromGrave); break;
    case 28: REQUIRE(e->start == Start_Ov002_StartTributeSelfAndReadCounter); break;
    case 29: REQUIRE(e->start == Start_Ov002_StartOptionalTributeAllOwnMonsters); break;
    default: return 1;
    }
    if (test == 5 || test == 2 || test == 17) {
        for (int p = 0; p < 2; ++p) {
            d->players[p].slots[2].card = (Ov002CardWord){.id=5019,.index=3,.player=p};
            d->players[p].slots[2].active = 1;
        }
    }
    if (test == 23) {
        Ov002Player *player = &d->players[side];
        player->graveCount = 3;
        for (int i = 0; i < 3; ++i)
            player->grave[i] = (Ov002CardWord){.id=i == 2 ? 0x1950 : 0x194f,
                                               .index=i+1,.player=side};
    }
    int result = pc_chain_dispatch(t, prev, choice);
    static const int expected[] = {
        0,1,0,0,1,0,0,0,0,0, 0,0,0,0,0,1,0,0,1,0, 0,1,1,1,-1,1,1,-1,1,-1
    };
    if (result != expected[test]) fprintf(stderr, "case %u got %d expected %d\n", test, result, expected[test]);
    REQUIRE(result == expected[test]);
    switch (test) {
    case 0: case 6: case 10: case 11: case 19:
        REQUIRE(d->selectionKind == 8 && d->selectionPlayer == side && d->selectionCard == t->id);
        REQUIRE(d->selectionFilter == (test == 0 ? 0x021e8a18 : test == 19 ? 0x02244cd8 : 0x022575c8));
        REQUIRE(pc_slot_filter(d->selectionFilter));
        break;
    case 2:
        REQUIRE(t->target_base == 1 && t->target_slots[0] == (side | 4 | ((6+side) << 5)));
        break;
    case 5: case 17:
        for (int i = 0; i < (test == 5 ? 2 : 1); ++i) {
            int target = side ^ i;
            REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x0223fd74);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(fits(t, target, 2) && !fits(t, target, 3));
            d->selectedPlayer = target;
            d->selectedArea = 0;
            d->selectedIndex = 2;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(t->target_slots[i] == (target | 4 | ((6+target) << 5)) && !fits(t, target, 2));
            if (test == 5) REQUIRE(pc_chain_dispatch(t, prev, 1) == i);
        }
        break;
    case 9:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(d->selectionKind == 10 && d->selectionFilter == 0x022575c8);
        REQUIRE(d->selectionCard == 1 && d->selectionPlayer == side);
        break;
    case 23:
        REQUIRE(t->target_base == 3 && gOv002_CommandQueue.count == 3);
        for (int i = 0; i < 3; ++i) {
            REQUIRE(gOv002_CommandQueue.entries[i].kind == 14);
            REQUIRE(gOv002_CommandQueue.entries[i].id == 2*(i+1) + side);
        }
        break;
    }
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_copy(PcTrigger *t, PcTrigger *prev, unsigned test) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 0;
    const PcEffect *e = Ov002_FindEffectRecord(t);
    REQUIRE(e);
    int choice = 0;
    switch (test) {
    case 0: REQUIRE(e->start == Start_Ov002_StartHEROFlash); break;
    case 1: REQUIRE(e->start == Start_Ov002_StartPitchBlackPowerStone); break;
    case 2: REQUIRE(e->start == Start_Ov002_StartSendFieldSpell); break;
    case 3: REQUIRE(e->start == Start_Ov002_StartSendSelf); break;
    case 4: REQUIRE(e->start == Start_Ov002_StartRemoveSelfFromGrave); break;
    case 5: REQUIRE(e->start == Start_Ov002_StartMarkUseAndRemoveFromGrave); break;
    case 6: REQUIRE(e->start == Start_Ov002_StartLevelUpOnEventsTwoOrFive); break;
    case 7: REQUIRE(e->choose == Choose_Ov002_ChooseMonsterTypeExceptEvent13); choice = 1; break;
    case 8: REQUIRE(e->choose == Choose_Ov002_ChooseOptionalListTarget); choice = 1; break;
    case 9: REQUIRE(e->choose == Choose_Ov002_ChooseGraveRecoveryWithPolymerization); choice = 1; break;
    case 10: REQUIRE(e->choose == Choose_Ov002_ChooseScrollOfBewitchment); choice = 1; break;
    case 11: REQUIRE(e->choose == Choose_Ov002_ChooseUnionEquipTarget); choice = 1; break;
    case 12: REQUIRE(e->choose == Choose_Ov002_ChooseEquipTargetIfSourcePresent); choice = 1; break;
    case 13: REQUIRE(e->start == Start_Ov002_StartOptionalExtraAttackOnBattleDamage); break;
    case 14: REQUIRE(e->start == Start_Ov002_StartTributeEquipAndMonster); break;
    case 15: REQUIRE(e->start == Start_Ov002_StartConsumePlayerEffectValue); break;
    case 16: REQUIRE(e->start == Start_Ov002_StartMarkUseAndPayDiscardCost); break;
    case 17: REQUIRE(e->start == Start_Ov002_StartSendMonstersAndTotalLevels); break;
    case 18: REQUIRE(e->start == Start_Ov002_StartEmergencyProvisions); break;
    case 19: REQUIRE(e->choose == Choose_Ov002_ChooseBubbleShuffle); choice = 1; break;
    case 20: REQUIRE(e->choose == Choose_Ov002_ChooseOjamaKing); choice = 1; break;
    case 21: REQUIRE(e->choose == Choose_Ov002_ChooseCopiedSpellTargets); choice = 1; break;
    case 22: REQUIRE(e->choose == Choose_Ov002_ChooseListCopyThenEffectTargets); choice = 1; break;
    case 23: REQUIRE(e->start == Start_Ov002_StartOfferEffectModesAndActivate); break;
    case 24: REQUIRE(e->start == Start_Ov002_StartOfferEffectAndApplyCost); break;
    case 25: REQUIRE(e->start == Start_Ov002_StartOptionalSelfTribute); break;
    case 26: REQUIRE(e->start == Start_Ov002_StartOptionalGraveSummonAndMarkUse); break;
    case 27: REQUIRE(e->choose == Choose_Ov002_ChooseFieldOrSummonListTarget); choice = 1; break;
    case 28: REQUIRE(e->start == Start_Ov002_StartPayLifePointsAndMarkUse); break;
    case 29: REQUIRE(e->start == Start_Ov002_StartDiscardByCategoryAndMarkUse); break;
    default: return 1;
    }
    Ov002Player *player = &d->players[side];
    player->lifePoints = 8000;
    if (test == 0) {
        static const u16 costs[] = {0x1a0f,0x1a10,0x1a11,0x1a12};
        player->graveCount = 4;
        for (int i = 0; i < 4; ++i)
            player->grave[i] = (Ov002CardWord){.id=costs[3-i],.index=i+1,.player=side};
    }
    if (test == 4) {
        player->graveCount = 1;
        player->grave[0] = (Ov002CardWord){.id=t->id,.index=3,.player=side};
    }
    if (test == 14) {
        player->slots[2].card = (Ov002CardWord){.id=t->id,.index=3,.player=side};
        player->slots[5].card = (Ov002CardWord){.id=0x10d6,.index=4,.player=side};
        player->slots[5].chain = 1;
        d->nodes[1].kind = 6;
        d->nodes[1].pair = (2 << 8) | side;
    }
    if (test == 21) {
        /* Serial Spell copies a normal spell controlled by the same player. */
        extern unsigned Card_GetType(int);
        extern unsigned Card_GetIcon(int);
        prev->id = 0x1391;
        prev->side = side;
        prev->index = 8 + side;
        REQUIRE(Card_GetType(prev->id) == 0x16 && Card_GetIcon(prev->id) == 0);
        for (int p = 0; p < 2; ++p) {
            d->players[p].slots[2].card = (Ov002CardWord){.id=5019,.index=3,.player=p};
            d->players[p].slots[2].active = 1;
        }
        prev->mode = 0;
    }
    int result = pc_chain_dispatch(t, prev, choice);
    PcCommandQueue *q = &gOv002_CommandQueue;
    static const int expected[] = {
        1,0,1,1,1,0,1,0,1,1, 0,1,1,1,1,1,1,0,0,0, 0,0,1,0,0,-1,-1,1,1,0
    };
    REQUIRE(result == expected[test]);
    switch (test) {
    case 0: case 4:
        REQUIRE(q->count == (test == 0 ? 4u : 1u));
        for (unsigned i = 0; i < q->count; ++i) {
            PcCommand cost = q->entries[i];
            REQUIRE(cost.number == (0x33 | (side << 15)) && cost.kind == 14);
            REQUIRE(cost.flags == (test == 0 ? (4-i)*2 : 6) + side);
        }
        break;
    case 14:
        REQUIRE(q->count == 2 && t->target_slots[0] == 0x10d6);
        break;
    case 17: case 18:
        REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x021e7584);
        break;
    case 19: case 21:
        for (int i = 0; i < 2; ++i) {
            int target = side ^ i;
            REQUIRE(d->selectionKind == 8 && d->selectionPlayer == side);
            PcTrigger *owner = pc_list_owner();
            REQUIRE(owner == t);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            if (test == 19) {
                REQUIRE(d->selectionFilter == (i ? 0x021f208c : 0x021f27b4));
                REQUIRE(d->selectionCard == 0x1908);
                d->players[target].slots[2].card = (Ov002CardWord){.id=i ? 5019 : 0x18f9,.index=3,.player=target};
                d->players[target].slots[2].active = 1;
                REQUIRE(fits(owner, target, 2) && !fits(owner, target ^ 1, 2));
            } else {
                REQUIRE(d->selectionFilter == 0x0223fd74 && d->selectionCard == 0x1391);
                REQUIRE(fits(owner, target, 2) && fits(owner, target ^ 1, 2) == !i);
                REQUIRE(owner->id == 0x183e);
            }
            d->selectedPlayer = target;
            d->selectedIndex = 2;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(t->id == (test == 21 ? 0x183e : 0x1908));
            REQUIRE(t->target_slots[i] == (target | 4 | ((6+target) << 5)));
            REQUIRE(pc_chain_dispatch(t, prev, 1) == i);
        }
        REQUIRE(t->target_base == 2 && q->count == 2);
        break;
    case 20:
        for (int i = 0; i < 3; ++i) {
            REQUIRE(d->selectionKind == (i ? 8 : 10) && d->selectionFilter == 0x02243d28);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(!fits(t, side, i) && fits(t, 1-side, i));
            d->selectedPlayer = 1-side;
            d->selectedIndex = i;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(!fits(t, 1-side, i));
            REQUIRE(t->target_slots[i] == ((1-side) | (i << 8)));
            REQUIRE(pc_chain_dispatch(t, prev, 1) == (i == 2));
        }
        break;
    case 23:
        d->dialogResult = 1;
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1);
        REQUIRE(t->target_slots[0] == 7999 && t->target_slots[2] == 2);
        REQUIRE(q->count >= 2 && q->entries[q->count-1].kind == 7999);
        REQUIRE(q->entries[q->count-1].number == (0x25 | (side << 15)));
        break;
    case 24:
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1 && q->count == 1);
        REQUIRE(q->entries[0].number == (0x25 | (side << 15)) && q->entries[0].kind == 500);
        break;
    }
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_filter(PcTrigger *t, PcTrigger *prev, unsigned test) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 0;
    const PcEffect *e = Ov002_FindEffectRecord(t);
    REQUIRE(e);
    int choice = 0;
    switch (test) {
    case 0: REQUIRE(e->start == Start_Ov002_StartDestinyHeroDasher); break;
    case 1: REQUIRE(e->start == Start_Ov002_StartManticoreOfDarkness); break;
    case 2: REQUIRE(e->start == Start_Ov002_StartOptionalShowHandCardAndReturn); break;
    case 3: REQUIRE(e->start == Start_Ov002_StartChooseAndSendHandCard); break;
    case 4: REQUIRE(e->start == Start_Ov002_StartChooseAndDiscardHandCard); break;
    case 5: REQUIRE(e->start == Start_Ov002_StartSendHandMonsterAndStoreAttack); break;
    case 6: REQUIRE(e->start == Start_Ov002_StartSendSelfAndChosenHandCard); break;
    case 7: REQUIRE(e->choose == Choose_Ov002_ChooseGroundCollapse); choice = 1; break;
    case 8: REQUIRE(e->choose == Choose_Ov002_ChooseDistinctFieldTargets); choice = 1; break;
    case 9: REQUIRE(e->choose == Choose_Ov002_ChooseMultipleListTargets); choice = 1; break;
    case 10: REQUIRE(e->choose == Choose_Ov002_ChooseDistinctModeTenSlots); choice = 1; break;
    case 11: REQUIRE(e->start == Start_Ov002_StartChooseSpellCountersToSpend); break;
    case 12: REQUIRE(e->start == Start_Ov002_StartSelectAndSendThreeNamedCards); break;
    case 13: REQUIRE(e->choose == Choose_Ov002_ChooseFormationUnion); choice = 1; break;
    case 14: REQUIRE(e->choose == Choose_Ov002_ChooseTailorOfTheFickle); choice = 1; break;
    case 15: REQUIRE(e->choose == Choose_Ov002_ChooseReplacementEffectTarget); choice = 1; break;
    case 16: REQUIRE(e->choose == Choose_Ov002_ChooseShift); choice = 1; break;
    case 17: REQUIRE(e->choose == Choose_Ov002_ChooseTwoProngedAttack); choice = 1; break;
    case 18: REQUIRE(e->choose == Choose_Ov002_ChooseOneTargetEachSide); choice = 1; break;
    case 19: REQUIRE(e->choose == Choose_Ov002_ChooseTwoOpposingAndOneOwn); choice = 1; break;
    case 20: REQUIRE(e->start == Start_Ov002_StartPhantasmalMartyrs); break;
    case 21: REQUIRE(e->start == Start_Ov002_StartSurvivalInstinct); break;
    case 22: REQUIRE(e->start == Start_Ov002_StartRopeOfLife); break;
    case 23: REQUIRE(e->start == Start_Ov002_StartRockBombardment); break;
    case 24: REQUIRE(e->start == Start_Ov002_StartReversalQuiz); break;
    case 25: REQUIRE(e->choose == Choose_Ov002_ChooseBarkOfDarkRuler); choice = 1; break;
    case 26: REQUIRE(e->choose == Choose_Ov002_ChooseSwordOfTheSoulEater); choice = 1; break;
    case 27: REQUIRE(e->choose == Choose_Ov002_ChooseSoulDemolition); choice = 1; break;
    case 28: REQUIRE(e->choose == Choose_Ov002_ChooseGraveRemovalTargets); choice = 1; break;
    case 29: REQUIRE(e->choose == Choose_Ov002_ChooseGraveTargetsForBothPlayers); choice = 1; break;
    default: return 1;
    }
    Ov002Player *player = &d->players[side];
    player->lifePoints = 8000;
    if (test == 15) {
        prev->id = 0x1391;
        prev->mode = 0;
        prev->target_slots[0] = 1-side;
        prev->target_count = prev->target_base = 1;
    }
    if (test == 15 || test == 5 || test == 17) {
        for (int p = 0; p < 2; ++p) {
            for (int i = 0; i < 2; ++i) {
                d->players[p].slots[i].card = (Ov002CardWord){.id=5019,.index=i+1,.player=p};
                d->players[p].slots[i].active = 1;
            }
        }
    }
    if (test <= 6) {
        player->handCount = 1;
        player->hand[0] = (Ov002CardWord){.id=5019,.index=4,.player=side};
    }
    int result = pc_chain_dispatch(t, prev, choice);
    static const int expected[] = {
        -1,0,0,0,0,0,0,0,0,1, 1,0,0,1,1,0,1,0,1,0, 0,0,0,0,0,0,0,1,1,0
    };
    REQUIRE(result == expected[test]);
    switch (test) {
    case 1: {
        d->dialogResult = 1;
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x021f8a14);
        TargetFilter fn = pc_request_filter(7, d->selectionFilter);
        REQUIRE(fn && pc_request_reference(fn) == 0x021f8a14);
        REQUIRE(!fn(1-side, 11, 0) && !fn(side, 13, 0));
        player->hand[0].id = 0x16f9;
        REQUIRE(fn(side, 11, 0) == 0x800);
        break;
    }
    case 6:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        /* fall through */
    case 3: case 4: {
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x022107b4);
        TargetFilter fn = pc_request_filter(7, d->selectionFilter);
        REQUIRE(fn && !fn(1-side, 11, 0) && !fn(side, 13, 0));
        break;
    }
    case 5: {
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x021f9624);
        TargetFilter fn = pc_request_filter(7, d->selectionFilter);
        REQUIRE(fn && !fn(1-side, 11, 0) && !fn(side, 13, 0));
        REQUIRE(fn(side, 11, 0) == 0x800 && t->target_slots[2] == 1500);
        break;
    }
    case 7:
        for (int i = 0; i < 2; ++i) {
            REQUIRE(d->selectionKind == 10 && d->selectionFilter == 0x022423dc);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(fits(t, side, i) && !fits(t, side, 5));
            d->selectedPlayer = side;
            d->selectedIndex = i;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(t->target_slots[i] == (side | i << 8) && !fits(t, side, i));
            REQUIRE(pc_chain_dispatch(t, prev, 1) == i);
        }
        break;
    case 11:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(d->selectionKind == 10 && d->selectionFilter == 0x021f82b8);
        break;
    case 12:
        REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x022575c8);
        break;
    case 15: {
        REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x02240ee4);
        REQUIRE(pc_list_owner() == prev);
        PcFit *fits = pc_slot_filter(d->selectionFilter);
        REQUIRE(!fits(prev, 1-side, 0) && fits(prev, side, 1));
        d->selectedPlayer = side;
        d->selectedIndex = 1;
        d->selectedAction = 11;
        d->selectionDone = 1;
        REQUIRE(!pc_chain_dispatch(t, prev, 1) && t->target_base == 1);
        REQUIRE(pc_chain_dispatch(t, prev, 1) == 1 && pc_list_owner() == t);
        REQUIRE(prev->target_slots[0] == 1-side);
        break;
    }
    case 17:
        for (int i = 0; i < 3; ++i) {
            int target = i == 2 ? 1-side : side;
            REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x02240a10);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(fits(t, target, i%2) && !fits(t, 1-target, i%2));
            if (i == 1) REQUIRE(!fits(t, target, 0));
            d->selectedPlayer = target;
            d->selectedIndex = i%2;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(pc_chain_dispatch(t, prev, 1) == (i == 2));
        }
        REQUIRE(t->target_base == 3 && gOv002_CommandQueue.count == 3);
        break;
    case 20:
        REQUIRE(!pc_chain_dispatch(t, prev, 0) && gOv002_Chain.first_result == 2);
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1);
        break;
    case 22:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1);
        break;
    }
    gOv002_PlayerTypes[side] = controller;
    return 0;
}

static int check_phase_return(PcTrigger *t, PcTrigger *prev, unsigned test) {
    Ov002Duel *d = &gOv002_Duel;
    int side = t->side;
    int controller = gOv002_PlayerTypes[side];
    gOv002_PlayerTypes[side] = 0;
    const PcEffect *e = Ov002_FindEffectRecord(t);
    REQUIRE(e);
    int choice = 0;
    switch (test) {
    case 0: REQUIRE(e->start == Start_Ov002_StartCardOfSanctity); break;
    case 1: REQUIRE(e->start == Start_Ov002_StartSkullDescoveryKnight); break;
    case 2: REQUIRE(e->start == Start_Ov002_StartSkullLair); break;
    case 3: REQUIRE(e->start == Start_Ov002_StartStrikeNinja); break;
    case 4: REQUIRE(e->start == Start_Ov002_StartChooseEffectAndPayCost); break;
    case 5: REQUIRE(e->start == Start_Ov002_StartRemoveFromFieldOrGrave); break;
    case 6: REQUIRE(e->start == Start_Ov002_StartOptionalHandSummonExceptDamage); break;
    case 7: REQUIRE(e->start == Start_Ov002_StartMarkMonsterOrChooseEffect); break;
    case 8: REQUIRE(e->start == Start_Ov002_StartOptionalSummonFromHand); break;
    case 9: REQUIRE(e->start == Start_Ov002_StartOptionalAfterCardChecks); break;
    case 10: REQUIRE(e->choose == Choose_Ov002_ChooseMarkFittingSummonSlots); choice = 1; break;
    case 11: REQUIRE(e->choose == Choose_Ov002_ChooseOptionalDistinctTargets); choice = 1; break;
    default: return 1;
    }
    Ov002Player *player = &d->players[side];
    PcReactions *r = &gOv002_Chain.reactions;
    player->lifePoints = 8000;
    if (test == 0) {
        player->handCount = 1;
        player->hand[0] = (Ov002CardWord){.id=5019,.index=4,.player=side};
    }
    if (test == 1) {
        gOv002_Battle = (Ov002Battle){.player=0,.other=1,.slot=2,.otherSlot=2};
        extern Ov002Slot gOv002_SavedBattleSlots[2];
        gOv002_SavedBattleSlots[side] = (Ov002Slot){.active=1,.value=1,
            .card={.id=t->id,.index=3,.player=side}};
    }
    if (test == 3) {
        /* Exercise the EUR activation guard before opening the list.
         * A second monster of the wrong attribute cannot pay the cost. */
        REQUIRE(!Ov002_CanActivateEffect(t, NULL));
        player->grave[0] = (Ov002CardWord){.id=4041,.index=1,.player=side};
        player->graveCount = 1;
        REQUIRE(!Ov002_CanActivateEffect(t, NULL));
        player->grave[1] = (Ov002CardWord){.id=4007,.index=2,.player=side};
        player->graveCount = 2;
        REQUIRE(!Ov002_CanActivateEffect(t, NULL));
        player->grave[1].id = 4041;
        REQUIRE(Ov002_CanActivateEffect(t, NULL));
    }
    if (test == 4) {
        player->deckCount = 1;
        player->deck[0] = (Ov002CardWord){.id=5019,.index=4,.player=side};
    }
    if (test == 10) {
        r->count = 1;
        r->kind[0] = 6;
        r->value[0] = ((1-side) << 9) | (1 << 10);
        d->players[1-side].slots[1] = (Ov002Slot){.active=1,
            .card={.id=5019,.index=4,.player=1-side}};
    }
    if (test == 11) {
        for (int i = 0; i < 2; ++i)
            d->players[1-side].slots[5+i].card = (Ov002CardWord){.id=0x10d6,.index=i+1,.player=1-side};
    }
    int result = pc_chain_dispatch(t, prev, choice);
    PcCommandQueue *q = &gOv002_CommandQueue;
    static const int expected[] = {0,1,0,0,0,-1,0,1,0,-1,1,0};
    REQUIRE(result == expected[test]);
    switch (test) {
    case 0:
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(q->count == 1 && q->entries[0].number == (0x33 | side << 15));
        REQUIRE(q->entries[0].kind == 11 && q->entries[0].flags == 8 + side);
        break;
    case 1: {
        u32 event = (6u + side) | (side << 9) | (2u << 10) | (1u << 14) |
                    (1u << 15) | (1u << 17) | (side << 18) | (14u << 19);
        REQUIRE(r->kind[0] == 0x1b && r->value[0] == event);
        REQUIRE(q->count == 1 && q->entries[0].number == (0x46 | side << 15));
        REQUIRE(q->entries[0].kind == 2 && q->entries[0].id == 14);
        break;
    }
    case 2:
        REQUIRE(d->dialogResult == 1 && !pc_chain_dispatch(t, prev, 0));
        break;
    case 3:
        REQUIRE(q->count == 2 && q->entries[0].id == 0x16b8 && q->entries[1].id == 0xfb6);
        REQUIRE(gOv002_Chain.first_result == 1);
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(gOv002_Chain.first_result == 2);
        REQUIRE(pc_menu_state()->entries && pc_menu_state()->count == 2);
        Memory_FreeBlock(pc_menu_state()->entries);
        pc_menu_state()->entries = NULL;
        d->dialogResult = 0;
        REQUIRE(pc_chain_dispatch(t, prev, 0) == 1);
        break;
    case 4:
        d->dialogResult = 0;
        REQUIRE(!pc_chain_dispatch(t, prev, 0));
        REQUIRE(t->target_slots[2] == 1 && pc_chain_dispatch(t, prev, 0) == 1);
        REQUIRE(q->count >= 2 && q->entries[q->count-2].kind == 300);
        REQUIRE(q->entries[q->count-2].number == (0x25 | side << 15));
        break;
    case 5: case 7:
        REQUIRE(q->count == 1 && q->entries[0].id == 0xfb6);
        break;
    case 6: case 8:
        REQUIRE(pc_chain_dispatch(t, prev, 0) == -1);
        break;
    case 10:
        REQUIRE(t->target_slots[0] == 1 && q->count == 1);
        REQUIRE(q->entries[0].number == (0x36 | (1-side) << 15));
        REQUIRE(q->entries[0].kind == 0x201 && q->entries[0].id == 0x1518);
        REQUIRE(q->entries[0].flags == 6 + side);
        break;
    case 11:
        for (int i = 0; i < 2; ++i) {
            REQUIRE(!pc_chain_dispatch(t, prev, 1));
            REQUIRE(d->selectionFilter == 0x0223fd74);
            PcFit *fits = pc_slot_filter(d->selectionFilter);
            REQUIRE(fits(t, 1-side, 5+i));
            d->selectedPlayer = 1-side;
            d->selectedArea = 5;
            d->selectedIndex = i;
            d->selectedAction = 11;
            d->selectionDone = 1;
            REQUIRE(pc_chain_dispatch(t, prev, 1) == i);
            REQUIRE(!fits(t, 1-side, 5+i));
            if (!i) {
                REQUIRE(!pc_chain_dispatch(t, prev, 1));
                d->dialogResult = 1;
            }
        }
        REQUIRE(t->target_base == 2);
        break;
    }
    gOv002_PlayerTypes[side] = controller;
    return 0;
}
