typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4;
    unsigned short low : 8;
    unsigned short count : 8;
    unsigned short bits;
} Entry;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern struct { char pad[0xd74]; int a; int b; } data_ov002_022d016c;
extern int data_ov002_022be120[];
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
extern PcFit Ov002_EffectFitsSlot;
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
int func_ov002_021fa310(Entry *p) {
    char buf[256];
    switch (data_ov002_022ce288.state) {
    case 0:
        p->count = 0;
        p->bits = 0;
        data_ov002_022ce288.state++;
        /* fall through */
    case 1:
        pc_expand_text(buf, DialogText_Get(0x143), "%s", Card_GetName(data_ov002_022be120[p->count]));
        pc_request_text(p->side, buf);
        Ov002_StartSlotSelection(p->side, p->id, Ov002_EffectFitsSlot);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            p->bits |= 1 << (data_ov002_022d016c.a + data_ov002_022d016c.b);
            p->count++;
            if (p->count < 3) {
                data_ov002_022ce288.state--;
                return 0;
            } else {
                data_ov002_022ce288.state++;
                return 0;
            }
        }
        data_ov002_022ce288.state = 0;
        return 0;
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->bits << (p->side * 16));
        data_ov002_022ce288.state++;
        return 0;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(func_ov002_021fa310)
