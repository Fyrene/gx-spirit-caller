#include "runtime_div.c"

// Numeric communications mode, read by 02034784. The reconstructed
// 02032634 has a pointer result but its consumers expect a 32-bit enum.
#ifdef GX_MAP_QUEUE
// The island archive supplies the original typed reader. Its setter
// must share the same owner regardless of archive extraction order.
extern int gLinkKind;
void Link_SetKind(unsigned value) { gLinkKind=(int)value; }
#else
static unsigned mode;
void Link_SetKind(unsigned value) { mode=value; }
int Link_ReadKind(void) { return (int)mode; }
#endif
