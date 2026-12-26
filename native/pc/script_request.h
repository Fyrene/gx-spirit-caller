#pragma once
#include <stdint.h>

typedef struct {
    char pad[12];
    int a;
    short b, pad12;
    unsigned short mode:4, flag:1;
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
enum { PC_REQUEST_COUNT=144, PC_SCRIPT_PATHS=69 };
typedef struct { Request entries[PC_REQUEST_COUNT]; short end,start; } Requests;

int pc_submit_request(Requests *, const Request *, void (*release)(void *));
void pc_upload_request(PcRequestTarget *, void *);
int pc_cancel_request(Requests *, const Query *);
const Request *pc_pending_request(const Requests *, unsigned);
int LoadQueue_Run(int mode);
int pc_load_queue(Requests *, int mode);
int func_02022b74(Request *);
int func_02022d54(Query *);
const Request *duel_pending(unsigned);
