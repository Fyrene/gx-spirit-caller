#define data_0210593c level
unsigned int PackShop_GetPacksOnSale(void)
{
    unsigned int flags = 0;
    int i;
    int n;
    for (i = 0; i < 4; i++) {
        flags |= 1 << i;
    }
    n = data_0210593c.value;
    if (n > 28) n = 28;
    if (n % 2 != 0) n--;
    switch (n) {
    case 28: flags |= 0x2000000; /* fall through */
    case 26: flags |= 0x1000000; /* fall through */
    case 24: flags |= 0x800000; /* fall through */
    case 22: flags |= 0x400000; /* fall through */
    case 20: flags |= 0x200000; /* fall through */
    case 18: flags |= 0x80000; /* fall through */
    case 16: flags |= 0x20000; /* fall through */
    case 14: flags |= 0x4000; /* fall through */
    case 12: flags |= 0x1000; /* fall through */
    case 10: flags |= 0x400; /* fall through */
    case 8: flags |= 0x200; /* fall through */
    case 6: flags |= 0x100; /* fall through */
    case 4: flags |= 0x40; /* fall through */
    case 2: flags |= 0x10;
    }
    if (gSaveState.value >= 7) flags |= 0x80;
    if (gSaveState.value >= 24) flags |= 0x800;
    if (gSaveState.value >= 40) flags |= 0x40000;
    if (gSaveState.value >= 45) flags |= 0x100000;
    if (func_0201a3ec()) {
        if (gSaveState.value >= 11) flags |= 0x20;
        if (gSaveState.value >= 18) flags |= 0x8000;
    }
    if (func_0201a498()) {
        if (gSaveState.value >= 24) flags |= 0x2000;
        if (gSaveState.value >= 32) flags |= 0x10000;
    }
    return flags;
}
#undef data_0210593c

#define gSave image.raw
void PackShop_SellSome(void) {
    int i;
    int dec;
    unsigned char *p;

    func_020a9950(gSharedState.seed);
    p = gSave;
    for (i = 0; i < 26; i++, p += 0x1c) {
        switch (p[0x156c]) {
        case 0:
            continue;
        case 1:
            dec = func_020a991c() % 4;
            break;
        case 2:
            dec = func_020a991c() % 4 + 1;
            break;
        case 3:
        case 4:
            dec = func_020a991c() % 4 + 2;
            break;
        default:
            dec = 0;
            break;
        }
        if (p[0x156d] < dec) {
            p[0x156d] = 0;
        } else {
            p[0x156d] = p[0x156d] - dec;
        }
    }
}
#undef gSave

#define gSave image.plan
void PackShop_PlanDelivery(void) {
    int i;
    int threshold;

    func_020a9950(gSharedState.seed);
    for (i = 0; i < 26; i++) {
        int kind = gSave.entries[i].kind;
        if (kind == 0) {
            continue;
        }
        switch (kind) {
        default:
            threshold = 15;
            break;
        case 2:
            threshold = 20;
            break;
        case 3:
        case 4:
            threshold = 25;
            break;
        }
        if (gSave.entries[i].value < threshold) {
            gSave.entries[i].increment = func_020a991c() % 21 + 20;
        }
    }
}
#undef gSave

#define data_0210593c level
static inline void init_weights(int *weights) {
    unsigned int mode = gSaveState.flags;

    weights[0] = 7;
    weights[1] = 2;
    weights[2] = 1;
    mode = (mode & 0x1f00000) >> 20;
    if (mode == 14) {
        switch (data_0210593c.level) {
        case 0:
            weights[0] = 6;
            weights[1] = 3;
            weights[2] = 1;
            break;
        case 1:
            weights[0] = 6;
            weights[1] = 2;
            weights[2] = 2;
            break;
        case 2:
            weights[0] = 5;
            weights[1] = 3;
            weights[2] = 2;
            break;
        }
    }
}

void Pack_DrawRarities(int n) {
    Entry *e;
    int total, block, j, done, remain;
    int weights[3];
    int index, pos;

    if (n == 0) return;
    func_020a9950(gSharedState.seed);
    e = &data_021064b8[n - 1];
    pos = 0;
    e->words[3] = 0;
    e->words[2] = 0;
    e->words[1] = 0;
    e->words[0] = 0;
    total = e->count / 10;
    for (block = 0; block < total; block++) {
        init_weights(weights);
        for (j = 0; j < 10; j++) {
            done = 0;
            while (!done) {
                index = func_020a991c() % 3;
                if (weights[index] > 0) {
                    e->words[pos / 16] |= (unsigned)(index + 1) << ((pos % 16) * 2);
                    weights[index]--;
                    done = 1;
                }
            }
            pos++;
        }
    }
    remain = e->count - total * 10;
    init_weights(weights);
    for (j = 0; j < remain; j++) {
        done = 0;
        while (!done) {
            index = func_020a991c() % 3;
            if (weights[index] > 0) {
                e->words[pos / 16] |= (unsigned)(index + 1) << ((pos % 16) * 2);
                weights[index]--;
                done = 1;
            }
        }
        pos++;
    }
}
#undef data_0210593c

#define data_0210593c delivery
#define gSave image.raw
void PackShop_TakeDelivery(void) {
    int i;
    int x = 0;
    unsigned char *p;

    if (((gSaveState.flags & 0x1f00000) >> 20) - 1 == 2) {
        switch (data_0210593c.level) {
        case 0:
            x = 5;
            break;
        case 1:
            x = 10;
            break;
        case 2:
            x = 20;
            break;
        }
    }
    p = gSave;
    for (i = 0; i < 26; i++, p += 0x1c) {
        p[0x156d] = p[0x156d] + (x + p[0x156e]);
        p[0x156e] = 0;
        if (p[0x156d] > 0x32) {
            p[0x156d] = 0x32;
        }
        Pack_DrawRarities(i + 1);
    }
}
#undef gSave
#undef data_0210593c

#define gSave image.update
void Pack_UpdateState(int player)
{
    int i;
    u32 mask;
    u32 now = SysWork_GetDay();
    SysWork_GetTime();
    mask = PackShop_GetPacksOnSale();
    if (player <= 0) return;
    i = player - 1;
    if (!(mask & (1 << i))) return;
    switch (gSave.timers[i].state) {
    case 0:
        gSave.timers[i].state = 4;
        gSave.timers[i].delay = 0x32;
        gSave.timers[i].start = now;
        Pack_DrawRarities(i + 1);
        if (i >= 4) gSave.timers[i].flag = 1;
        break;
    case 4:
        gSave.timers[i].state = 3;
        break;
    case 3:
        if (now - gSave.timers[i].start >= 0xe) gSave.timers[i].state = 2;
        if (now - gSave.timers[i].start >= 0x1c) gSave.timers[i].state = 1;
        break;
    case 2:
        if (now - gSave.timers[i].start >= 0x1c) gSave.timers[i].state = 1;
        break;
    }
}
#undef gSave
