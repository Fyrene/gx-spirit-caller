#include "summon.h"
#include "game/ov002_duel.h"
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_IsBattlePhaseAllowed(int player);
extern int Ov002_AiIsBattleResistantMonster(int a);
extern int Ov002_PassesAttackRestrictions(int player, int index, int check);
extern int Ov002_GetSlotAttack(int a, int b);
int Ov002_AiAtRiskOfLethalAttack(int player) {
    int count;
    int i;
    const Ov002Player *own = &gOv002_Duel.players[player & 1];
    const Ov002Player *other = &gOv002_Duel.players[(1 - player) & 1];
    count = Ov002_CountMonstersWithFilters((1 - player), 1, 1);
    count = count + 1 - Ov002_CountMonsters(player);
    if (Ov002_IsBattlePhaseAllowed((1 - player)) == 0)
        return 0;
    if (count <= 0)
        return 0;
    for (i = 0; i < 5; i++) {
        if (Ov002_AiIsBattleResistantMonster(own->slots[i].card.id) != 0)
            return 0;
    }
    for (i = 0; i < 5; i++) {
        if (other->slots[i].card.id != 0 && other->slots[i].value == 0) {
            if (Ov002_PassesAttackRestrictions((1 - player), i, 1) != 0) {
                if (own->lifePoints <= Ov002_GetSlotAttack((1 - player), i))
                    return 1;
            }
        }
    }
    return 0;
}
