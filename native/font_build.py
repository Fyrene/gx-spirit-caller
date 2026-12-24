"""Keep both original font request loops, widening buffer addresses on x64."""
from pathlib import Path
def unit(code):
    text=Path("../src/main/func_0200"+code+".c").read_text()
    return text[text.index("void func_0200"+code+"("):]

a=unit("1b18").replace("int r;", "void *r;\n    if (mask & ~12) abort();")
a=a.replace("data_020c3cd8[idx]",'idx ? "/LCFont/%s.LZbin" : "/font/%s.bin"')
a=a.replace("data_020b46e0","font_files").replace("func_02006c0c(buf, 4, 2)","font_read(buf)")
a=a.replace("data_02102d04[i].a","data_02102c7c.widths[2*i]")
b=unit("197c").replace("int offset, int arg2","char *offset, int arg2")
b=b.replace("int i, j;","int i, j;\n    if (flags!=4 || arg2<0) abort();")
b=b.replace("data_020c3cd0[fmtIdx]",'fmtIdx ? "/LCFont/%s.LZbin" : "/font/%s.bin"')
b=b.replace("data_020b46e0[i][j]", "j ? font_files[i].b : font_files[i].a")
b=b.replace("data_02102d04[i][j]", "data_02102c7c.widths[2*i+j]")
b=b.replace("func_02006ef0(buf, offset, arg2)","read_font_into(buf, offset, arg2)")
b=b.replace(" = offset;", " = (u8 *)offset;")
b=b.replace("offset = (offset + result + 3) & ~3;", """int aligned=(result+3)&~3;
                    offset+=aligned;
                    arg2-=aligned;""")
assert b.count("widths[2*i+j]")==2 and "offset+=aligned;" in b
Path("build/font_load.inc").write_text(a+"\n"+b)
