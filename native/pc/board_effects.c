#include "life_hud.h"
/* 022bdb18/022bdd44/022bdb88. Use one native slot type for allocation,
 * lookup and release. The owner keeps a spare word after its 16 slots. */
#include "board_pool.h"
#include "script_data.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char gOv002_BoardView[], gOv002_SmallCardPictureNameFormat[], gOv002_CardMoveSecondPicturePath[];
extern void *Script_Open(unsigned *);
extern void ScriptObject_SetValue(void *, int, int);
extern void *Ov002_FetchBoardCardEntry(char *, int, int, int);
extern int Ov002_GetDuelEffectPosition(char *, int, int, int, void *);

_Static_assert(sizeof(PcBoardEffects)==264 && offsetof(BoardMessage,cooldown)==0xcc8+8,
               "native effects and cooldown");
void Ov002_InitSpriteEffects(PcBoardEffects *owner)
{
    *owner = (PcBoardEffects){0};
}
void Ov002_ClearSpriteEffectSlot(void *opaque)
{
    *(BoardEffect *)opaque = (BoardEffect){0};
}
void *Ov002_StartSpriteEffect(BoardEffect *slots, int id, unsigned flags, int *from, int *to)
{
    if ((unsigned)id >= 78) abort();
    const PcEffectDefinition *def = &gOv002_SpriteEffectDefinitions[id];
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
    Script_SetCloseCallback(slot->script,Ov002_ClearSpriteEffectSlot,slot);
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


/* 022bbcb4. Source/destination flags use separate nibbles. */
static unsigned move_flags(BoardCard card)
{
    return (card.rest >> 1) | ((card.rest & 1) << 1) | ((card.slot == 11) << 2);
}
int Ov002_UpdateCardMoveEffect(char *owner)
{
    BoardMessage *msg = (BoardMessage *)owner;
    if (!msg->step) {
        BoardCard dst = msg->destination;
        unsigned flags = move_flags(msg->source) | (move_flags(dst) << 4);
        if (msg->source.slot == 11) msg->from[1] += 29;
        Ov002_GetDuelEffectPosition(owner,dst.side,dst.slot,dst.index,msg->to);
        msg->to[1] += dst.slot == 11 ? 29 : 2;
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots,0x49,flags,msg->from,msg->to);
        BoardPath *primary = &msg->paths[BOARD_PRIMARY];
        BoardPath *secondary = &msg->paths[BOARD_SECONDARY];
        if ((unsigned)snprintf(primary->name,sizeof primary->name,
                              gOv002_SmallCardPictureNameFormat,msg->card_id) >= sizeof primary->name ||
            (unsigned)snprintf(secondary->name,sizeof secondary->name,
                              "%s",gOv002_CardMoveSecondPicturePath) >= sizeof secondary->name) abort();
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
        const char *entry = Ov002_FetchBoardCardEntry(gOv002_BoardView,card.side,card.slot,card.index);
        uint16_t flags;
        if (!entry) abort();
        memcpy(&flags,entry + 10,sizeof flags);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots,0x1c,flags >> 15,msg->position,NULL);
        sound(0x92,-1,0,1);
        msg->step = 1;
        msg->timer = 0;
        break;
    }
    case 1:
        for (unsigned i=0; i<16; ++i)
            if (gOv002_SpriteEffects.slots[i].script && gOv002_SpriteEffects.slots[i].id == 0x1c)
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
extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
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
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots,effect,flags,msg->position,NULL);
        BoardPath *activation = &msg->paths[BOARD_ACTIVATION];
        BoardPath *frame = &msg->paths[BOARD_FRAME];
        if ((unsigned)snprintf(activation->name,sizeof activation->name,
                              gOv002_CardPictureNameFormat,msg->card_id) >= sizeof activation->name ||
            (unsigned)snprintf(frame->name,sizeof frame->name,
                              "%s",gOv002_SharedCardEffectPath) >= sizeof frame->name) abort();
        if (on_board) sound(0x41,-1,0,1);
        gOv002_DuelStatus.visible = 0;
        msg->off_board = !on_board;
        msg->step = 1;
        msg->timer = 0;
        break;
    }
    case 1:
        if (!on_board && msg->timer == 0x2d) sound(0x41,-1,0,1);
        for (unsigned i=0; i<16; ++i)
            if (gOv002_SpriteEffects.slots[i].script && gOv002_SpriteEffects.slots[i].id == effect)
                goto waiting;
        msg->step = 2;
        msg->timer = 0;
        break;
    case 2:
        gOv002_DuelStatus.visible = 1;
        msg->off_board = 0;
        msg->cooldown = 12;
        msg->mode = 0;
        return 0;
    }
waiting:
    ++msg->timer;
    return 1;
}
