/* Ov002_IsSummonTypeAllowed: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Ov002_IsSummonTypeAllowed(int unused0, int unused1) {
    (void)unused0;
    (void)unused1;
    return 1;
}
