#pragma once
#include "../duel.h"
#include <stddef.h>
typedef struct {
    u16 command;
    u16 payload[383];
    u32 flags;
} PcDuelInbox;
_Static_assert(offsetof(PcDuelInbox, flags) == 0x300, "EUR link status follows packet");
extern PcDuelInbox data_ov002_022cd968;
int func_ov002_021b15ec(void);
int pc_receive_duel_packet(unsigned bytes, int (*begin)(void));
