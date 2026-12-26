#ifndef GX_PC_CARD_ACTION_H
#define GX_PC_CARD_ACTION_H
#include "duel.h"

typedef struct {
    void (*open_list)(int player, int phase, int card, int area);
    void (*list_effect)(int mode, int player, int area);
    void (*field_effect)(void *context);
    int (*summon)(int mode, int tribute, int select);
    void (*flip)(void);
    void (*confirm)(void);
} PcCardActions;
void pc_card_action(Ov002Duel *duel, int *blocked, const PcCardActions *actions);
void pc_hand_effect(Ov002Duel *, int *blocked, void *context);
void pc_field_effect(void *context);
#endif
