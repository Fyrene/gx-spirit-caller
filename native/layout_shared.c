#include "game/ov002_card_tables.h"
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"
#include "game/ov011_core.h"
const unsigned sizes[] = {
    sizeof(CardEffect),sizeof(CardFunctionEntry),sizeof(CardListEntry),
    sizeof(Ov002Duel),sizeof(Ov002Battle),sizeof(MapScene),sizeof(RouteFinder),
    sizeof(GraphicsLoadRequest),sizeof(People),sizeof(Story),sizeof(WalkGrid)
};
