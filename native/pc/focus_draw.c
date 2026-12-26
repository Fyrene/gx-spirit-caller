#include "card_focus.h"
#include "board_message.h"
#include "card_model.h"
#include "card_text.h"
#include "model_instance.h"
#include <stdlib.h>
#include <stdio.h>
extern int gGxDmaChannel;
extern char data_ov002_022d11bc[];
extern int func_ov002_022a1784(void *);
extern int func_020216bc(void *, int);
extern void func_0208e890(void);
extern void G3i_OrthoW_(int, int, int, int, int, int, int, int, int *);

int func_ov002_022b859c(BoardMessage *message) {
    int index = pc_focus_kind() + 46;
    PcScriptSlot *slot = message->scripts[0];
    PcCardObject *card = slot ? Script_FindObject(slot, 3, index) : NULL;
    if (!card) {
        fprintf(stderr, "Missing focus animation object %d\n", index);
        abort();
    }
    return func_02025880(card) || (func_020216bc(card, 0) & 0x100);
}

/* 022b540c submits one textured quad. Preserve the complete ordered
 * stream, including the matrix stack, rather than the last port value. */
void func_ov002_022b540c(void *object) {
    PcCardFocus *focus = object;
    if (!CardText_Draw())
        return;
    if (!func_ov002_022a1784(data_ov002_022d11bc) && func_ov002_022b859c(&data_ov002_022d1b7c))
        return;
    func_0208e890();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, NULL);
    const unsigned words[] = {0x11,       0x1c,
                              0x32000,    0x5c000,
                              0x100,      0x1b,
                              0x80000,    0x80000,
                              0x1000,     0x10,
                              3,          0x15,
                              0x10,       2,
                              0x30,       0x4210ffff,
                              0x31,       0x4210,
                              0x2a,       0x56400000 | ((unsigned)focus->texture >> 3),
                              0x2b,       (unsigned)focus->palette >> 4,
                              0x29,       0x001f00c0,
                              0x40,       1,
                              0x22,       0,
                              0x23,       0xf800f800,
                              0,          0x22,
                              0x800,      0x23,
                              0xf8000800, 0,
                              0x22,       0x08000800,
                              0x23,       0x08000800,
                              0,          0x22,
                              0x08000000, 0x23,
                              0x0800f800, 0,
                              0x41,       0x12,
                              1};
    MI_SendGXCommand(gGxDmaChannel, words, sizeof words);
}
