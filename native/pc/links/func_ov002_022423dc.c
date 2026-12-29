typedef struct {
    unsigned char _pad_000[6];
    unsigned short field_06;
    unsigned short field_08[5];
} arg_022423dc_t;

extern int Ov002_IsZoneFreeIncludingBattle(int a, int b);

int Ov002_FitsFreeZoneExceptLast(void *record, int a, int b) {
    arg_022423dc_t *p = record;
    unsigned int n;
    unsigned short key;

    if (b > 4) {
        return 0;
    }
    if (Ov002_IsZoneFreeIncludingBattle(a, b) == 0) {
        return 0;
    }
    n = p->field_06 >> 8;
    if (n != 0) {
        key = (a & 0xff) | ((unsigned char)b << 8);
        if (p->field_08[n - 1] == key) {
            return 0;
        }
    }
    return 1;
}
