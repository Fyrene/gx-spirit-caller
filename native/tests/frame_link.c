/* Conventional CRT entry for the link audit only. Never run a scene
 * without its prior initialization and resources. The volatile reference
 * retains the actual frame graph even with linker garbage collection. */
#include <stdio.h>
extern int func_ov002_0229a98c(void);
static int (*volatile frame)(void) = func_ov002_0229a98c;
int main(void) {
    if (frame != func_ov002_0229a98c)
        return 1;
    puts("Frame linkage only. No scene initialized or executed.");
    return 0;
}
