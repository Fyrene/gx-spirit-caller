#pragma once
#include "card_stats.h"
#include <stddef.h>

/* EUR 022d1a48 up to, but excluding, the next display state at 022d1a9c.
 * The caption helpers still address this same storage by word index. */
typedef union {
    int words[21];
    struct {
        int active;
        int caption[7];
        int flag;
        Ov002CardStats stats;
        int level;
    };
} PcFieldStatus;
_Static_assert(sizeof(PcFieldStatus)==84 && offsetof(PcFieldStatus,flag)==32 &&
               offsetof(PcFieldStatus,stats)==36 && offsetof(PcFieldStatus,level)==80,
               "EUR field panel");
extern PcFieldStatus data_ov002_022d1a48;
void func_ov002_022ab3e4(PcFieldStatus *);
