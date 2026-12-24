"""Keep the DS background state views overlapping and map its scroll registers."""
from pathlib import Path
root=Path("../src")
def unit(ov,n):
    return (root/f"overlay{ov}/func_ov{ov}_{n}.c").read_text()
for n in ("021af4d8","021afd10","021af560"):
    s=unit("000",n)
    for typ in ("Settings","State"):
        s=s.replace(f"extern struct {typ} data_ov000_021c7594;",
            f"#define data_ov000_021c7594 (*(struct {typ} *)((char *)&data_ov000_021c758c+8))")
    s=s.replace("extern void func_ov000_021b0b38(void);","extern void func_ov000_021b0b38(int,int,int);")
    s=s.replace("func_ov000_021b0b38();","func_ov000_021b0b38(a,b,c);")
    s=s.replace("0x04001010","(host_io+0x1010)").replace("0x04001014","(host_io+0x1014)")
    s=s.replace("extern int func_0201d4b4(int);","extern void *func_0201d4b4(int);")
    Path("build/"+n+".c").write_text("extern unsigned char host_io[];\n"+s)
s=unit("011","021ca400").replace("extern struct MapState data_ov011_021d403c;","static struct MapState mask_view;").replace("&data_ov011_021d403c","&mask_view")
Path("build/mask.inc").write_text(s.replace("extern char data_ov011_021d4000[];",""))
# Restore the weekday forwarded in r0 in the ARM caller.
s=(root/"main/func_0201a3ec.c").read_text().replace("extern void func_020190c0(void);","extern int func_020190c0(void);").replace("func_0201a3b8(void)","func_0201a3b8(int)").replace("    func_020190c0();\n    result = func_0201a3b8();","    result = func_0201a3b8(func_020190c0());")
Path("build/0201a3ec.c").write_text(s)
# Use the same offset view as 021afd10. 021af47c also uses the +8 alias.
s=unit("000","021af47c").replace("extern char data_ov000_021c7594[];","").replace(
    "char *cfg = data_ov000_021c7594;", "char *cfg = data_ov000_021c758c+8;")
Path("build/021af47c.c").write_text(s)
# Use BackgroundLoad so that the file pointer has native width. The original
# function still owns the mode, planes, scroll, tile selection and fade start.
s=unit("000","021af5e0")
s=s[s.index("struct State {"):s.index("extern int func_0201d47c")]+s[s.index("extern void func_ov000_021ab62c"):]
s=s.replace("Obj o;","BackgroundLoad o;").replace("    struct Table table = data_ov000_021b569c;","    if ((unsigned)index>=6) { event_fault(); return; }")
for a,b in {"resource":"file","f14":"layer","px":"x","py":"y","unk8":"map","unkc":"tileOffset","unk10":"paletteOffset","flag14":"useExtendedPalette"}.items():
    s=s.replace("o."+a+" =", "o."+b+" =")
s=s.replace("table.p[","fade_paths[").replace("*(volatile u16 *)0x0400100c","REG_DB_BG2CNT").replace("*(volatile u32 *)0x04001018","REG_DB_BG2OFS")
s=s.replace("    func_0201e5b8(&o);","    if (!func_0201e5b8(&o)) { event_fault(); return; }")
Path("build/021af5e0.c").write_text('#include "host2d.h"\n#include "card.h"\nextern void event_fault(void);\nextern char fade_paths[6][64];\n'+s)
s=(root/"main/func_0201d4b4.c").read_text().replace("int func_0201d4b4(", "void *func_0201d4b4(")
Path("build/0201d4b4.c").write_text(s)
