#include "inbox.h"
int Link_Receive(int channel, void *destination);
int Link_IsConnected(void);
int func_ov002_021ae754(void);

/* 021b15ec, including the channel-5 receive and link-state thunks.
 * 021b1ce0 reads duel.linkEnded, a word, not a host pointer. */
int func_ov002_021b15ec(void) {
    PcDuelInbox *inbox = &data_ov002_022cd968;
    if (inbox->flags & 1)
        return 1;
    inbox->command = 0;
    unsigned size = Link_Receive(5, inbox);
    if (size == 0) {
        if (!Link_IsConnected() || data_ov002_022cf16c.linkEnded) {
            data_ov002_022cf16c.linkEnded = 1;
            return 0;
        }
        return 1;
    }
    return pc_receive_duel_packet(size, func_ov002_021ae754);
}
