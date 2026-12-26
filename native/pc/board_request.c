#include "board_message.h"
#include "script_lifecycle.h"
#include <string.h>

extern char data_ov002_022d1910[];
static void close_effect(void *slot) { Script_Close(slot); }

/* 022b809c. The source cursor is packed. The destination owns two
 * host script pointers before the message state. */
int func_ov002_022b809c(BoardMessage *owner, int mode, int value) {
    BoardCard cursor[2];
    memcpy(cursor, data_ov002_022d1910 + 0x90, sizeof cursor);
    pc_set_message(owner, mode, value, cursor, close_effect);
    return 1;
}
