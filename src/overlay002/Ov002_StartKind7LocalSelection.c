#include "game/ov002_turn.h"
#include "game/ov002_ai.h"
#include "game/ov002_field_selection.h"

#ifdef GX_DIRECT
void Ov002_StartKind7LocalSelection(int filter) {
#else
void Ov002_StartKind7LocalSelection(Ov002AiFilter filter) {
#endif
    DUEL.selectionKind = 7;
    DUEL.selectionFilter = (int)filter;
    DUEL.actionRunning = 0;
    DUEL.selectionDone = 0;
    DUEL.selectionPlayer = DUEL_INFO.localPlayer;
    DUEL.selectionCard = 0;
}
