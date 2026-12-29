/* EUR 02210104. All signed changes are computed before either player's
 * commands are queued. Damage precedes recovery, including when mirrored. */
#include "chain.h"

extern void Ov002_ComputeEffectLifePointChanges(void *,int *);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
#include "links/trigger_actions.h"
extern void Ov002_QueueGainLifePoints(int,int);

/* Original callers forward an unused second argument. Keep the native
 * trigger pointer intact, including across calls from other resolvers. */
int Ov002_ResolveLifePointChanges(PcTrigger *card, int unused)
{
    (void)unused;
    int changes[2];
    int side = card->side;
    int other = side ^ 1;
    Ov002_ComputeEffectLifePointChanges(card,changes);
    Ov002_BeginEventGroup();
    if (changes[other] < 0) Ov002_DealEffectDamage(card,other,-changes[other]);
    if (changes[side] < 0) Ov002_DealEffectDamage(card,side,-changes[side]);
    if (changes[side] > 0) Ov002_QueueGainLifePoints(side,changes[side]);
    if (changes[other] > 0) Ov002_QueueGainLifePoints(other,changes[other]);
    Ov002_EndEventGroup();
    return 0;
}

int pc_life_effect(PcTrigger *card)
{
    return Ov002_ResolveLifePointChanges(card, 0);
}
