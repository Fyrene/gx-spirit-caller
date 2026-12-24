/* Temporary link boundary to the mixed overlay build. The host modules
 * themselves have no dependency on the overlay storage manifest. */
#include "duel_commands.h"
#include "input.h"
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

typedef struct {
    unsigned char reserved[0x488];
    int pending;
    unsigned char gap[0x5cc - 0x48c];
    PcReactions reactions;
} LegacyEvents;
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
        int count;
        unsigned char *events = (unsigned char *)&data_ov002_022ce288;
        memcpy(&count, events + 0x484, sizeof count);
        if (count < 1 || count > 16) {
            fputs("Invalid response chain depth\n", stderr);
            abort();
        }
        context.previous = (ReactionCard *)(events + 0x300 + (count-1)*sizeof(ReactionCard));
    }
    if (duel->selectionActive && duel->selectionKind >= 7 && duel->selectionFilter) {
        fputs("Unbound target filter in 02259420\n", stderr);
        abort();
    }
    return pc_zone_actions(player, area, index, &context);
}
