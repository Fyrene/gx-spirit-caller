/* Ov002_UpdateDuelRecordMax: C-42 — 2-arg, helper1(self) → if arg<=ret return, else helper2.
 *
 *   push {r3, r4, r5, lr}; mov r4, r1; mov r5, r0
 *   bl Ov002_GetDuelRecord(self)
 *   cmp r4, r0; pople
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_SetDuelRecord(self, arg)
 *   pop
 */

extern int Ov002_GetDuelRecord(int self);
extern void Ov002_SetDuelRecord(int self, int arg);

void Ov002_UpdateDuelRecordMax(int self, int arg) {
    int n = Ov002_GetDuelRecord(self);
    if (arg <= n) return;
    Ov002_SetDuelRecord(self, arg);
}
