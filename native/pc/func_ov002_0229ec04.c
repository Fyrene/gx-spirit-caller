/* 022a6e04 and 0229ea40 both use an explicit output point. */
typedef struct {
    int x, y;
} Vec;
typedef struct {
    char pad[0x28];
    unsigned short side : 1;
    unsigned short kind : 5;
    unsigned short rest : 10;
    short amount;
} Obj;
extern void Ov002_GetPileBasePosition(Vec *, int side, int kind);
extern int gOv002_DuelInfo[];
void Ov002_GetPileTopPosition(Vec *out, void *ptr) {
    Obj *obj = ptr;
    Vec pos;
    Ov002_GetPileBasePosition(&pos, obj->side, obj->kind);
    int n = obj->amount / 10;
    int flip;
    if (n > 3)
        n = 3;
    int a = obj->kind == 12;
    int b = obj->side == (gOv002_DuelInfo[1] ^ 1);
    flip = a ^ b;

    switch (n) {
    case 1:
        pos.y -= 1;
        break;
    case 2:
        pos.x += flip ? -1 : 1;
        pos.y -= 2;
        break;
    case 3:
        pos.x += flip ? -1 : 1;
        pos.y -= 3;
        break;
    }
    *out = pos;
}
