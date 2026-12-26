#pragma once
#include <stddef.h>

typedef struct {
    int id, kind;
    int (*test)(int player,int card);
    int (*action)(int player,int card,int index);
} PcSummonEntry;

_Static_assert(sizeof(PcSummonEntry)==24 && offsetof(PcSummonEntry,action)==16,
               "native summon table");
extern const PcSummonEntry data_ov002_022c819c[27];
int pc_summon_without_index(int player,int card,int index);
