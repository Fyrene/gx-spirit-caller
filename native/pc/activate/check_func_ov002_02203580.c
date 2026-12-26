struct Self02203580;
extern int func_ov002_02203580(struct Self02203580 *, int);

#include "checks.h"

int check_func_ov002_02203580(void *card, void *context)
{
    return func_ov002_02203580(card, context != 0);
}
