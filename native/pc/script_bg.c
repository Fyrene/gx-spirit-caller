#include "script_bg.h"
#include "script_providers.h"
#include "resources.h"
#include <limits.h>
#include <string.h>

extern unsigned char host_io[8192], host_palette[2048];
static struct {
    PcScriptBg *entries;
    int count;
} backgrounds;

int Script_InitBackgroundPool(int count) {
    if (backgrounds.entries || count < 0 || (size_t)count > INT_MAX / sizeof(PcScriptBg))
        return 0;
    if (count) {
        int bytes = count * sizeof(PcScriptBg);
        backgrounds.entries = Memory_AllocForGroup(bytes, 4, 0);
        if (!backgrounds.entries)
            return 0;
        memset(backgrounds.entries, 0, bytes);
    }
    backgrounds.count = count;
    return 1;
}
void *Script_CreateBackground(const void *pc) {
    for (int i = 0; i < backgrounds.count; i++) {
        PcScriptBg *o = &backgrounds.entries[i];
        if (!o->state.pc) {
            *o = (PcScriptBg){.state.pc = (unsigned *)pc};
            return o;
        }
    }
    return NULL;
}
int Script_UpdateBackgroundPlanes(PcScriptBg *o) {
    if ((unsigned)o->layer < 8) {
        unsigned char *planes = host_io + 1 + (o->layer / 4) * 4096;
        unsigned mask = 1u << (o->layer % 4);
        if (o->active && o->visible)
            *planes |= mask;
        else
            *planes &= ~mask;
    }
    return 1;
}
int Script_SetBackgroundPriority(PcScriptBg *o) {
    if ((unsigned)o->layer < 8) {
        unsigned char *reg = host_io + 8 + (o->layer / 4) * 4096 + 2 * (o->layer % 4);
        unsigned short value;
        memcpy(&value, reg, 2);
        value = (value & ~3) | o->priority;
        memcpy(reg, &value, 2);
    }
    return 1;
}
void Script_FinishBackgroundLoad(void *p) { ((PcScriptBg *)p)->busy = 0; }
int Script_UnloadBackground(PcScriptBg *o) {
    o->visible = 0;
    Script_UpdateBackgroundPlanes(o);
    pc_end_motion(&o->motion);
    if (o->palette) {
        Memory_FreeBlock(o->palette);
        o->palette = NULL;
    }
    o->active = 0;
    return 1;
}
int Script_ReleaseBackground(void *p) {
    PcScriptBg *o = p;
    if (!o->state.pc)
        return 0;
    if (o->loaded)
        Script_UnloadBackground(o);
    o->state.pc = NULL;
    return 1;
}
int Script_FreeBackgroundPool(void) {
    for (int i = 0; i < backgrounds.count; i++)
        Script_ReleaseBackground(&backgrounds.entries[i]);
    if (backgrounds.entries)
        Memory_FreeBlock(backgrounds.entries);
    backgrounds.entries = NULL;
    backgrounds.count = 0;
    memset(host_palette, 0, 2);
    memset(host_palette + 1024, 0, 2);
    return 1;
}
