/* EUR 02210104. All signed changes are computed before either player's
 * commands are queued. Damage precedes recovery, including when mirrored. */
#include "chain.h"

extern void func_ov002_0220eb00(void *,int *);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_DealEffectDamage(void *,int,int);
extern void Ov002_QueueGainLifePoints(int,int);

int pc_life_effect(PcTrigger *card)
{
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
