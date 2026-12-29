#include "card.h"
#include <string.h>
#include <stdlib.h>
typedef struct {
    char *v[18];
} Table;

static Table gSpiritDuelistNames;
static void load_spirit_names(void) {
    enum { base = 0x020c5ab8 };
    static char names[0x020c5c80 - base];
    unsigned refs[18];
    if (!card_main_data(0x020b5ae8, refs, sizeof refs) ||
        !card_main_data(base, names, sizeof names))
        abort();
    for (unsigned i = 0; i < 18; ++i) {
        unsigned off = refs[i] - base;
        if (off >= sizeof names || !memchr(names + off, 0, sizeof names - off))
            abort();
        gSpiritDuelistNames.v[i] = names + off;
    }
}
extern int Duelist_IsSpirit(int id);
extern char *GameText_Get(int id);

char *Duelist_GetNameVariant(int id, int alt) {
    if (!gSpiritDuelistNames.v[0])
        load_spirit_names();
    Table t = gSpiritDuelistNames;
    int base;

    if (Duelist_IsSpirit(id) != 0) {
        return t.v[id - 0x4c];
    }
    base = 0x578;
    if (alt != 0) {
        base += 0x64;
    }
    switch (id) {
    case 0x5e:
        id = 3;
        break;
    case 0x5f:
        id = 0x3a;
        break;
    }
    return GameText_Get(base + id);
}
