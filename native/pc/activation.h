#ifndef GX_PC_ACTIVATION_H
#define GX_PC_ACTIVATION_H
#include "duel.h"

typedef int (*PcActivationCheck)(void *card, void *context);
typedef int (*PcSlotCheck)(void *card, int side, int slot);
typedef struct {
    void *owner;
    int *fit_flag;
} PcActivation;

int pc_can_activate(const Ov002Duel *duel, PcActivation *event, void *card,
                    void *context, PcActivationCheck check, PcSlotCheck fits);
#endif
