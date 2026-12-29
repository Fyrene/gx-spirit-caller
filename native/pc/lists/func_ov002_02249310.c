#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"
extern int gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int);

struct Ov002Ent {
    unsigned int id : 13;
    unsigned int rest : 19;
};

void Ov002_ListCardsForOpponentGraveMonsters(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    struct Ov002Ent *e;
    char *base;
    int p = 1 - player;
    int off = (p & 1) * 0x868;
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount + off) > i) {
        base = (char *)gOv002_Duel + off;
        e = (struct Ov002Ent *)(base + 0x418);
        do {
            if (Card_IsMonster(e->id) != 0) {
                Ov002_AddToCardList(p, 14, i);
            }
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
