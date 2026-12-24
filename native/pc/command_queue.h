#ifndef GX_PC_COMMAND_QUEUE_H
#define GX_PC_COMMAND_QUEUE_H
#include "duel.h"

typedef struct { u16 number, kind, id, flags; } PcCommand;
typedef struct {
    PcCommand current, entries[256];
    u32 count;
    int active, next, other;
} PcCommandQueue;
typedef struct {
    int (*receive)(void);
    void (*send)(int type, int recipient, void *entry, int bytes);
} PcCommandLink;
int pc_run_queue(Ov002Duel *duel, PcCommandQueue *queue, u8 *flags, int mode,
                 const PcCommandLink *link);
#endif
