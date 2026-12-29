typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 id; u16 bit0:1; u16 rest:15; u16 pad[4]; u16 count; } Self;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern struct { char pad[0xd44]; u32 count; } data_ov002_022d016c;
extern int Ov002_StartOptionalActivation(Self *self, void *arg);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *Ov002_GetListCardByOrder(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountFittingSlots(void *self);
int Ov002_StartOptionalRemoveGraveSelection(Self *self, void *arg) {
    u32 i;
    int result, value;
    switch (gOv002_Chain.state) {
    case 0: case 1: case 2:
        result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv002_Chain.state = 5;
        return 0;
    case 5:
        Ov002_ShowPrompt(self->bit0, 0x56);
        gOv002_Chain.state++;
        return 0;
    case 6:
        value = Ov002_CountFittingSlots(self);
        Ov002_OpenCardList(self->bit0, ((value < 5 ? value : 5) < 0x20 ? (value < 5 ? value : 5) : 0x20) + 0x27, self->id, 0);
        gOv002_Chain.state++;
        return 0;
    case 7:
        Ov002_BeginEventGroup();
        for (i = 0; i < data_ov002_022d016c.count; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->bit0, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_EndEventGroup();
        self->count = data_ov002_022d016c.count;
        return 1;
    default: return 1;
    }
}



#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalRemoveGraveSelection, 0)
