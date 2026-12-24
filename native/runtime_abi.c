#include "runtime_div.c"

// Numeric communications mode, read by 02034784. The reconstructed
// 02032634 has a pointer result but its consumers expect a 32-bit enum.
#ifdef GX_MAP_QUEUE
// The island archive supplies the original typed reader. Its setter
// must share the same owner regardless of archive extraction order.
extern int data_0219b2b8;
void func_02032624(unsigned value) { data_0219b2b8=(int)value; }
#else
static unsigned mode;
void func_02032624(unsigned value) { mode=value; }
int func_02032634(void) { return (int)mode; }
#endif
