#include "game/ov002_duel.h"

typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
    char pad4[4];
    unsigned short field8;
} S021fbd90;

typedef struct {
    char pad[0x5b4];
    int state;
} D022ce288;

extern D022ce288 gOv002_Chain;

extern void Ov002_ShowPrompt(int, int);
extern void Ov002_OpenCardList(int, int, int, int);
extern u32 *Ov002_GetListCardByOrder(int);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int, void *, int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_StartSurvivalInstinct(S021fbd90 *p) {
    int i;
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(p->bit0, 0x56);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(p->bit0, 0x47, *(unsigned short *)p, 0);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_BeginEventGroup();
        for (i = 0; i < gOv002_Duel.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(p->bit0, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_EndEventGroup();
        p->field8 = gOv002_Duel.dialogResult;
        return 1;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSurvivalInstinct)
