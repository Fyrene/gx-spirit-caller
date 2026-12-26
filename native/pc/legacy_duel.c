/* Temporary link boundary to the mixed overlay build. The host modules
 * themselves have no dependency on the overlay storage manifest. */
#include "duel_commands.h"
#include "input.h"
#include "activation.h"
#include "card_action.h"
#include "board_message.h"
#include "chain.h"
#include "reaction_step.h"
#include "standby.h"
#include "main_phase.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(Ov002Duel)==0x1dc0 && sizeof(Ov002CardWord)==4, "EUR duel layout");
_Static_assert(offsetof(Ov002Duel,idle)==0x1d14 &&
               offsetof(Ov002Duel,selectionDone)==0x1d50 &&
               offsetof(Ov002Duel,selectedAction)==0x1d64, "EUR turn and selection");
_Static_assert(sizeof(PcKeys)==16 && offsetof(PcKeys,pressed)==4, "key state");

extern unsigned char gKeys[];
extern int data_ov002_022cd73c[], data_ov002_022cd744[];
extern unsigned char data_ov002_022cd968[];
extern int func_ov002_021b08a8(void);
void duel_keys_update(unsigned short held)
{
    PcKeys keys;
    memcpy(&keys,gKeys+0x50,sizeof keys);
    pc_keys_update(&keys,held);
    memcpy(gKeys+0x50,&keys,sizeof keys);
}

void func_ov002_02259774(int player, int area, int index, int action)
{
    Ov002CardWord card;
    memcpy(&card,Ov002_GetCardWord(player,area,index),sizeof card);
    int id = area <= 4 ? Ov002_GetSlotCardId(player,area+index) : (int)card.id;
    pc_select_card(&data_ov002_022cf16c,player,area,index,action,card,id);
}

int func_ov002_021b0930(void)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    switch (pc_turn_gate(duel,data_ov002_022cd73c[2],data_ov002_022cd968[0x300]&1,
                         data_ov002_022cd744)) {
    case TURN_LOCAL: func_ov002_021b08a8(); return 0;
    case TURN_WAITING: return 0;
    case TURN_COMPLETE: return 1;
    case TURN_REMOTE: fputs("Unbound remote turn\n",stderr); abort();
    }
    abort();
}

/* Context.timer from the top of each 0229a98c logical update. */
extern unsigned char data_ov002_022d0f2c[];
void duel_tick_timer(void)
{
    int timer;
    memcpy(&timer,data_ov002_022d0f2c+0xd4,sizeof timer);
    if (timer) {
        --timer;
        memcpy(data_ov002_022d0f2c+0xd4,&timer,sizeof timer);
    }
}

/* The queue keeps its own historical projection of the same card word. */
typedef struct {
    u32 id:13, side:1, pad:8, index:8, rest:2;
} Card;
_Static_assert(sizeof(Card)==sizeof(Ov002CardWord), "hand command card");
extern void Ov002_QueueHandCardDeparture(int, Card *, int, int, int, int);
void pc_queue_hand_departure(int player, Ov002CardWord *card, int flags,
                             int kind, int active, int mode)
{
    Ov002_QueueHandCardDeparture(player,(Card *)card,flags,kind,active,mode);
}

extern LegacyEvents data_ov002_022ce288;
int func_ov002_02262994(void)
{
    return pc_draw_phase(&data_ov002_022cf16c,data_ov002_022cd744,
                         &data_ov002_022ce288.pending);
}

_Static_assert(offsetof(LegacyEvents, reactions.kind) == 0x5dc &&
               offsetof(LegacyEvents, reactions.value) == 0x5fc &&
               offsetof(LegacyEvents, reactions.step) == 0x680 &&
               offsetof(LegacyEvents, reactions.player) == 0x684 &&
               offsetof(LegacyEvents, reactions.running) == 0x688 &&
               offsetof(LegacyEvents, reactions.result) == 0x68c, "EUR reaction tables");
extern void func_ov002_021b1570(int code, int index, void *data, int size);

