/* 022bdb18/022bdd44/022bdb88. Use one native slot type for allocation,
 * lookup and release. The owner keeps a spare word after its 16 slots. */
#include "board_message.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { BoardEffect slots[16]; int last; } BoardEffects;
typedef struct { unsigned *resource; int count; } Definition;
extern Definition data_ov002_022cd090[78];
extern BoardEffect data_ov002_022d28fc[];
extern char data_ov002_022d1410[], data_ov002_022cd000[], data_ov002_022cd07c[];
extern void *Script_Open(unsigned *);
extern int Script_Start(void *);
extern int Script_SetCloseCallback(void *, void (*)(void *), void *);
extern void *Script_FindObject(void *, int, int);
extern void ScriptObject_SetValue(void *, int, int);
extern void *func_ov002_022a6324(char *, int, int, int);
extern int func_ov002_022b867c(char *, int, int, int, void *);

_Static_assert(sizeof(BoardEffects)==264 && offsetof(BoardMessage,cooldown)==0xcc8+8,
               "native effects and cooldown");
void func_ov002_022bdb18(BoardEffects *owner)
{
    *owner = (BoardEffects){0};
}
void func_ov002_022bdd44(void *opaque)
{
    *(BoardEffect *)opaque = (BoardEffect){0};
}
void *func_ov002_022bdb88(BoardEffect *slots, int id, unsigned flags, int *from, int *to)
{
    if ((unsigned)id >= 78) abort();
    const Definition *def = &data_ov002_022cd090[id];
    unsigned i = 0;
    while (i < 16 && slots[i].script) ++i;
    if (i == 16) return NULL;
    BoardEffect *slot = &slots[i];
    slot->script = Script_Open(def->resource);
    if (!slot->script) {
        fprintf(stderr, "Unbound effect %d\n",id);
        abort();
    }
    slot->id = id;
    if (!Script_Start(slot->script)) abort();
    Script_SetCloseCallback(slot->script,func_ov002_022bdd44,slot);
    for (int j=0; j<def->count; ++j) {
        void *object = Script_FindObject(slot->script,3,j);
        if (!object) abort();
        ScriptObject_SetValue(object,13,(int16_t)flags);
        ScriptObject_SetValue(object,15,(int16_t)(flags >> 16));
        for (int k=0; k<3; ++k) ScriptObject_SetValue(object,3+k,from ? from[k] : 0);
        for (int k=0; k<3; ++k) ScriptObject_SetValue(object,6+k,to ? to[k] : 0);
    }
    return slot->script;
}

/* The command pointer and timer precede the 16-bit script variables. */
int func_02022260(void *object, int index, unsigned value)
{
    struct Variables { void *command; int timer; uint16_t values[32]; };
    if ((unsigned)index >= 32) abort();
    ((struct Variables *)object)->values[index] = value;
    return 1;
}

/* 022bbcb4. Source/destination flags use separate nibbles. */
static unsigned move_flags(BoardCard card)
{
    return (card.rest >> 1) | ((card.rest & 1) << 1) | ((card.slot == 11) << 2);
}
int func_ov002_022bbcb4(char *owner)
{
    BoardMessage *msg = (BoardMessage *)owner;
    if (!msg->step) {
        BoardCard dst = msg->destination;
        unsigned flags = move_flags(msg->source) | (move_flags(dst) << 4);
        if (msg->source.slot == 11) msg->from[1] += 29;
        func_ov002_022b867c(owner,dst.side,dst.slot,dst.index,msg->to);
        msg->to[1] += dst.slot == 11 ? 29 : 2;
        func_ov002_022bdb88(data_ov002_022d28fc,0x49,flags,msg->from,msg->to);
        if ((unsigned)snprintf(msg->primary_path,sizeof msg->primary_path,
                              data_ov002_022cd000,msg->card_id) >= sizeof msg->primary_path ||
            (unsigned)snprintf(msg->secondary_path,sizeof msg->secondary_path,
                              "%s",data_ov002_022cd07c) >= sizeof msg->secondary_path) abort();
        msg->step = 1;
        msg->timer = 0;
    }
    if (msg->step == 1 || msg->step == 2) {
        msg->cooldown = 12;
        msg->mode = 0;
        return 0;
    }
    ++msg->timer;
    return 1;
}

/* 022baf44. Completion follows the effect's close callback. */
int pc_place_message(BoardMessage *msg, BoardSound sound)
{
    switch (msg->step) {
    case 0: {
        BoardCard card = msg->selected;
        const char *entry = func_ov002_022a6324(data_ov002_022d1410,card.side,card.slot,card.index);
        uint16_t flags;
        if (!entry) abort();
        memcpy(&flags,entry + 10,sizeof flags);
        func_ov002_022bdb88(data_ov002_022d28fc,0x1c,flags >> 15,msg->position,NULL);
        sound(0x92,-1,0,1);
        msg->step = 1;
        msg->timer = 0;
        break;
    }
    case 1:
        for (unsigned i=0; i<16; ++i)
            if (data_ov002_022d28fc[i].script && data_ov002_022d28fc[i].id == 0x1c)
                goto waiting;
        msg->step = 2;
        msg->timer = 0;
        break;
    case 2:
        msg->cooldown = 12;
        msg->mode = 0;
        return 0;
    }
waiting:
    ++msg->timer;
    return 1;
}

/* 022bb074 shares the native effect pool with movement and placement. */
extern int Card_GetFrame(int);
extern char data_ov002_022ccfd8[], data_ov002_022ccfec[];
extern int data_ov002_022d1af8[];
static unsigned activation_kind(int frame)
{
    switch (frame) {
    case 8: return 0;
    case 7: return 1;
    case 3: return 3;
    case 2: return 4;
    default: return 2;
    }
}
int pc_activation_message(BoardMessage *msg, BoardSound sound)
{
    int on_board = msg->selected.slot < 16;
    int effect = on_board ? 0x30 : 0x31;
    switch (msg->step) {
    case 0: {
        unsigned flags = activation_kind(Card_GetFrame(msg->card_id));
        if (msg->selected.slot == 14) flags |= 0x100;
        func_ov002_022bdb88(data_ov002_022d28fc,effect,flags,msg->position,NULL);
        if ((unsigned)snprintf(msg->activation_path,sizeof msg->activation_path,
                              data_ov002_022ccfd8,msg->card_id) >= sizeof msg->activation_path ||
            (unsigned)snprintf(msg->frame_path,sizeof msg->frame_path,
                              "%s",data_ov002_022ccfec) >= sizeof msg->frame_path) abort();
        if (on_board) sound(0x41,-1,0,1);
        data_ov002_022d1af8[1] = 0;
        msg->off_board = !on_board;
        msg->step = 1;
        msg->timer = 0;
        break;
    }
    case 1:
        if (!on_board && msg->timer == 0x2d) sound(0x41,-1,0,1);
        for (unsigned i=0; i<16; ++i)
            if (data_ov002_022d28fc[i].script && data_ov002_022d28fc[i].id == effect)
                goto waiting;
        msg->step = 2;
        msg->timer = 0;
        break;
    case 2:
        data_ov002_022d1af8[1] = 1;
        msg->off_board = 0;
        msg->cooldown = 12;
        msg->mode = 0;
        return 0;
    }
waiting:
    ++msg->timer;
    return 1;
}
