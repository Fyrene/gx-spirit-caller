#include "summon.h"
/* Ov002_AiFindFallbackTribute: C-42 — sibling of 0227d660 (different helper2).
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_AiGetTributeMask(self, arg)
 *   mov r2, r0; mov r0, r5; mov r1, r4
 *   bl Ov002_AiPickFallbackTributeFromMask(self, arg, n)
 *   pop
 */

extern unsigned Ov002_AiGetTributeMask(int self, int arg);
extern int Ov002_AiPickFallbackTributeFromMask(int self, int arg, int n);

int Ov002_AiFindFallbackTribute(unsigned self, int arg) {
    int n = Ov002_AiGetTributeMask(self, arg);
    return Ov002_AiPickFallbackTributeFromMask(self, arg, n);
}
