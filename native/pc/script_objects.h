#pragma once
#include "script_lifecycle.h"
#include <stdio.h>
#include <stdlib.h>

/* Main Script_CreateObjects and the common part of Close/Replace. */
static inline void pc_create_parts(PcScriptSlot *slot, const PcScriptPart *parts, unsigned count,
                                   const PcScriptPools *pools) {
    for (unsigned i = 0; i < count; i++) {
        PcScriptEntry *e = &slot->entries[i];
        e->type = parts[i].kind;
        e->unk = parts[i].commands;
        if (e->type >= 7 || !pools->create[e->type]) {
            fprintf(stderr, "Missing script creator %u\n", e->type);
            abort();
        }
        e->ptr = pools->create[e->type](e->unk);
        if (!e->ptr) {
            fprintf(stderr, "No script instance for kind %u\n", e->type);
            abort();
        }
    }
    slot->count = (int)count;
}
static inline void pc_release_parts(PcScriptSlot *slot, const PcScriptPools *pools) {
    for (int i = 0; i < slot->count; i++) {
        PcScriptEntry *e = &slot->entries[i];
        if (e->type >= 7 || !pools->release[e->type]) {
            fprintf(stderr, "Missing script release %u\n", e->type);
            abort();
        }
        pools->release[e->type](e->ptr);
    }
}
