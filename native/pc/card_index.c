#include "card_list.h"
#include <stddef.h>

/* 021afb64 stores the list index, not the selected card address.
 * 021afb74 loads this scalar and scales it by the card word size. */
_Static_assert(sizeof(PcListState)==16 && offsetof(PcListState,index)==8,"list control");
void func_ov002_021afb64(int index)
{
    data_ov002_022cdc78.index=index;
}
