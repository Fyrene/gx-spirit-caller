#pragma once

typedef struct { unsigned type; void *ptr; const void *unk; } PcScriptEntry;
typedef struct {
    unsigned flag0:1, events:1, rest:30;
    unsigned *script;
    int unk8;
    void (*callback)(void *);
    void *arg;
    int count;
    PcScriptEntry entries[128];
} PcScriptSlot;

typedef struct {
    int state, current, users;
    int options[3];
    int sizes[7];
    PcScriptSlot slots[8];
} PcScriptPlayer;

typedef int (*PcScriptOperation)(void *);
typedef struct {
    PcScriptOperation update[7], draw[7];
    int (*close)(PcScriptSlot *);
    int (*start)(PcScriptSlot *);
    int (*pause)(PcScriptSlot *);
    const void *(*reference)(const void *);
} PcScriptOps;

int pc_update_scripts(PcScriptPlayer *,const PcScriptOps *);
int pc_draw_scripts(PcScriptPlayer *,const PcScriptOps *);
int Script_IsOpen(const PcScriptSlot *);
