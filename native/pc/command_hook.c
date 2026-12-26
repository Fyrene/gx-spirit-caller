/* Both queue writers pass an entry address. The EUR function consists
 * solely of BX LR. tests/check_frame_bindings.py checks the ROM word. */
void func_ov002_0229cd40(void *entry)
{
    (void)entry;
}
