/* Both queue writers pass an entry address. The EUR function consists
 * solely of BX LR. tests/check_frame_bindings.py checks the ROM word. */
void Ov002_StoreCommandStub(void *entry)
{
    (void)entry;
}
