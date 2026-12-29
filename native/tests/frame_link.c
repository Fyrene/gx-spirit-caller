/* Conventional CRT entry for the link audit only. Never run a scene
 * without its prior initialization and resources. The volatile reference
 * retains the actual frame graph even with linker garbage collection. */
#include <stdio.h>
extern int Ov002_RunDuelFrame(void);
static int (*volatile frame)(void) = Ov002_RunDuelFrame;
int main(void) {
    if (frame != Ov002_RunDuelFrame)
        return 1;
    puts("Frame linkage only. No scene initialized or executed.");
    return 0;
}
