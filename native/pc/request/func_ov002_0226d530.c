/* Ov002_CompleteRequest16: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Ov002_CompleteRequest16(int unused0) {
    (void)unused0;
    return 1;
}
