/* Ov002_QueueEquipLink: thunk — tail-call Ov002_QueueLinkSlots with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

extern void Ov002_QueueLinkSlots(int a, unsigned short b, unsigned short c, int d);

void Ov002_QueueEquipLink(int a, int b, int c) {
    Ov002_QueueLinkSlots(a, b, c, 0xa);
}
