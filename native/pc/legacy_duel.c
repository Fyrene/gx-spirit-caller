/* Temporary link boundary to the mixed overlay build. The host modules
 * themselves have no dependency on the overlay storage manifest. */
#include "duel_commands.h"
#include "input.h"
#include "activation.h"
#include "card_action.h"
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

extern int gOv002_DuelInfo[], gOv002_PlayerTypes[];
extern unsigned char gOv002_LinkBuffer[];
extern int Ov002_RunTurnStep(void);
void Ov002_RecordSelectedAction(int player, int area, int index, int action)
{
    Ov002CardWord card;
    memcpy(&card,Ov002_GetCardWord(player,area,index),sizeof card);
    int id = area <= 4 ? Ov002_GetSlotCardId(player,area+index) : (int)card.id;
    pc_select_card(&gOv002_Duel,player,area,index,action,card,id);
}

int Ov002_RunDuelPlayStep(void)
{
    Ov002Duel *duel = &gOv002_Duel;
    switch (pc_turn_gate(duel,gOv002_DuelInfo[2],gOv002_LinkBuffer[0x300]&1,
                         gOv002_PlayerTypes)) {
    case TURN_LOCAL: Ov002_RunTurnStep(); return 0;
    case TURN_WAITING: return 0;
    case TURN_COMPLETE: return 1;
    case TURN_REMOTE: fputs("Unbound remote turn\n",stderr); abort();
    }
    abort();
}

extern LegacyEvents gOv002_Chain;
int Ov002_RunDrawPhase(void)
{
    return pc_draw_phase(&gOv002_Duel,gOv002_PlayerTypes,
                         &gOv002_Chain.pending);
}

_Static_assert(offsetof(LegacyEvents, reactions.kind) == 0x5dc &&
               offsetof(LegacyEvents, reactions.value) == 0x5fc &&
               offsetof(LegacyEvents, reactions.step) == 0x680 &&
               offsetof(LegacyEvents, reactions.player) == 0x684 &&
               offsetof(LegacyEvents, reactions.running) == 0x688 &&
               offsetof(LegacyEvents, reactions.result) == 0x68c, "EUR reaction tables");
extern void Ov002_SendLinkMessage(int code, int index, void *data, int size);

void Ov002_RecordEvent(int kind, u32 value)
{
    int side = gOv002_Duel.turnPlayer;
    if (gOv002_Duel.linked && gOv002_PlayerTypes[side] == 2) {
        u16 words[3] = {(u16)kind, (u16)value, (u16)(value >> 16)};
        Ov002_SendLinkMessage(9, -1, words, sizeof words);
        return;
    }
    pc_queue_reaction(&gOv002_Chain.reactions, side, kind, value);
}

extern int gOv002_Battle;
extern unsigned char gOv002_ActionMenu[];
int Ov002_RunEventReplies(void)
{
    static const PcReactionActions actions = {0};
    int preference;
    memcpy(&preference, gOv002_ActionMenu + 0x38, sizeof preference);
    return pc_reaction_step(&gOv002_Chain.reactions, gOv002_DuelInfo[1],
                            gOv002_Battle, preference, gOv002_PlayerTypes,
                            gOv002_LinkBuffer + 0x300, &actions);
}

int Ov002_RunStandbyPhase(void)
{
    static const StandbyActions actions = {0};
    return pc_standby_phase(gOv002_PlayerTypes, &gOv002_Chain.pending, &actions);
}

int Ov002_RunMainAndBattlePhases(void)
{
    static const MainPhaseActions actions = {0};
    return pc_main_phase(gOv002_PlayerTypes, &actions);
}

extern int Ov002_StartTurn(void);
int Ov002_RunTurnStep(void)
{
    static const TurnAction phases[6] = {
        Ov002_StartTurn, Ov002_RunDrawPhase, Ov002_RunStandbyPhase,
        Ov002_RunMainAndBattlePhases, NULL, NULL
    };
    return pc_run_phase(&gOv002_Duel, phases, NULL);
}

_Static_assert(offsetof(LegacyEvents, owner_handle) == 0x48c &&
               offsetof(LegacyEvents, fit_flag) == 0x5c0, "EUR activation state");
typedef struct { unsigned id, fields[5]; } Record;
extern const Record *Ov002_FindEffectRecord(void *);
struct Self;
struct Self02203580;
extern int Ov002_CanActivateLastWill(struct Self *, int);
extern int Ov002_CanActivateSelfTributeOrMarkedRecovery(struct Self02203580 *, int);
extern int fit_Ov002_FitsSlotEquipTarget(void *, int, int);

