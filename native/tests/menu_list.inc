static int check_menu_list(void) {
    extern unsigned short Card_GetSortOrder(int);
    extern int Card_GetAttack(int), Card_GetDefence(int), Card_GetFrame(int);
    extern unsigned Card_GetType(int), Card_GetAttribute(int), Card_GetLevel(int);
    PcMenu *m = pc_menu_state(), saved = *m;
    PcSliderState *slider = pc_menu_slider(m), old = *slider;
    *m = (PcMenu){.mode = -8, .count = 8};
    PcListState prev = gOv002_CardList;
    gOv002_CardList = (PcListState){.count = 8, .phase = 8};
    unsigned ids[] = {4009, 4007, 4013, 4018, 4007, 4015, 4009, 4008}, backup[8];
    for (int i = 0; i < 8; i++) {
        unsigned *slot = Ov002_GetListCard(i);
        backup[i] = *slot;
        *slot = ids[i];
    }
    int kinds[] = {1, 5, 6, 0x29, 0x48, 8};
    for (int run = 0; run < 6; run++) {
        int kind = kinds[run];
        gOv002_CardList.phase = kind;
        gOv002_CardList.count = run + 3;
        pc_open_list(m, kind);
        CHECK(m->active && m->mode == -kind && m->count == run + 3);
        CHECK(m->options == (run >= 3 ? 3 : 1));
        CHECK(slider->active == (run >= 4));
        if (slider->active) {
            CHECK(slider->page == 6 && slider->end == run - 3 && slider->selected == -1);
            CHECK(slider->enabled && slider->extent == 22 && slider->min == 24 && slider->max == 144);
        }
    }
    puts("EUR six list layouts and slider threshold OK");
    Ov002_BuildCardListIndices(m);
    CHECK(m->entries && !m->ids);
    for (int mode = 0; mode < 8; mode++) {
        int ranks[8];
        for (int i = 0; i < 8; i++)
            ranks[m->entries[i]] = i;
        Ov002_SortCardList(m, mode);
        CHECK(!m->scratch && !slider->position && m->index == 0 && !m->scroll);
        int last = 0, rank = 0, seen = 0;
        for (int i = 0; i < 8; i++) {
            int j = m->entries[i];
            CHECK((unsigned)j < 8);
            int id = Ov002_GetDisplayedListCardId(m, i);
            CHECK(id == (int)ids[j]);
            int keys[] = {j,
                          Card_GetSortOrder(id),
                          -Card_GetAttack(id) - Card_IsMonster(id),
                          -Card_GetDefence(id) - Card_IsMonster(id),
                          -(int)Card_GetLevel(id),
                          Card_GetFrame(id),
                          Card_GetAttribute(id),
                          16 * Card_GetType(id) + Card_GetIcon(id)};
            CHECK(!i || keys[mode] > last || (keys[mode] == last && ranks[j] > rank));
            last = keys[mode];
            rank = ranks[j];
            seen |= 1 << j;
        }
        CHECK(seen == 255);
        Ov002_DrawDialogChoice(m, 7);
        CHECK(m->index == 7 && slider->position == 2 && m->scroll == 2 &&
              m->choice == (int)ids[m->entries[7]]);
        Ov002_DrawDialogChoice(m, 1);
        CHECK(m->index == 1 && slider->position == 1 && m->scroll == 1);
    }
    gOv002_CardList.count = 0;
    Ov002_BuildCardListIndices(m);
    CHECK(!m->entries && !m->ids);
    gOv002_CardList.count = 8;
    for (int i = 0; i < 8; i++) {
        unsigned *slot = Ov002_GetListCard(i);
        *slot = backup[i];
    }
    gOv002_CardList = prev;
    *m = saved;
    *slider = old;
    puts("EUR card menu: 8 stable sorts, 16 scrolls, entries released OK");
    return 0;
}
