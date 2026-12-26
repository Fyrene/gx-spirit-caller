#pragma once
/* Each unit includes the original definition before this direct call.
 * Its local record type stays private. No unprototyped function or cast
 * between function pointers is involved. */
struct PcTrigger;
_Noreturn void pc_bad_effect_id(const char *resolver, unsigned id);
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

/* Two-record callbacks use the actual previous link, including NULL at
 * the base. Effects that mutate a required link must never invent one. */
#include <stddef.h>
_Noreturn void pc_missing_link(const char *resolver);
#define GX_RECORDS(name, required)                                      \
    int pc_call_##name(struct PcTrigger *t, struct PcTrigger *prev) {    \
        void *record = t, *context = prev;                              \
        if ((required) && !prev) {                                     \
            pc_missing_link(#name);                                     \
        }                                                               \
        return name(record, context);                                   \
    }

/* Only for original callbacks forwarding the integer to a check that
 * explicitly ignores it, as in pc/activate/check_* adapters. */
#define GX_CONTEXT_FLAG(name)                                           \
    int pc_call_##name(struct PcTrigger *t, struct PcTrigger *prev) {    \
        void *record = t;                                               \
        return name(record, prev != NULL);                              \
    }