void func_ov002_02244fe4(int kind, u32 value)
{
    int side = data_ov002_022cf16c.turnPlayer;
    if (data_ov002_022cf16c.linked && data_ov002_022cd744[side] == 2) {
        u16 words[3] = {(u16)kind, (u16)value, (u16)(value >> 16)};
        func_ov002_021b1570(9, -1, words, sizeof words);
        return;
    }
    pc_queue_reaction(&data_ov002_022ce288.reactions, side, kind, value);
}

extern int gOv002_Battle;
extern unsigned char data_ov002_022d1a9c[];
int func_ov002_022465d4(void)
{
    static const PcReactionActions actions = {0};
    int preference;
    memcpy(&preference, data_ov002_022d1a9c + 0x38, sizeof preference);
    return pc_reaction_step(&data_ov002_022ce288.reactions, data_ov002_022cd73c[1],
                            gOv002_Battle, preference, data_ov002_022cd744,
                            data_ov002_022cd968 + 0x300, &actions);
}

int func_ov002_02267fd4(void)
{
    static const StandbyActions actions = {0};
    return pc_standby_phase(data_ov002_022cd744, &data_ov002_022ce288.pending, &actions);
}

int func_ov002_02265d24(void)
{
    static const MainPhaseActions actions = {0};
    return pc_main_phase(data_ov002_022cd744, &actions);
}

extern int func_ov002_02265bd8(void);
int func_ov002_021b08a8(void)
{
    static const TurnAction phases[6] = {
        func_ov002_02265bd8, func_ov002_02262994, func_ov002_02267fd4,
        func_ov002_02265d24, NULL, NULL
    };
    return pc_run_phase(&data_ov002_022cf16c, phases, NULL);
}

int func_ov002_02259420(int player, int area, unsigned index)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    ZoneContext context = {.local=data_ov002_022cd73c[1]};
    if (duel->selectionActive && duel->selectionKind == 5) {
        int count = data_ov002_022ce288.depth;
        if (count < 1 || count > 16) {
            fputs("Invalid response chain depth\n", stderr);
            abort();
        }
        context.previous = (ReactionCard *)&data_ov002_022ce288.entries[32 + count - 1];
    }
    if (duel->selectionActive && duel->selectionKind >= 7 && duel->selectionFilter) {
        fputs("Unbound target filter in 02259420\n", stderr);
        abort();
    }
    return pc_zone_actions(player, area, index, &context);
}

_Static_assert(offsetof(LegacyEvents, owner_handle) == 0x48c &&
               offsetof(LegacyEvents, fit_flag) == 0x5c0, "EUR activation state");
typedef struct { unsigned id, fields[5]; } Record;
extern const Record *func_ov002_02257464(void *);
struct Self;
struct Self02203580;
extern int Ov002_CanActivateLastWill(struct Self *, int);
extern int func_ov002_02203580(struct Self02203580 *, int);
extern int func_ov002_021e8a18(void *, int, int);

/* Both original handlers test presence only. Never truncate a host pointer. */
static int last_will(void *card, void *context)
{
    return Ov002_CanActivateLastWill(card, context != NULL);
}
static int tribute_check(void *card, void *context)
{
    return func_ov002_02203580(card, context != NULL);
}
static int missing_fit(void *card, int side, int slot)
{
    fprintf(stderr, "Unbound fit %08x side %d slot %d\n",
            func_ov002_02257464(card)->fields[1], side, slot);
    abort();
}
static PcChain chain;
int Ov002_CanActivateEffect(void *card, void *context)
{
    PcActivation event = { chain.owner, &data_ov002_022ce288.fit_flag };
    const Record *entry = func_ov002_02257464(card);
    if (!entry)
        return 1;
    if (data_ov002_022ce288.owner_handle) {
        fprintf(stderr, "Unbound packed activation owner\n");
        abort();
    }
    PcActivationCheck check = NULL;
    PcSlotCheck fits = NULL;
    switch (entry->fields[2]) {
    case 0: break;
    case 0x02201614: check = last_will; break;
    case 0x02203580: check = tribute_check; break;
    default:
        fprintf(stderr, "Unbound activation %08x\n", entry->fields[2]);
        abort();
    }
    switch (entry->fields[1]) {
    case 0: break;
    case 0x021e8a18: fits = func_ov002_021e8a18; break;
    default: fits = missing_fit; break;
    }
    return pc_can_activate(&data_ov002_022cf16c, &event, card, context, check, fits);
}

