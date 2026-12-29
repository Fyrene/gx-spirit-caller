typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
} S021f639c;

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_StartPayLifePoints(S021f639c *);

int Ov002_StartInjectionFairyLily(S021f639c *p) {
    Ov002_QueueAddSlotEffect(p->bit0, p->field1_5, p->w0, 4, 0);
    return Ov002_StartPayLifePoints(p);
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartInjectionFairyLily)
