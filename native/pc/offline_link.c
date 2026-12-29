#include <stdio.h>
#include <stdlib.h>

extern int Link_ReadKind(void);

/* Link_Send returns zero when there is no transport. Never acknowledge a
 * packet or let a wireless session advance with an unimplemented backend. */
int Link_Send(int channel, void *data, int bytes)
{
    (void)data;
    int mode = Link_ReadKind();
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

/* Original Link_Receive and Link_IsConnected return zero in local mode.
 * A wireless backend must supply both operations before enabling a link. */
int Link_Receive(int channel, void *destination)
{
    (void)destination;
    int mode = Link_ReadKind();
    if (mode == 1 || mode == 2) {
        fprintf(stderr, "Unsupported wireless receive mode %d, channel %d\n", mode, channel);
        abort();
    }
    return 0;
}

int Link_IsConnected(void)
{
    int mode = Link_ReadKind();
    if (mode == 1 || mode == 2) {
        fprintf(stderr, "Unsupported wireless connection mode %d\n", mode);
        abort();
    }
    return 0;
}

/* The local game has no wireless signal. Radio modes need their own
 * provider, as in Link_GetSignalStrength's original two-way dispatch. */
int Link_GetSignalStrength(void)
{
    int mode = Link_ReadKind();
    if (mode == 1 || mode == 2) {
        fprintf(stderr, "Wireless signal backend unavailable for mode %d\n", mode);
        abort();
    }
    return 0;
}

/* Link_IsHost dispatches to Wireless_IsParent or the Wi-Fi peer table
 * only when a link exists. The local branch in main returns zero. */
int Link_IsHost(void)
{
    int mode = Link_ReadKind();
    if (mode == 1 || mode == 2) {
        fprintf(stderr, "Wireless host role unavailable for mode %d\n", mode);
        abort();
    }
    return 0;
}
