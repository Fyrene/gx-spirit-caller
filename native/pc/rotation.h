#pragma once
#include <math.h>
/* One revolution is 4096 steps. Quantize once, before the game's
 * integer multiplies and shifts. Checked against every EUR pair. */
static inline int pc_sine(unsigned angle)
{
    const double step = 0x1.921fb54442d18p-10;
    return (int)lround(4096.0 * sin((angle & 4095u) * step));
}
static inline int pc_cosine(unsigned angle)
{
    return pc_sine(angle + 1024u);
}
