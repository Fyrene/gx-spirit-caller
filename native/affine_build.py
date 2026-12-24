"""Keep Nitro's matrix formulas, using unsigned ARM word arithmetic and native destinations."""
from pathlib import Path
s=Path("../libs/nitro/G2x_SetBGyAffine_.legacy.c").read_text()
for before,after in (
    ("u32 regAddress","uintptr_t regAddress"),
    ("vu32 *reg = (vu32 *)regAddress;","u32 reg[4];"),
    ("((u16)(s16)((high)","((u32)(u16)(s16)((high)"),
    ("s32 dx;","u32 dx;"), ("s32 dy;","u32 dy;"),
    ("scrollX -","(u32)scrollX -"), ("scrollY -","(u32)scrollY -"),
    ("(centerX <<","((u32)centerX <<"), ("(centerY <<","((u32)centerY <<"),
    ("reg[3] = startY >> 4;","reg[3] = startY >> 4;\n    store_affine(regAddress,reg);"),
):
    assert s.count(before)==1,before
    s=s.replace(before,after)
Path("build/affine.inc").write_text(s)