/* Both original handlers test presence only. Never truncate a host pointer. */
static int last_will(void *card, void *context)
{
    return Ov002_CanActivateLastWill(card, context != NULL);
}
static int tribute_check(void *card, void *context)
{
    return Ov002_CanActivateSelfTributeOrMarkedRecovery(card, context != NULL);
}
static int missing_fit(void *card, int side, int slot)
{
    fprintf(stderr, "Unbound fit %08x side %d slot %d\n",
            Ov002_FindEffectRecord(card)->fields[1], side, slot);
    abort();
}
static PcChain chain;
int Ov002_CanActivateEffect(void *card, void *context)
{
    PcActivation event = { chain.owner, &gOv002_Chain.fit_flag };
    const Record *entry = Ov002_FindEffectRecord(card);
    if (!entry)
        return 1;
    if (gOv002_Chain.owner_handle) {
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
    case 0x021e8a18: fits = fit_Ov002_FitsSlotEquipTarget; break;
    default: fits = missing_fit; break;
    }
    return pc_can_activate(&gOv002_Duel, &event, card, context, check, fits);
}

_Static_assert(offsetof(LegacyEvents, reactions.blocked) == 0x5d8, "EUR reaction lock");
void Ov002_DispatchSelectedAction(void)
{
    static const PcCardActions actions = {.field_effect=pc_field_effect};
    pc_card_action(&gOv002_Duel, &gOv002_Chain.reactions.blocked, &actions);
}


/* 02257db4 tests handler identity without ever calling the ARM address. */
static int highlight_trigger(PcTrigger *self)
{
 if (self->mode == 0 || self->mode == 3) return 0;
 const Record *record = Ov002_FindEffectRecord(self);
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
extern int Ov002_ChooseOpponent(struct S0223fd2c *);
static int dispatch_trigger(PcTrigger *card, PcTrigger *previous, int second)
{
    const Record *record = Ov002_FindEffectRecord(card);
    unsigned handler = record ? record->fields[3 + second] : 0;
    switch (handler) {
    case 0: return 1;
    case 0x0223fd2c:
        if ((card->rest[0] >> 8) >= 8) {
            fputs("Invalid trigger result cursor\n",stderr);
            abort();
        }
        return Ov002_ChooseOpponent((struct S0223fd2c *)card);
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
    memcpy(&preference,gOv002_ActionMenu+0x38,sizeof preference);
    return pc_chain_response(card,side,&gOv002_Chain,gOv002_PlayerTypes,
                             preference,chain.flags,NULL,NULL);
}

int Ov002_BuildChain(void)
{
    chain.flags = (u32 *)(gOv002_LinkBuffer + 0x300);
    chain.local_player = gOv002_DuelInfo[1];
    chain.highlight = highlight_trigger;
    chain.dispatch = dispatch_trigger;
    chain.offer = offer_response;
    return pc_build_chain(&gOv002_Chain,&chain);
}

int Ov002_HasResolveEffectHandler(void *card)
{
    const Record *record = Ov002_FindEffectRecord(card);
    return record && record->fields[0];
}

int pc_target_fits(PcTrigger *card, int side, int slot)
{
    const Record *record = Ov002_FindEffectRecord(card);
    int result = 1;
    if (record && record->fields[1]) {
        gOv002_Chain.fit_flag = 1;
        if (gOv002_Duel.players[side & 1].slots[slot].flags & 4)
            result = 0;
        else if (record->fields[1] == 0x021e8a18)
            result = fit_Ov002_FitsSlotEquipTarget(card,side,slot);
        else result = missing_fit(card,side,slot);
    }
    gOv002_Chain.fit_flag = 0;
    return result;
}

extern void Ov002_RequestRandomDiscard(int,int,int);
int pc_resolve_effect(PcTrigger *card, PcTrigger *previous)
{
    if (card->flag5 && card < &gOv002_Chain.entries[47] && card[1].id == 0x1975) {
        if (!card->flag2) Ov002_RequestRandomDiscard(1-card->side,1,1);
        card->flag3 = 1;
        return 0;
    }
    const Record *record = Ov002_FindEffectRecord(card);
    if (!record || !record->fields[0]) return 0;
    if (record->fields[0] == 0x02210104) return pc_life_effect(card);
    fprintf(stderr,"Unbound effect %08x card %u previous %u\n",
            record->fields[0],card->id,previous ? previous->id : 0);
    abort();
}

int Ov002_ResolveChain(void)
{
    return pc_resolve_chain(&gOv002_Chain,&chain);
}
