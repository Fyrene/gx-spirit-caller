/* Inputs at the after-damage boundary. The original handler decides
 * whether to enqueue an effect. Both potential targets are face up. */
extern int Ov002_TriggerAfterDamageEffects(int);
extern int Card_GetFlipKind(int);
extern int func_ov002_02277e4c(void);
extern int Ov002_CanFlipSummon(int, int);
static int check_flip_damage(void) {
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *queue = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    for (int side = 0; side < 2; side++) {
        int other = side ^ 1;
        const int ids[] = {4507, 5418, 4568};
        for (unsigned i = 0; i < 3; i++) {
            int id = ids[i];
            *d = (Ov002Duel){.turnPlayer=side, .battleStepState=1};
            d->phase = 3;
            d->players[0].lifePoints = d->players[1].lifePoints = 8000;
            *events = (LegacyEvents){0};
            *queue = (PcCommandQueue){.active=1};
            d->players[side].slots[2] = (Ov002Slot){.active=1,
                .card={.id=5019,.index=6,.player=side}};
            d->players[other].slots[2] = (Ov002Slot){.active=1,.value=1,
                .card={.id=id,.index=17,.player=other}};
            gOv002_Battle = (Ov002Battle){.player=side,.other=other,.slot=2,
                .otherSlot=2,.unk24=id,.packed=12+side};
            gOv002_Battle.sides[side] = (Ov002BattleCard){.player=side,.slot=2,
                .id=5019,.packed=12+side};
            gOv002_Battle.sides[other] = (Ov002BattleCard){.player=other,.slot=2,
                .id=id,.packed=34+other,.mode=1,.destroy=1};
            REQUIRE(Ov002_TriggerAfterDamageEffects(side) == 1);
            PcTrigger *t = events->entries;
            printf("attack flip %d side %d kind %d commands %u events %u id %u\n",
                   id, other, Card_GetFlipKind(id), queue->count, events->primary_count, t->id);
            if (id == 5418) {
                REQUIRE(!Card_GetFlipKind(id) && !events->primary_count && !queue->count);
                continue;
            }
            REQUIRE(Card_GetFlipKind(id) == 1 && events->primary_count == 1);
            REQUIRE(t->id == id && t->side == other && t->slot == 2 && t->mode == 1);
            REQUIRE(t->kind == 21 && t->index == 34 + other);
            REQUIRE(queue->count == 1 && queue->entries[0].number == (0x61 | other << 15));
            REQUIRE(queue->entries[0].kind == id && queue->entries[0].id == 1);
            if (id == 4507)
                REQUIRE(Ov002_EffectFitsSlot(t, side, 2));
        }
        /* Separate fixture after the voluntary summon animation. The
         * selection state, not Card_GetFlipKind, admits Swarm here. */
        for (int n = 0; n < 2; ++n) {
            int id = n ? 5418 : 4507;
            *d = (Ov002Duel){.turnPlayer=side, .phase=2};
            d->players[0].lifePoints = d->players[1].lifePoints = 8000;
            *events = (LegacyEvents){0};
            *queue = (PcCommandQueue){.active=1};
            gOv002_Battle = (Ov002Battle){0};
            Ov002Slot *self = &d->players[side].slots[2];
            self->card = (Ov002CardWord){.id=id,.index=17,.player=side};
            d->players[other].slots[3] = (Ov002Slot){.active=1,
                .card={.id=5019,.index=6,.player=other}};
            REQUIRE(Ov002_CanFlipSummon(side, 2));
            self->active = 1;
            data_ov002_022cd300 = (Ov002Selection){.player=side,.card=id,.slot=2,.phase=9};
            REQUIRE(!func_ov002_02277e4c());
            PcTrigger *t = events->entries;
            printf("summon flip %d side %d phase %d events %u id %u\n",
                   id, side, data_ov002_022cd300.phase, events->primary_count, t->id);
            REQUIRE(data_ov002_022cd300.phase == 10 && events->primary_count == 1);
            REQUIRE(t->id == id && t->side == side && t->slot == 2 && t->mode == 1);
            REQUIRE(t->kind == 7 && t->index == 34 + side);
            REQUIRE(Ov002_EffectFitsSlot(t, other, 3));
            REQUIRE(!Ov002_EffectFitsSlot(t, other, 4));
            if (id == 5418)
                REQUIRE(!Ov002_EffectFitsSlot(t, side, 2));
        }
    }
    return 0;
}
