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

typedef struct {
    unsigned *pc;
    int timer;
    short values[32];
    unsigned *active[4];
    unsigned *stack[4];
} PcScriptState;

void *Script_FindObject(void *slot, int kind, int index);
int Script_SetCloseCallback(void *slot, void (*callback)(void *), void *arg);
int ScriptObject_WriteLocalValue(void *object, int index, unsigned value);
int ScriptObject_GetValue(void *object, int index);

extern PcScriptPlayer gScriptPlayer;
int ScriptPlayer_Init(void);
int ScriptPlayer_Update(void);
int ScriptPlayer_Draw(void);
int ScriptPlayer_SetOption(int option,int value);
int ScriptPlayer_SetObjectLimit(int kind,int count);
int ScriptPlayer_GetOption(int option);
int ScriptPlayer_PauseUpdates(PcScriptSlot *slot);
int Script_SetRequestFlags(int request);
int Script_Start(PcScriptSlot *slot);
PcScriptSlot *Script_GetCurrent(void);
