#include "slot_pair.h"

typedef struct {
    unsigned short bit0 : 1;
    unsigned short field : 5;
    unsigned short rest : 10;
} data_field_t;

extern int Ov002_FindFreeSpellZone(int bit0);
extern int Ov002_CanActivateOncePerTurn(void *a, int b);

int Ov002_CanActivateCaptureMonster(void *a, int b) {
    data_field_t *f = (data_field_t *)((char *)a + 2);
    int bit0 = f->bit0;
    int field = f->field;
    if (Ov002_GetCaptureSource(bit0, field) != 0xffff) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(bit0) == -1) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(a, b);
}

#include "checks.h"

int check_Ov002_CanActivateCaptureMonster(void *card, void *context)
{
    return Ov002_CanActivateCaptureMonster(card, context != 0);
}
