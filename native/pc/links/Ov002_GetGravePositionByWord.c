extern char gOv002_Duel[];
extern char gOv002_Duel_GraveCount[];
extern int Ov002_CardWordsEqual(void *a, const void *b);

int Ov002_GetGravePositionByWord(int player, const void *id) {
    int off = (player & 1) * 0x868;
    unsigned int i = 0;
    if (i < *(unsigned int *)(gOv002_Duel_GraveCount + off)) {
        char *p;
        char *base = gOv002_Duel + off;
        p = base + 0x418;
        do {
            if (Ov002_CardWordsEqual(p, id) != 0)
                return i + 1;
            i++;
            p += 4;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    return 0;
}
