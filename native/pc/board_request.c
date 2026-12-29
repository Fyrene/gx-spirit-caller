#include "board_message.h"
#include "script_lifecycle.h"
void pc_close_board_effect(void *slot) { Script_Close(slot); }
int Ov002_StartDuelEffect(BoardMessage *owner, int mode, int value) {
    return pc_board_request(owner, mode, value, pc_close_board_effect);
}
