#include "request.h"
#include <stdio.h>
#include <stdlib.h>
int func_ov002_0221beac(int, int, int);
int func_ov002_022476e8(int, int, int);
int func_ov002_022477a0(int, int, int);
int func_ov002_022107b4(int, int, int);
int func_ov002_021f9624(int, int, int);
int func_ov002_021f8a14(int, int, int);
int func_ov002_0221292c(int, int, int);
int func_ov002_02213654(int, int, int);
int func_ov002_02229dcc(int, int, int);
int func_ov002_0222ca78(int, int, int);
int func_ov002_0223ba28(int, int, int);
int func_ov002_02216530(int, int, int);
int func_ov002_0226b2b8(int, int, int);
int func_ov002_0226bad0(int, int, int);
int func_ov002_0226baf8(int, int, int);
int func_ov002_0226bb58(int, int, int);
int func_ov002_0226be44(int, int, int);
int func_ov002_0226c2b8(int, int, int);
int func_ov002_0226c584(int, int, int);
int func_ov002_0226c930(int, int, int);
int func_ov002_0226c5f4(int, int, int);
int func_ov002_0226c7cc(int, int, int);
int func_ov002_0226c6a8(int, int, int);
int func_ov002_0226c884(int, int, int);
int func_ov002_0226c708(int, int, int);

int func_ov002_02270184(int, int, int);
int func_ov002_022705f8(int, int, int);
int func_ov002_02270ba0(int, int, int);
int func_ov002_02270ca8(int, int, int);
int func_ov002_02270de8(int, int, int);
int func_ov002_02270fcc(int, int, int);
int func_ov002_02271278(int, int, int);
int func_ov002_022713a8(int, int, int);
int func_ov002_02271524(int, int, int);
int func_ov002_02271608(int, int, int);
int func_ov002_022716a8(int, int, int);
int func_ov002_02271710(int, int, int);
int func_ov002_022717f8(int, int, int);
int func_ov002_02274ae0(int, int, int);
int func_ov002_0227548c(int, int, int);
int func_ov002_02275ab4(int, int, int);

static const struct {
    int reference, kind;
    TargetFilter filter;
} filters[] = {
    {0x022107b4, 7, func_ov002_022107b4},
    {0x021f9624, 7, func_ov002_021f9624},
    {0x021f8a14, 7, func_ov002_021f8a14},
    {0x0221292c, 7, func_ov002_0221292c},
    {0x02213654, 7, func_ov002_02213654},
    {0x0221beac, 7, func_ov002_0221beac},
    {0x0221beac, 9, func_ov002_0221beac},
    {0x022476e8, 9, func_ov002_022476e8},
    {0x022477a0, 9, func_ov002_022477a0},
    {0x02229dcc, 7, func_ov002_02229dcc},
    {0x0222ca78, 7, func_ov002_0222ca78},
    {0x0223ba28, 7, func_ov002_0223ba28},
    {0x02216530, 7, func_ov002_02216530},
    {0x02270184, 7, func_ov002_02270184}, {0x022705f8, 7, func_ov002_022705f8},
    {0x02270ba0, 7, func_ov002_02270ba0}, {0x02270ca8, 7, func_ov002_02270ca8},
    {0x02270de8, 7, func_ov002_02270de8}, {0x02270fcc, 7, func_ov002_02270fcc},
    {0x02271278, 9, func_ov002_02271278}, {0x022713a8, 7, func_ov002_022713a8},
    {0x02271524, 7, func_ov002_02271524}, {0x02271608, 7, func_ov002_02271608},
    {0x022716a8, 7, func_ov002_022716a8}, {0x02271710, 7, func_ov002_02271710},
    {0x022717f8, 7, func_ov002_022717f8}, {0x02274ae0, 7, func_ov002_02274ae0},
    {0x0227548c, 7, func_ov002_0227548c}, {0x02275ab4, 7, func_ov002_02275ab4},

    {0x0226b2b8, 9, func_ov002_0226b2b8}, {0x0226bad0, 7, func_ov002_0226bad0},
    {0x0226baf8, 7, func_ov002_0226baf8}, {0x0226bb58, 7, func_ov002_0226bb58},
    {0x0226be44, 7, func_ov002_0226be44}, {0x0226c2b8, 7, func_ov002_0226c2b8},
    {0x0226c584, 7, func_ov002_0226c584}, {0x0226c930, 7, func_ov002_0226c930},
    {0x0226c5f4, 7, func_ov002_0226c5f4}, {0x0226c7cc, 7, func_ov002_0226c7cc},
    {0x0226c6a8, 7, func_ov002_0226c6a8}, {0x0226c884, 7, func_ov002_0226c884},
    {0x0226c708, 7, func_ov002_0226c708},
};
int pc_request_reference(TargetFilter filter) {
    for (size_t i = 0; i < sizeof filters / sizeof *filters; i++)
        if (filters[i].filter == filter)
            return filters[i].reference;
    fputs("Unregistered request filter\n", stderr);
    abort();
}
TargetFilter pc_request_filter(int kind, int reference) {
    for (size_t i = 0; i < sizeof filters / sizeof *filters; i++)
        if (filters[i].kind == kind && filters[i].reference == reference)
            return filters[i].filter;
    return NULL;
}
