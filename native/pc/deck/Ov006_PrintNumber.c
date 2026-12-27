#include "game/ov006_core.h"

/* Pass the variadic argument explicitly on both host ABIs. */
int Ov006_PrintNumber(void *unused, char *out, int number) {
    (void)unused;
    OS_SPrintf(out, "%d", number);
    return 1;
}
