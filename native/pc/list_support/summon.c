#include "summon.h"

int func_ov002_022598ec(int,unsigned);
int func_ov002_02259914(int,int);
int func_ov002_02259990(int,int);
int func_ov002_022599e8(int,int);
int func_ov002_02259a40(int,unsigned);
int func_ov002_02259a68(int,unsigned,unsigned);
int func_ov002_02259a94(int,int,int);
int func_ov002_02259ac0(int,int,int);

static int test_packed(int player,int card)
{
    return func_ov002_022598ec(player,card);
}

int pc_summon_without_index(int player,int card,int index)
{
    (void)index;
    return func_ov002_02259a40(player,card);
}

static int summon_packed(int player,int card,int index)
{
    return func_ov002_02259a68(player,card,index);
}

const PcSummonEntry data_ov002_022c819c[27] = {
    { 0x128c, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x112e, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x1315, 13, test_packed, pc_summon_without_index },
    { 0x196b, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196c, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196d, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196e, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x1449, 14, test_packed, pc_summon_without_index },
    { 0x144c, 14, test_packed, pc_summon_without_index },
    { 0x1452, 14, test_packed, pc_summon_without_index },
    { 0x1457, 14, test_packed, pc_summon_without_index },
    { 0x193a, 14, func_ov002_02259914, summon_packed },
    { 0x1aac, 14, func_ov002_02259914, summon_packed },
    { 0x1b25, 14, func_ov002_02259914, summon_packed },
    { 0x1b2c, 14, func_ov002_02259914, summon_packed },
    { 0x15b4, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15b1, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15f9, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15fa, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1953, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1954, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6d, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6e, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6f, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4c, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4d, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4e, 12, func_ov002_022599e8, func_ov002_02259ac0 },
};
