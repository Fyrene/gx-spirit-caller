extern char gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int x);
extern void Ov002_AddToCardList(int a, int b, int c);

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Ent;

typedef struct {
    char pad0[0x14];
    unsigned int count;
    char pad1[0x418 - 0x18];
    Ent ents[1];
    char pad2[0x868 - 0x41c];
} Side;

extern Side gOv002_Duel[];

void Ov002_ListCardsForMonstersInBothGraves(int arg0, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ent *p;
    Side *s;
    Ent *q;
    Side *t;
    unsigned int j;
    int other = 1 - arg0;

    if (i < *(unsigned int *)(gOv002_Duel_GraveCount + 0x868 * (other & 1))) {
        s = (Side *)((char *)gOv002_Duel + 0x868 * (other & 1));
        p = s->ents;
        do {
            if (Card_IsMonster(p->id) != 0) {
                Ov002_AddToCardList(other, 14, i);
            }
            i++;
            p++;
        } while (i < s->count);
    }
    j = 0;
    if (j < *(unsigned int *)(gOv002_Duel_GraveCount + (arg0 & 1) * 0x868)) {
        t = gOv002_Duel + (arg0 & 1);
        q = t->ents;
        do {
            if (Card_IsMonster(q->id) != 0) {
                Ov002_AddToCardList(arg0, 14, j);
            }
            j++;
            q++;
        } while (j < t->count);
    }
}
