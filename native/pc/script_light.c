/* 02023f7c through 02024368. The light player consumes packed words
 * through the same dispatcher as the camera and card players. */
#include "script_light.h"
#include "camera_ports.h"
#include "eye_light.h"
#include "script_data.h"
#include "script_command.h"
#include "script_providers.h"
#include "resources.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
extern void VEC_Fx16Normalize(short *, short *);
extern int ScriptObject_ReadOperand(void *, int, int);
extern unsigned char host_io[8192];
PcLightWords pc_lights[4];
PcEyeLight pc_eye_lights[4];
static PcLightScript *entries;
static int capacity;

int Script_InitLightPool(int count) {
    if (entries || count <= 0 || (size_t)count > INT_MAX / sizeof *entries)
        return 0;
    int bytes = count * sizeof *entries;
    entries = Memory_AllocForGroup(bytes, _Alignof(PcLightScript), 0);
    memset(entries, 0, bytes);
    capacity = count;
    return 1;
}
int Script_FreeLightPool(void) {
    if (entries)
        Memory_FreeBlock(entries);
    entries = NULL;
    capacity = 0;
    return 1;
}
static void reset_lights(PcLightScript *o) {
    const PcLightDefaults *defaults = pc_light_defaults();
    if (!defaults)
        abort();
    for (int i = 0; i < 4; i++) {
        short v[3];
        memcpy(v, defaults->direction[i], sizeof v);
        VEC_Fx16Normalize(v, o->slots[i].direction);
        o->slots[i].color = defaults->colors[i];
    }
}
void *Script_CreateLightSet(const void *commands) {
    if (!commands)
        return NULL;
    for (int i = 0; i < capacity; i++)
        if (!entries[i].state.pc) {
            PcLightScript *o = entries + i;
            *o = (PcLightScript){.state.pc = (unsigned *)commands};
            reset_lights(o);
            return o;
        }
    return NULL;
}
int Script_ReleaseLightSet(void *ptr) {
    PcLightScript *o = ptr;
    if (!o->state.pc)
        return 0;
    o->state.pc = NULL;
    return 1;
}

int pc_update_light(PcLightScript *o, const PcScriptPools *pools) {
    PcScriptState *state = &o->state;
    unsigned *start = state->pc;
    while (!pc_run_command(state, pools)) {
        unsigned *p = state->pc;
        switch (*p >> 24) {
        case 0x30:
            reset_lights(o);
            state->pc++;
            break;
        case 0x31:
        case 0x32: {
            unsigned index = ScriptObject_ReadOperand(state, (*p >> 20) & 15, (unsigned short)*p);
            if (index >= 4)
                abort();
            int mode = (*p >> 16) & 15;
            int x = ScriptObject_ReadOperand(state, mode, (unsigned short)p[1]);
            int y = ScriptObject_ReadOperand(state, mode, p[1] >> 16);
            int z = ScriptObject_ReadOperand(state, mode, (unsigned short)p[2]);
            if ((*p >> 24) == 0x31) {
                short v[3] = {(short)x, (short)y, (short)z};
                VEC_Fx16Normalize(v, o->slots[index].direction);
            } else
                o->slots[index].color = (unsigned)x | ((unsigned)y << 5) | ((unsigned)z << 10);
            state->pc += 3;
            break;
        }
        default:
            abort();
        }
        if (state->pc != start)
            state->timer = 0;
    }
    state->timer++;
    return 1;
}

int Script_ApplyLights(void *ptr) {
    PcLightScript *o = ptr;
    const PcLightDefaults *defaults = pc_light_defaults();
    if (!defaults)
        abort();
    for (int i = 0; i < 4; i++) {
        unsigned tag = defaults->indices[i] << 30;
        unsigned direction = tag;
        for (int j = 0; j < 3; j++)
            direction |= (((unsigned)(o->slots[i].direction[j] >> 3)) & 1023u) << (10 * j);
        pc_lights[i] = (PcLightWords){direction, tag | o->slots[i].color};
        pc_eye_lights[i] = pc_eye_light(direction, camera_vectors());
        memcpy(host_io + 0x4c8, &direction, 4);
        memcpy(host_io + 0x4cc, &pc_lights[i].color, 4);
    }
    return 1;
}
