typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4;
    unsigned short low : 8;
    unsigned short count : 8;
    unsigned short bits;
} Entry;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern struct { char pad[0xd74]; int a; int b; } data_ov002_022d016c;
extern int gOv002_ThreeNamedCardIds[];
#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
extern PcFit Ov002_EffectFitsSlot;
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
int Ov002_StartSelectAndSendThreeNamedCards(Entry *p) {
    char buf[256];
    switch (gOv002_Chain.state) {
    case 0:
        p->count = 0;
        p->bits = 0;
        gOv002_Chain.state++;
        /* fall through */
    case 1:
        pc_expand_text(buf, DialogText_Get(0x143), "%s", Card_GetName(gOv002_ThreeNamedCardIds[p->count]));
        pc_request_text(p->side, buf);
        Ov002_StartSlotSelection(p->side, p->id, Ov002_EffectFitsSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            p->bits |= 1 << (data_ov002_022d016c.a + data_ov002_022d016c.b);
            p->count++;
            if (p->count < 3) {
                gOv002_Chain.state--;
                return 0;
            } else {
                gOv002_Chain.state++;
                return 0;
            }
        }
        gOv002_Chain.state = 0;
        return 0;
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->bits << (p->side * 16));
        gOv002_Chain.state++;
        return 0;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSelectAndSendThreeNamedCards)
