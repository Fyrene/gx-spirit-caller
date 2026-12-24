#include <stdint.h>
#include <stdlib.h>

// DS callers use r0 for quotient and r1 for remainder.
unsigned long long _u32_div_f(unsigned n,unsigned d) {
    if (!d) abort();
    return (n/d) | ((unsigned long long)(n%d)<<32);
}
