extern int data_ov002_022cd524;
extern int func_ov002_022576d8(void *a);
extern int func_ov002_0228c584(int a, unsigned int b, int c, int d);

int func_ov002_0228c81c(void *a, int b, int c, int d, int e)
{
    unsigned int v = func_ov002_022576d8(a);
    /* A skip of -1 means no slot. Never shift by a negative count. */
    unsigned int bit = (unsigned int)e + 16u * (unsigned int)b;
    if (bit < 32) v &= ~(1u << bit);
    data_ov002_022cd524 = b;
    return func_ov002_0228c584(b, v, c, d);
}
