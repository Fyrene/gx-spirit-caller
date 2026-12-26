#include "request.h"
#include <stdio.h>
#include <stdlib.h>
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

static const struct {
    int reference, kind;
    TargetFilter filter;
} filters[] = {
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
