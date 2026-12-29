#include "game/scene2d.h"
#include "script_request.h"
#include "script_player.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int id, values[3]; } ScriptItem;
typedef struct {
    unsigned frame, random;
    uint16_t values[32];
    ScriptItem items[256];
#ifdef GX_DIRECT
    PcScriptState command;
#else
    char reserved[0x68];
#endif
    int count;
    void *paths[PC_SCRIPT_PATHS];
    Requests queue;
#ifdef GX_DIRECT
    int camera[12];
#endif
} PcScriptShared;

PcScriptShared gScriptShared;
#ifdef GX_DIRECT
#include "script_camera.h"
int Script_SetBillboardMatrix(const int matrix[12]) {
    memcpy(gScriptShared.camera,matrix,sizeof gScriptShared.camera);
    return 1;
}
const int *pc_script_camera_matrix(void) { return gScriptShared.camera; }
#endif
_Static_assert(offsetof(PcScriptShared,items)==0x48, "original script item readers");
#ifndef GX_DIRECT
_Static_assert(offsetof(PcScriptShared,count)==0x10b0, "item count");
#endif

int Script_InitShared(int count)
{
#ifdef GX_DIRECT
    if ((unsigned)count>1) abort(); /* EUR has one shared command slot. */
#endif
    memset(&gScriptShared,0,sizeof gScriptShared);
    gScriptShared.count=count;
    gScriptShared.random=(uint16_t)gSharedState.frame;
    for (int i=0;i<256;i++) gScriptShared.items[i].id=-1;
    return 1;
}
unsigned Script_GetFrame(void) { return gScriptShared.frame; }
int Script_CountFrame(void) { ++gScriptShared.frame; return 1; }
int Script_GetSharedValue(int i)
{
    if ((unsigned)i>=32) abort();
    return (int16_t)gScriptShared.values[i];
}
int Script_SetSharedValue(unsigned i,unsigned value)
{
    if (i>=32) abort();
    gScriptShared.values[i]=(uint16_t)value;
    return 1;
}
int Script_SetPath(int i,void *path)
{
    if ((unsigned)i>=PC_SCRIPT_PATHS) return 0;
    gScriptShared.paths[i]=path;
    return 1;
}
void *Script_GetSharedHandle(int i)
{
    if ((unsigned)i>=PC_SCRIPT_PATHS) abort();
    return gScriptShared.paths[i];
}
void *duel_path_at(unsigned i)
{
    return i<PC_SCRIPT_PATHS ? gScriptShared.paths[i] : NULL;
}
int LoadQueue_AddOrReplace(Request *request)
{
    return pc_submit_request(&gScriptShared.queue,request,Memory_Free);
}
int LoadQueue_CancelParts(Query *q)
{
    return pc_cancel_request(&gScriptShared.queue,q);
}
const Request *duel_pending(unsigned i)
{
    return pc_pending_request(&gScriptShared.queue,i);
}
int *Script_GetMotionData(int i,int *id)
{
    if ((unsigned)i>=256) abort();
    ScriptItem *item=&gScriptShared.items[i];
    if (item->id<0) return NULL;
    if (id) *id=item->id;
    return item->values;
}
int Script_WriteMotionData(int i, int *src, int n)
{
    int *values=Script_GetMotionData(i,NULL);
    if (!values) return 0;
    if (n>3) abort();
    for (int j=0;j<n;j++) values[j]=src[j];
    return 1;
}
/* Motion stores one native cursor, not one 32-bit integer. */
int pc_store_motion_cursor(int i,const void *address)
{
    int *values=Script_GetMotionData(i,NULL);
    if (!values) return 0;
    _Static_assert(sizeof(void *)<=sizeof gScriptShared.items[0].values,"motion cursor");
    memcpy(values,address,sizeof(void *));
    return 1;
}
int Script_AllocMotionSlot(int id)
{
    for (int i=1;i<256;i++) {
        if (gScriptShared.items[i].id>=0) continue;
        gScriptShared.items[i].id=id;
        return i;
    }
    return -1;
}
int Script_FreeMotionSlot(int i)
{
    if ((unsigned)i>=256) abort();
    if (gScriptShared.items[i].id<0) return 0;
    gScriptShared.items[i].id=-1;
    return 1;
}

#ifdef GX_DIRECT
int LoadQueue_Run(int mode)
{
    return pc_load_queue(&gScriptShared.queue, mode);
}
/* Rand_Next (0202250c) uses the script seed, separate from Ov002_Random. */
int Rand_Next(void)
{
    gScriptShared.random=gScriptShared.random*0x343fdu+0x269ec3u;
    return (gScriptShared.random>>16)&0x7fff;
}
#endif

#ifdef GX_DIRECT
/* 02021c30, 02021cbc and 02021bac share the one command object that
 * follows the 256 item records. Its stack contains native pointers. */
void *Script_CreateSharedObject(const void *commands)
{
    if (!gScriptShared.count || gScriptShared.command.pc || !commands) return NULL;
    gScriptShared.command=(PcScriptState){.pc=(unsigned *)commands};
    return &gScriptShared.command;
}
int Script_ReleaseSharedObject(void *ptr)
{
    PcScriptState *state=ptr;
    if (!state->pc) return 0;
    state->pc=NULL;
    return 1;
}
int Script_ClearSharedObjects(void)
{
    if (gScriptShared.count && gScriptShared.command.pc)
        Script_ReleaseSharedObject(&gScriptShared.command);
    return 1;
}
/* 02023188 advances the end index, leaving the start index fixed. */
int LoadQueue_Reset(void)
{
    Requests *queue=&gScriptShared.queue;
    while (queue->start!=queue->end) {
        Request *entry=&queue->entries[queue->start];
        if (entry->data) {
            Memory_Free(entry->data);
            entry->data=NULL;
        }
        queue->end=(queue->end+1)%PC_REQUEST_COUNT;
    }
    return 1;
}
#endif
