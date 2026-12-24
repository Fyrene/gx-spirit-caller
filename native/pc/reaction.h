#ifndef GX_PC_REACTION_H
#define GX_PC_REACTION_H
#include "duel.h"

enum { REACTION_LIMIT = 32 };
typedef struct {
    int active, batches;
    u32 count;
    int blocked;
    u8 kind[REACTION_LIMIT];
    u32 value[REACTION_LIMIT];
    int reserved;
    int step, player, running, result;
} PcReactions;

void pc_queue_reaction(PcReactions *queue, int turn_player, int kind, u32 value);
void pc_next_responder(PcReactions *queue, int turn_player);
unsigned pc_reaction_payload(const PcReactions *queue, u16 words[1 + 3 * REACTION_LIMIT]);
enum { REACTION_TEXT_SIZE = 256 };
int pc_reaction_prompt(char text[REACTION_TEXT_SIZE], const PcReactions *queue,
                       int local, int turn, int battle, int available);
#endif
