/* Ov002_ChooseStoreDefenderCopy: pool-deref 2 fields + helper(r0,a,b) + return 1.
 *
 *     push {r3, lr}
 *     ldr r2, [pool]
 *     ldr r1, [r2, #0x4]
 *     ldr r2, [r2, #0x20]
 *     bl Ov002_StoreFieldTargetCopy(arg, data.f4, data.f20)
 *     mov r0, #1; pop
 */
struct F022447d4Pool {
    int f0;
    int f4;
    char pad[0x18];
    int f20;
};

extern struct F022447d4Pool gOv002_Battle;
extern void Ov002_StoreFieldTargetCopy(void *r0, int a, int b);

int Ov002_ChooseStoreDefenderCopy(void *arg) {
    Ov002_StoreFieldTargetCopy(arg, gOv002_Battle.f4, gOv002_Battle.f20);
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseStoreDefenderCopy)
