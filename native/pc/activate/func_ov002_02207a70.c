#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);

struct Hdr {
    unsigned short pad : 6;
    unsigned short kind : 6;
    unsigned short rest : 4;
};

struct Word {
    unsigned int idx : 9;
    unsigned int pad : 10;
    unsigned int type : 4;
    unsigned int rest : 9;
};

struct Obj {
    unsigned short pad0;
    struct Hdr hdr;
    unsigned char pad4[0x10];
    struct Word w;
};

int Ov002_CanActivateMonsterToGraveByBattle(struct Obj *obj, int unused1) {
    (void)unused1;
    if (obj->hdr.kind == 0x16) {
        if (obj->w.type != 0xe) {
            return 0;
        }
        return Card_IsMonster(gOv002_Duel.records[obj->w.idx].id) != 0;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateMonsterToGraveByBattle(void *card, void *context)
{
    return Ov002_CanActivateMonsterToGraveByBattle(card, context != 0);
}
