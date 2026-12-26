#include "dispatch.h"
#include "resolve/adapter.h"
#include "trigger_actions.h"
#include "summon.h"
#include "effects/effects.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define GX_RESOLVE(name) int pc_call_##name(PcTrigger *);
#define GX_CHAIN(name) int pc_call_##name(PcTrigger *, PcTrigger *);
#include "resolve/registry.inc"
#undef GX_RESOLVE
#undef GX_CHAIN

#define GX_PHASE(role, name) int pc_call_##name(PcTrigger *);
#define GX_PREVIOUS(name) int pc_call_##name(PcTrigger *, PcTrigger *);
#define GX_CHOICE_LINK(name) GX_PREVIOUS(name)
#include "resolve/phases.inc"
#undef GX_PREVIOUS
#undef GX_CHOICE_LINK
#undef GX_PHASE

void func_ov002_0226af38(int, int, int);
int func_ov002_0220e988(PcTrigger *, PcTrigger *);
struct S0223fd2c;
int func_ov002_0223fd2c(struct S0223fd2c *);

static _Noreturn void unbound(const char *phase, int handler, PcTrigger *card, PcTrigger *previous) {
    fprintf(stderr, "Unbound %s handler %d for %u, previous %u\n", phase, handler, card->id,
            previous ? previous->id : 0);
    abort();
}

_Noreturn void pc_missing_link(const char *resolver) {
    fprintf(stderr, "%s requires a previous link\n", resolver);
    abort();
}

_Noreturn void pc_bad_effect_id(const char *resolver, unsigned id) {
    fprintf(stderr, "%s cannot resolve card %04x\n", resolver, id);
    abort();
}

_Noreturn void pc_bad_target(const char *field, unsigned value) {
    fprintf(stderr, "Invalid trigger %s (%u)\n", field, value);
    abort();
}

/* 02257c54 and 02257ca8 use the same two trigger arguments, but a
   different column of the EUR card table. Missing records are allowed
   by the game. A present record without a ported callback must stop. */
int pc_chain_dispatch(PcTrigger *card, PcTrigger *previous, int second) {
    const PcEffect *e = func_ov002_02257464(card);
    if (!e)
        return 1;
    if (!second) {
        if (e->start == Start_None)
            return 1;
        if (e->start == Start_func_ov002_021f49d0)
            return func_ov002_021f49d0(card);
        if (e->start == Start_func_ov002_021f4a84)
            return func_ov002_021f4a84(card, previous);
        if (e->start == Start_func_ov002_021f634c)
            return func_ov002_021f634c(card, previous);
        switch (e->start) {
#define GX_PHASE(role, name) GX_##role(name)
#define GX_Start(name) case Start_##name: return pc_call_##name(card);
#define GX_Choose(name)
#define GX_PREVIOUS(name) case Start_##name: return pc_call_##name(card, previous);
#define GX_CHOICE_LINK(name)
#include "resolve/phases.inc"
#undef GX_PREVIOUS
#undef GX_CHOICE_LINK
#undef GX_Start
#undef GX_Choose
#undef GX_PHASE
        default: unbound("start", e->start, card, previous);
        }
    }
    switch (e->choose) {
#define GX_PHASE(role, name) GX_##role(name)
#define GX_Start(name)
#define GX_Choose(name) case Choose_##name: return pc_call_##name(card);
#define GX_PREVIOUS(name)
#define GX_CHOICE_LINK(name) case Choose_##name: return pc_call_##name(card, previous);
#include "resolve/phases.inc"
#undef GX_PREVIOUS
#undef GX_CHOICE_LINK
#undef GX_Start
#undef GX_Choose
#undef GX_PHASE
    case Choose_None:
        return 1;
    case Choose_func_ov002_0223fd2c:
        if (card->target_base >= 8) {
            fputs("Invalid trigger result cursor\n", stderr);
            abort();
        }
        return func_ov002_0223fd2c((struct S0223fd2c *)card);
    default:
        unbound("choice", e->choose, card, previous);
    }
}

int pc_target_fits(PcTrigger *card, int side, int slot) {
    return func_ov002_0225764c(card, side, slot);
}

/* 02257cfc reads the following trigger only for a chained effect. */
int pc_resolve_effect(PcTrigger *card, PcTrigger *previous) {
    if (card->flag5 && card != &data_ov002_022ce288.entries[47] && card[1].id == 0x1975) {
        if (!card->flag2)
            func_ov002_0226af38(1 - card->side, 1, 1);
        card->flag3 = 1;
        return 0;
    }
    const PcEffect *e = func_ov002_02257464(card);
    if (!e || e->resolve == Resolve_None)
        return 0;
    switch (e->resolve) {
#define GX_RESOLVE(name) case Resolve_##name: return pc_call_##name(card);
#define GX_CHAIN(name) case Resolve_##name: return pc_call_##name(card, previous);
#include "resolve/registry.inc"
#undef GX_RESOLVE
#undef GX_CHAIN
    case Resolve_func_ov002_022157e4: return func_ov002_022157e4(card);
    case Resolve_func_ov002_0220e75c: return func_ov002_0220e75c(card);
    case Resolve_func_ov002_022123fc: return func_ov002_022123fc(card);
    case Resolve_Ov002_ResolveBlastHeldByATribute: return Ov002_ResolveBlastHeldByATribute(card);
    case Resolve_Ov002_ResolveGrandConvergence: return Ov002_ResolveGrandConvergence(card);
    case Resolve_Ov002_ResolveCounterCleaner: return Ov002_ResolveCounterCleaner(card);
    case Resolve_Ov002_ResolveEternalDread: return Ov002_ResolveEternalDread(card);
    case Resolve_Ov002_ResolveFeatherShot: return Ov002_ResolveFeatherShot(card);
    case Resolve_func_ov002_0221af10: return func_ov002_0221af10(card);
    case Resolve_func_ov002_02227ce8: return func_ov002_02227ce8(card);
    case Resolve_func_ov002_02212c64: return func_ov002_02212c64(card);
    case Resolve_func_ov002_02218068: return func_ov002_02218068(card);
    case Resolve_func_ov002_02210104: return pc_life_effect(card);
    case Resolve_func_ov002_0220e988: return func_ov002_0220e988(card, previous);
    default: unbound("resolution", e->resolve, card, previous);
    }
}
