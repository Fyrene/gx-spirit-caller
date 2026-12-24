#include "runtime_div.c"

// Numeric communications mode, read by 02034784. The reconstructed
// 02032634 has a pointer result but its consumers expect a 32-bit enum.
static unsigned mode;
void func_02032624(unsigned value) { mode=value; }
int func_02032634(void) { return (int)mode; }
