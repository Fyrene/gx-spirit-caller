/* Two targets in separate pools. Replacing a card with another copy of
 * the same ID or changing its record count must invalidate the target. */
static void check_targets(void)
{
    Ov002Duel duel = {0};
    PcTrigger trigger = {.target_count=6, .extra=127};
    u16 ring[128] = {0};
    int location = -1;
    for (unsigned p=0; p<2; ++p) {
        unsigned i = p ? 5 : 0;
        unsigned slot = 4+p;
        unsigned copy = 46+p;
        u16 packed = p | (slot<<1) | (copy<<5) | (2<<14);
        if (p) ring[127] = packed;
        else trigger.target_slots[0] = packed;
        Ov002CardWord *card = &duel.players[p].slots[slot].card;
        card->id = 4350;
        card->player = p;
        card->index = 23;
        duel.records[copy].count = 2;
        CHECK(pc_target_present(&duel,&trigger,i,&location,ring));
        CHECK(location == (int)(p | (slot<<8)));
        ++card->index;
        CHECK(!pc_target_present(&duel,&trigger,i,NULL,ring));
        --card->index;
        ++duel.records[copy].count;
        CHECK(!pc_target_present(&duel,&trigger,i,NULL,ring));
    }
    ring[0] = (5<<1) | 1 | (47<<5) | (3<<14);
    CHECK(!pc_target_present(&duel,&trigger,6,NULL,ring));
    trigger.target_base = 7;
    CHECK(pc_target_present(&duel,&trigger,6,NULL,ring));
}
