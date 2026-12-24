/* OS_InitTick is called before each route search. */
#include <time.h>
#include <stdlib.h>
static clock_t search_epoch;
void OS_InitTick(void) {
    search_epoch=clock();
    if (search_epoch==(clock_t)-1) abort();
}
