/* EUR 022ca988. The four entries are verified against the overlay
 * relocations, including the null result state. */
extern int func_ov002_021aeaf8(void);
extern int func_ov002_021b0930(void);
extern int func_ov002_021b05d0(void);

int (*data_ov002_022ca988[])(void) = {
    func_ov002_021aeaf8, func_ov002_021b0930, func_ov002_021b05d0, 0
};
