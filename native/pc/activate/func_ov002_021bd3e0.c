extern unsigned int Card_GetAttribute(int id);
extern char gOv002_Duel[];
extern char gOv002_Duel_GraveCount[];

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Slot;

int Ov002_CountInGraveByAttribute(int player, int target)
{
    unsigned int i;
    int count;
    int off = (player & 1) * 0x868;
    Slot *p;
    char *base;

    i = count = 0;
    if (i < *(unsigned int *)(gOv002_Duel_GraveCount + off)) {
        base = gOv002_Duel + off;
        p = (Slot *)(base + 0x418);
        do {
            if ((unsigned)target == Card_GetAttribute(p->id)) {
                count++;
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    return count;
}
