/* Ov002_ChooseGroundCollapse: jump-table dispatch on gOv002_Chain.field_5b8
 * (0 falls through into 2; 1,3 share a body; default returns 1).
 */
#include "game/ov002_duel.h"

typedef struct {
    unsigned char _pad_000[0x5b8];
    int field_5b8;
} data_ce288_02242450_t;

typedef struct {
    unsigned short field_00;
    unsigned short field_02;
} arg_02242450_t;

extern data_ce288_02242450_t gOv002_Chain;

#define BIT0(x) ((unsigned)(x) & 1u)

#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
extern int Ov002_FitsFreeZoneExceptLast(void *p, int a, int b);
extern int  Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetZone(int a, int b);
extern void Ov002_AppendEffectChoice(void *p, unsigned short packed);

int Ov002_ChooseGroundCollapse(arg_02242450_t *p) {
    char local_buf[0x100];

    switch (gOv002_Chain.field_5b8) {
    case 0:
        pc_request_number(local_buf, DialogText_Get(0x9b), 2);
        pc_request_text(BIT0(p->field_02), local_buf);
        /* fall through */
    case 2:
        Ov002_StartKind10SlotSelection(BIT0(p->field_02), p->field_00, Ov002_FitsFreeZoneExceptLast);
        gOv002_Chain.field_5b8++;
        return 0;

    case 1:
    case 3:
        if (Ov002_IsTargetPicked() == 0) {
            goto L_ec;
        }
        {
            int d70 = gOv002_Duel.selectedPlayer;
            int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            unsigned short packed;
            unsigned char d70_byte, sum_byte;

            Ov002_QueueShowTargetZone(d70, sum);

            d70_byte = (unsigned char)d70;
            sum_byte = (unsigned char)sum;
            packed = d70_byte | (sum_byte << 8);
            Ov002_AppendEffectChoice(p, packed);
        }
        gOv002_Chain.field_5b8++;
        return 0;

L_ec:
        gOv002_Chain.field_5b8--;
        return 0;

    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseGroundCollapse)
