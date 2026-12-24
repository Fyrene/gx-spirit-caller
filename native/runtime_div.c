#include <stdint.h>
#include <stdlib.h>

// DS callers use r0 for quotient and r1 for remainder.
unsigned long long _u32_div_f(unsigned n,unsigned d) {
    if (!d) abort();
    return (n/d) | ((unsigned long long)(n%d)<<32);
}

/* SWI 9 callers declaring a signed int return consume the quotient only. */
int Div(int n,int d) {
    if (!d) abort();
    if (n==INT32_MIN && d==-1) return INT32_MIN;
    return n/d;
}

long long _ll_sdiv(long long n,long long d) {
    if (!d) abort();
    if (n==INT64_MIN && d==-1) return INT64_MIN;
    return n/d;
}
