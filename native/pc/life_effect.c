/* EUR 02210104. All signed changes are computed before either player's
 * commands are queued. Damage precedes recovery, including when mirrored. */
#include "chain.h"

extern void func_ov002_0220eb00(void *,int *);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
#include "links/trigger_actions.h"
extern void Ov002_QueueGainLifePoints(int,int);

/* Original callers forward an unused second argument. Keep the native
 * trigger pointer intact, including across calls from other resolvers. */
int func_ov002_02210104(PcTrigger *card, int unused)
{
    (void)unused;
    int changes[2];
    int side = card->side;
    int other = side ^ 1;
    func_ov002_0220eb00(card,changes);
    func_ov002_021e2b3c();
    if (changes[other] < 0) Ov002_DealEffectDamage(card,other,-changes[other]);
    if (changes[side] < 0) Ov002_DealEffectDamage(card,side,-changes[side]);
    if (changes[side] > 0) Ov002_QueueGainLifePoints(side,changes[side]);
    if (changes[other] > 0) Ov002_QueueGainLifePoints(other,changes[other]);
    func_ov002_021e2c5c();
    return 0;
}

int pc_life_effect(PcTrigger *card)
{
    return func_ov002_02210104(card, 0);
}
