typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 rest : 15;
} Hdr;

typedef struct {
    u32 val : 13;
    u32 rest : 19;
    u32 pad[4];
} Slot;

typedef struct {
    u32 hdr[12];
    Slot slot[1];
} SideA;

typedef struct {
    u16 v;
    u16 pad[9];
} SlotB;

typedef struct {
    SlotB slot[1];
} SideB;

extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotSpellCounterCount(int a, int b);

int Ov002_IsOwnSpellCounterSource(void *record, int side, int idx)
{
    Hdr *p = record;
    char *a;
    char *b;

    if (p->side != side) {
        return 0;
    }
    a = gOv002_Duel + (side & 1) * 0x868;
    if (((SideA *)a)->slot[idx].val == 0) {
        return 0;
    }
    b = gOv002_Duel_SlotActive + (side & 1) * 0x868;
    if (((SideB *)b)->slot[idx].v == 0) {
        return 0;
    }
    return Ov002_GetSlotSpellCounterCount(side, idx) != 0;
}
