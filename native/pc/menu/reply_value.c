#include "game/ov002_duel.h"
#include "reply_value.h"

u16 Ov002_GetSecondReplyValue(void) {
    return gOv002_Duel.replyValues[1];
}