_Static_assert(offsetof(LegacyEvents, reactions.blocked) == 0x5d8, "EUR reaction lock");
void func_ov002_021b12bc(void)
{
    static const PcCardActions actions = {.field_effect=pc_field_effect};
    pc_card_action(&data_ov002_022cf16c, &data_ov002_022ce288.reactions.blocked, &actions);
}

_Static_assert(sizeof(PcTrigger) == 24 && offsetof(LegacyEvents, entries[32]) == 0x300 &&
               offsetof(LegacyEvents, secondary_count) == 0x480 &&
               offsetof(LegacyEvents, primary_count) == 0x490, "EUR effect lists");
extern int Ov002_FindCopyByCardId(int player, u32 id);
extern void func_ov002_021b1570(int, int, void *, int);
void func_ov002_021e2e80(int mode, u32 packed, int index, u32 value)
{
    LegacyEvents *events = &data_ov002_022ce288;
    Ov002Duel *duel = &data_ov002_022cf16c;
    if ((index >> 1) == 0)
        index = (u16)Ov002_FindCopyByCardId(packed >> 31, (u16)packed);
    if (!(u16)packed)
        return;
    if (duel->linked && data_ov002_022cd744[duel->turnPlayer] == 2) {
        u16 message[] = {mode, packed, packed >> 16, value, value >> 16, index};
        func_ov002_021b1570(20, -1, message, sizeof message);
        return;
    }
    if (pc_insert_trigger(events->entries + (mode ? 32 : 0), mode ? 16 : 48,
                          mode ? &events->secondary_count : &events->primary_count,
                          mode, packed, index, value) == PC_FULL) {
        fputs("Invalid effect list size\n", stderr);
        abort();
    }
}

extern char data_ov002_022d1910[];
extern void duel_close_effect(void *);
int func_ov002_022b809c(char *owner, int mode, int value)
{
    BoardCard cursor[2];
    memcpy(cursor, data_ov002_022d1910 + 0x90, sizeof cursor);
    pc_set_message((BoardMessage *)owner, mode, value, cursor, duel_close_effect);
    return 1;
}

_Static_assert(offsetof(LegacyEvents, chain_active)==0x598, "EUR effect dispatch");
int func_ov002_021e71a4(void)
{
    LegacyEvents *events = &data_ov002_022ce288;
    if (!pc_promote_triggers(events->entries, &events->primary_count,
                             &events->secondary_count, &events->chain_active,
                             &events->chain_step)) {
        fputs("Invalid pending trigger count\n", stderr);
        abort();
    }
    return 1;
}

/* 02257db4 tests handler identity without ever calling the ARM address. */
static int highlight_trigger(PcTrigger *self)
{
 if (self->mode == 0 || self->mode == 3) return 0;
 const Record *record = func_ov002_02257464(self);
 if (record) {
  switch (record->fields[3]) {
  case 0x021f4a84: case 0x021f4df4: case 0x021f634c: case 0x021f781c:
  case 0x021f8760: case 0x021f980c: case 0x021facbc: case 0x021f9434:
   return 1;
  }
  switch (self->id) {
  case 0x1147: case 0x1181: case 0x16c1: case 0x16f8: case 0x16f9:
  case 0x17c5: case 0x18e0: case 0x18ec: case 0x19cb: case 0x1a28: case 0x1a58:
   return 1;
  case 0x10d6: case 0x16cd: case 0x1a61:
   return 1;
  case 0x13c7: case 0x188f:
   if (self->kind == 0x16) return 1;
   break;
  case 0x1503:
   if (self->kind != 5) return 1;
   break;
  case 0x15d0:
   if (self->kind != 0xf) return 1;
   break;
  case 0x17d5: case 0x1817:
   if (self->kind == 2) return 1;
   break;
  case 0x11cf: case 0x17d7: case 0x17d8:
   if (self->kind == 5) return 1;
   break;
  case 0x19d3:
   if (self->kind == 0xf) return 1;
   break;
  case 0x1a6d: case 0x1a6e: case 0x1a6f: case 0x1b4c: case 0x1b4d: case 0x1b4e:
   if (self->value == 0) return 1;
   break;
  }
 }
 return 0;
}

