#include <stdio.h>
#include <stdlib.h>

extern int func_02032634(void);

/* Link_Send returns zero when there is no transport. Never acknowledge a
 * packet or let a wireless session advance with an unimplemented backend. */
int Link_Send(int channel, void *data, int bytes)
{
    (void)data;
    int mode = func_02032634();
    switch (mode) {
    case 1:
    case 2:
        fprintf(stderr, "Unsupported wireless mode %d, channel %d, %d bytes\n",
                mode, channel, bytes);
        abort();
    default:
        return 0;
    }
}
