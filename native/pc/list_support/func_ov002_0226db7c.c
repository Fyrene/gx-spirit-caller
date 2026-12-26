/* func_ov002_0226db7c: 0 unless query 0x15a3 holds (Ov002_CountInHand); then
 * delegate to func_ov002_0226daec. */
extern int Ov002_CountInHand(int a, int b);
extern int func_ov002_0226daec(int a, int b);
int func_ov002_0226db7c(int arg0, int arg1) {
    if (Ov002_CountInHand(arg0, 0x15a3) == 0) return 0;
    return func_ov002_0226daec(arg0, arg1);
}
