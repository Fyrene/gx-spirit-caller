#include "inbox.h"
int Link_Receive(int channel, void *destination);
int Link_IsConnected(void);
int Ov002_ShowResultPrompt(void);

/* 021b15ec, including the channel-5 receive and link-state thunks.
 * 021b1ce0 reads duel.linkEnded, a word, not a host pointer. */
int Ov002_ReceiveLinkMessage(void) {
    PcDuelInbox *inbox = &gOv002_LinkBuffer;
    if (inbox->flags & 1)
        return 1;
    inbox->command = 0;
    unsigned size = Link_Receive(5, inbox);
    if (size == 0) {
        if (!Link_IsConnected() || gOv002_Duel.linkEnded) {
            gOv002_Duel.linkEnded = 1;
            return 0;
        }
        return 1;
    }
    return pc_receive_duel_packet(size, Ov002_ShowResultPrompt);
}
