#include "platform.h"
// Test-only linker interposition. Hold the real pending states longer, without
// advancing the VM, injecting a scene or touching the production binary.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
extern unsigned char data_ov011_021d4000[];
extern int __real_func_ov000_021af378(void),func_ov000_021b1414(void);
extern unsigned __real_func_ov011_021ca664(void);
extern int script_pc(void);
extern void __real_func_ov000_021b1444(void);
extern int __real_game_tick(Input);
static int frame,window_wait,transition_wait,ran;
static int state(void) { return (*(uint32_t *)(data_ov011_021d4000+0x2b0)>>21)&255; }
static int limit(const char *key) { return getenv(key)?atoi(getenv(key)):0; }
int __wrap_func_ov000_021af378(void) {
    int busy=__real_func_ov000_021af378();
    if (state()==2 && !busy && window_wait<limit("WINDOW_HOLD")) {
        window_wait++;
        return 1;
    }
    return busy;
}
unsigned __wrap_func_ov011_021ca664(void) {
    unsigned busy=__real_func_ov011_021ca664();
    if (state()==3 && !busy && transition_wait<limit("TRANSITION_HOLD")) {
        transition_wait++;
        return 1;
    }
    return busy;
}
void __wrap_func_ov000_021b1444(void) {
    static int previous;
    int pc=script_pc();
    if (pc==12 || pc==45) fprintf(stderr,"VM after read pc=%d stalled=%d\n",pc,frame-previous-1);
    previous=frame;
    if (!ran++) {
        if (state()!=4 || func_ov000_021b1414()) abort();
        fprintf(stderr,"VM first=%d window=%d transition=%d\n",frame-1,window_wait,transition_wait);
    }
    if (ran==2) fprintf(stderr,"VM resumed=%d\n",frame-1);
    __real_func_ov000_021b1444();
}
extern unsigned func_ov000_021b13e4(void);
extern int func_ov000_021b142c(void);
extern void func_ov000_021b13f4(unsigned);
int __wrap_game_tick(Input input) {
    // Pause only after the first real instruction. Map and window keep running.
    static unsigned handle;
    static int saved,held;
    if (ran && held<limit("VM_HOLD")) {
        if (!held) {
            handle=func_ov000_021b13e4();
            saved=script_pc();
            if (!handle || !saved || func_ov000_021b142c()) abort();
            func_ov000_021b13f4(1);
        }
        frame++;
        int status=__real_game_tick(input);
        if (ran!=1 || script_pc()!=saved || !func_ov000_021b1414() ||
            handle!=func_ov000_021b13e4()) abort();
        if (++held==limit("VM_HOLD")) {
            func_ov000_021b13f4(0);
            fprintf(stderr,"VM held=%d pc=%d\n",held,saved);
        }
        return status;
    }
    frame++;
    return __real_game_tick(input);
}
extern int dispatched_overlay(void);
void __real_card_sector_cost(void);
void __wrap_card_sector_cost(void) {
    __real_card_sector_cost();
    if (ran) for (int i=0;i<limit("EXTRA_SECTORS");i++) __real_card_sector_cost();
    if (dispatched_overlay()==11 && limit("SLOW_SECTORS")) __real_card_sector_cost();
}
