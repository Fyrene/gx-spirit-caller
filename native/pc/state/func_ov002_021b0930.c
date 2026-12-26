#include "game/ov002_duel.h"

extern struct { char _pad0[8]; int f8; } data_ov002_022cd73c;

struct Cd968Bit0 {
    char _pad[0x300];
    unsigned int b0 : 1;
};
extern struct Cd968Bit0 data_ov002_022cd968;

extern int data_ov002_022cd744[];

extern int func_ov002_0229cd54(void);
extern int func_ov002_021ae7a8(void);
extern int func_ov002_021b1254(void);
extern int func_ov002_0226a928(void);
extern int func_ov002_02279b84(void);
extern int func_ov002_021b141c(void);
extern int func_ov002_021e73a4(void);
extern int func_ov002_021b04c8(void);
extern int func_ov002_02269b90(void);
extern int func_ov002_021b08a8(void);

/* func_ov002_021b0930: early-out gate (cd73c.f8==3 tail-calls cd54;
 * cd0c/e0/cd968-bit0 gate returns 1) followed by a 6-way "first nonzero
 * wins" probe chain (ae7a8/b1254/a928/9b84/b141c/e73a4), which latches
 * data_ov002_022cf16c.idle with whether the whole chain failed. On success, one more
 * probe (b04c8) can still short-circuit to 1; otherwise dispatches on
 * the cd744 flag table (indexed by the cec value cached at entry). */
int func_ov002_021b0930(void) {
    int r;
    int cd73c_f8 = data_ov002_022cd73c.f8;
    int cec = data_ov002_022cf16c.turnPlayer;

    if (cd73c_f8 == 3) {
        return func_ov002_0229cd54();
    }

    if (data_ov002_022cf16c.linked != 0) {
        if (data_ov002_022cd968.b0) {
            goto return_one;
        }
    }
    if (data_ov002_022cf16c.over != 0) {
        goto return_one;
    }
    goto chain;

return_one:
    return 1;

chain:
    r = func_ov002_021ae7a8();
    if (r == 0) r = func_ov002_021b1254();
    if (r == 0) r = func_ov002_0226a928();
    if (r == 0) r = func_ov002_02279b84();
    if (r == 0) r = func_ov002_021b141c();
    if (r == 0) r = func_ov002_021e73a4();

    data_ov002_022cf16c.idle = (r == 0);
    if (r != 0) {
        return 0;
    }

    if (func_ov002_021b04c8() != 0) {
        return 1;
    }

    if (data_ov002_022cd744[cec] == 2) {
        func_ov002_02269b90();
    } else {
        func_ov002_021b08a8();
    }
    return 0;
}
