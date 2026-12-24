"""Restore IDs implicitly forwarded in r0, retaining the complete main units."""
from pathlib import Path
for caller,callee in (("b950","b31c"),("b980","b31c"),("eab0","e8ec"),
                      ("e258","b8d8"),("e270","b8d8"),("e310","b8d8"),("e328","b8d8"),("e340","b8d8"),
                      ("b8f0","b31c"),("b920","b31c"),("de9c","b8d8"),
                      ("e2f8","b8d8"),("e2c8","de9c")):
    fn="func_0202"+callee
    src=Path("../src/main/func_0202"+caller+".c").read_text()
    if caller=="e258": src=src.replace("func_0202e258(void)","func_0202e258(int unused0)")
    assert src.count(fn+"(void);")==1 and fn+"()" in src
    src=src.replace(fn+"(void);",fn+"(int);").replace(fn+"()",fn+"(unused0)")
    if callee=="b8d8": src=src.replace("extern int "+fn,"extern unsigned "+fn)
    Path("build/card_"+caller+".c").write_text(src)
