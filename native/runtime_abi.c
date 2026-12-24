#include <stdint.h>
#include <stdlib.h>

// DS callers use r0 for quotient and r1 for remainder.
unsigned long long _u32_div_f(unsigned n,unsigned d) {
    if (!d) abort();
    return (n/d) | ((unsigned long long)(n%d)<<32);
}

// Numeric communications mode, read by 02034784. The reconstructed
// 02032634 has a pointer result but its consumers expect a 32-bit enum.
static unsigned mode;
void func_02032624(unsigned value) { mode=value; }
int func_02032634(void) { return (int)mode; }
