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
    u32 list_start;
    u16 list_ring[128];
    int chain_active, chain_step;
    int resolving, resolution_step;
    union {
        struct { int result, target, attempt; };
        struct { int ritual_step, ritual_remaining, ritual_minimum; };
    };
    int first_result, second_result, callback_step;
    int fit_flag;
    int immunity_blocked;
    unsigned char gap[0x5cc - 0x5c8];
    PcReactions reactions;
    int reserved690, reply_step, reply_chain;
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
void pc_chain_prompt(char text[REACTION_TEXT_SIZE], PcTrigger *card, int available);
int pc_chain_response(PcTrigger *card, int side, LegacyEvents *events, const int controllers[2],
                      int preference, u32 *flags, int (*choose)(int, PcTrigger *),
                      void (*show)(const char *, int));
int pc_resolve_chain(LegacyEvents *events, PcChain *chain);
int pc_target_fits(PcTrigger *card, int side, int index);
int pc_resolve_effect(PcTrigger *card, PcTrigger *previous);
int pc_target_present(const Ov002Duel *, const PcTrigger *, unsigned, int *, const u16 *);
int pc_life_effect(PcTrigger *card);
int Ov002_ResolveLifePointChanges(PcTrigger *, int);
#endif