struct S0223fd2c;
extern int func_ov002_0223fd2c(struct S0223fd2c *);
static int dispatch_trigger(PcTrigger *card, PcTrigger *previous, int second)
{
    const Record *record = func_ov002_02257464(card);
    unsigned handler = record ? record->fields[3 + second] : 0;
    switch (handler) {
    case 0: return 1;
    case 0x0223fd2c:
        if ((card->rest[0] >> 8) >= 8) {
            fputs("Invalid trigger result cursor\n",stderr);
            abort();
        }
        return func_ov002_0223fd2c((struct S0223fd2c *)card);
    default:
        fprintf(stderr,"Unbound chain callback %08x for %u, previous %u\n",
                handler,card->id,previous ? previous->id : 0);
        abort();
    }
}

_Static_assert(offsetof(LegacyEvents,resolving)==0x5a0 &&
               offsetof(LegacyEvents,callback_step)==0x5bc &&
               offsetof(LegacyEvents,reactions.reserved)==0x67c, "EUR chain steps");
static int offer_response(PcTrigger *card, int side)
{
    int preference;
    memcpy(&preference,data_ov002_022d1a9c+0x38,sizeof preference);
    return pc_chain_response(card,side,&data_ov002_022ce288,data_ov002_022cd744,
                             preference,chain.flags,NULL,NULL);
}

int func_ov002_021e3dac(void)
{
    chain.flags = (u32 *)(data_ov002_022cd968 + 0x300);
    chain.local_player = data_ov002_022cd73c[1];
    chain.highlight = highlight_trigger;
    chain.dispatch = dispatch_trigger;
    chain.offer = offer_response;
    return pc_build_chain(&data_ov002_022ce288,&chain);
}

int func_ov002_02257d94(void *card)
{
    const Record *record = func_ov002_02257464(card);
    return record && record->fields[0];
}

int pc_target_fits(PcTrigger *card, int side, int slot)
{
    const Record *record = func_ov002_02257464(card);
    int result = 1;
    if (record && record->fields[1]) {
        data_ov002_022ce288.fit_flag = 1;
        if (data_ov002_022cf16c.players[side & 1].slots[slot].flags & 4)
            result = 0;
        else if (record->fields[1] == 0x021e8a18)
            result = func_ov002_021e8a18(card,side,slot);
        else result = missing_fit(card,side,slot);
    }
    data_ov002_022ce288.fit_flag = 0;
    return result;
}

extern void func_ov002_0226af38(int,int,int);
int pc_resolve_effect(PcTrigger *card, PcTrigger *previous)
{
    if (card->flag5 && card < &data_ov002_022ce288.entries[47] && card[1].id == 0x1975) {
        if (!card->flag2) func_ov002_0226af38(1-card->side,1,1);
        card->flag3 = 1;
        return 0;
    }
    const Record *record = func_ov002_02257464(card);
    if (!record || !record->fields[0]) return 0;
    if (record->fields[0] == 0x02210104) return pc_life_effect(card);
    fprintf(stderr,"Unbound effect %08x card %u previous %u\n",
            record->fields[0],card->id,previous ? previous->id : 0);
    abort();
}

int func_ov002_021e4ba8(void)
{
    return pc_resolve_chain(&data_ov002_022ce288,&chain);
}
