#pragma once
/* Each unit includes the original definition before this direct call.
 * Its local record type stays private. No unprototyped function or cast
 * between function pointers is involved. */
struct PcTrigger;
#define GX_TRIGGER(name)                            \
    int pc_call_##name(struct PcTrigger *trigger) {  \
        void *record = trigger;                     \
        return name(record);                        \
    }
#define GX_NO_ARGUMENT(name)                         \
    int pc_call_##name(struct PcTrigger *trigger) {  \
        (void)trigger;                              \
        return name();                              \
    }
