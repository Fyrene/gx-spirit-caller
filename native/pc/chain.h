#ifndef GX_PC_CHAIN_H
#define GX_PC_CHAIN_H
#include "duel_trigger.h"
#include "reaction.h"

/* Shared with the remaining packed readers. Never place a host pointer
 * in owner_handle. The actual current card lives in the native binding. */
typedef struct {
    PcTrigger entries[48];
    u32 secondary_count;
    int depth;
    int pending;
    unsigned owner_handle;
    u32 primary_count;
    unsigned char before_chain[0x598 - 0x494];
    int chain_active, chain_step;
    int resolving, resolution_step;
    int resolution_data[3];
    int first_result, second_result, callback_step;
    int fit_flag;
    unsigned char gap[0x5cc - 0x5c4];
    PcReactions reactions;
} LegacyEvents;

typedef struct {
    void *owner;
    u32 *flags;
    int local_player;
    int (*highlight)(PcTrigger *);
    int (*dispatch)(PcTrigger *, PcTrigger *, int);
    int (*offer)(PcTrigger *, int);
} PcChain;
int pc_build_chain(LegacyEvents *events, PcChain *chain);
int pc_chain_response(PcTrigger *card, int side, LegacyEvents *events, const int controllers[2],
                      int preference, u32 *flags, int (*choose)(int, PcTrigger *),
                      void (*show)(const char *, int));
#endif
