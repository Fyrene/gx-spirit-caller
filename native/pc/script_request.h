#pragma once
#include <stdint.h>

typedef struct {
    char pad[12];
    int a;
    short b, pad12;
    unsigned short mode:4, flag:1, palette_slot:3;
    unsigned short x:7, y:7; /* queued BG origin in tiles */
} PcRequestTarget;

typedef struct {
    int type;
    signed char name[32];
    int a, b;
    PcRequestTarget *sub;
    void (*callback)(void *);
    void *arg, *data;
} Request;
typedef struct { int type; void *id; int mode; } Query;
/* BoardPath has 69 names. The recipe preview registers one path for
 * each main, side and fusion card (80 + 15 + 30). */
enum { PC_REQUEST_COUNT=144, PC_SCRIPT_PATHS=125 };
int Script_SetPath(int index, void *path);
void *duel_path_at(unsigned index);
typedef struct { Request entries[PC_REQUEST_COUNT]; short end,start; } Requests;

int pc_submit_request(Requests *, const Request *, void (*release)(void *));
void pc_upload_request(PcRequestTarget *, void *);
int pc_cancel_request(Requests *, const Query *);
const Request *pc_pending_request(const Requests *, unsigned);
int LoadQueue_Run(int mode);
int pc_load_queue(Requests *, int mode);
int LoadQueue_AddOrReplace(Request *);
int LoadQueue_CancelParts(Query *);
const Request *duel_pending(unsigned);
