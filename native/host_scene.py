"""Generate native declarations and mechanically redirect literal hardware access."""
from pathlib import Path
import re
import sys

root = Path("../include/game")
header = (root/"scene2d.h").read_text()
header = header[:header.index('#include')] + header[header.index('/* Registers.'):]
header = re.sub(r'0x0400([01][0-9a-f]{3})', r'(host_io+0x\1)',header)
header = re.sub(r'0x0500([0-9a-f]{4})',r'(host_palette+0x\1)',header)
for address,buf in [('0x06800000','host_vram'),('0x07000000','host_oam'),('0x07000400','(host_oam+1024)')]:
    header=header.replace(address,buf)
header = header.replace('((n) << 12)','((n) * 4096)')
a=header.index('typedef struct {',header.index('/* The state that all scenes share'))
b=header.index('extern SharedState',a)
Path('build/shared.h').write_text(header[a:b])
header=header[:a]+header[b:]
a=header.index("/* The saved game")
b=header.index("extern void PlayerTitle",a)
header=header[:a]+header[b:]
a=header.index("enum {\n    LANGUAGE_JAPANESE")
b=header.index("extern struct",a)
header=header[:a]+header[b:]
header=header.replace('extern struct {','extern struct HostHeap {',1)
header=header.replace('func_02006c0c','host_file')
core=(root/"ov018_core.h").read_text()
header+=core[core.index('/* gOv018_BgFiles'):core.index('/* How wide')]
header=header.replace("u32 width, height;","_Alignas(void *) u32 width; u32 height;")
header=header.replace("int callback[4];","int callback[4]; unsigned sequenceIndex;")
header=header.replace("((y) << 16)", "((u32)(y) << 16)")
Path("build/scene2d.h").write_text(header)
if sys.argv[1:] == ["--headers-only"]:
    raise SystemExit(0)

title=Path("../src/overlay018/ov018_title.c").read_text()
title=title.replace('#include "game/ov018_core.h"','#include "host2d.h"')
title=title.replace('func_02006c0c','host_file').replace('int n, map, text;', 'intptr_t n, map, text;')
for prefix in ['G2_GetBG0','func_0202c0c0']:
    title=title.replace('(int)'+prefix,'(intptr_t)'+prefix)
for addr,reg in [('0x04000000','REG_DISPCNT'),('0x04001000','REG_DB_DISPCNT')]:
    title=title.replace('*(u32 *)'+addr,reg).replace('(DisplayControl *)'+addr,'(DisplayControl *)&'+reg)
title=title.replace('display[0x400]', 'REG_DB_DISPCNT')
Path("build/ov018_title.c").write_text(title)

# Reuse Latin metrics, wrapping, glyph drawing and shadow code. Use native
# pointers for the source font, destination tiles and cursor end position.
def main_unit(key):
    return Path("../src/main/func_0200"+key+".c").read_text()


units=[]
for key in ("1f18","2538"):
    src=main_unit(key)
    start=src.index("static inline u32 read")
    end=src.index("\n}",start)+2
    reader=src[start:src.index("(",start)]
    src=src[:start]+reader+"(uintptr_t src) { u32 v; memcpy(&v,(void *)src,4); return v; }"+src[end:]
    src=src.replace("u32 src,", "uintptr_t src,").replace("pixels(","shadow_pixels(")
    src=src.replace("(a >> (32 - shift))","(shift ? a >> (32 - shift) : 0)")
    src=src.replace("b >> (32 - shift)", "shift ? b >> (32 - shift) : 0")
    src=src.replace("u32 rows[8]","u32 rows[8]")
    if key=="2538":
        src=src.replace("typedef struct { u32 rows[8]; } Tile;","")
    units.append(src)

src=main_unit("3f70").replace("extern Font data_02102c7c;", "Font data_02102c7c;")
src=src.replace("unsigned unused5:11;","unsigned shadow:4; unsigned unused5:7;")
src=src.replace("int a2,", "uintptr_t a2,").replace("Text *, int, int,", "Text *, int, uintptr_t,")
src=src.replace("unsigned char *widths;","unsigned char *widths=NULL;")
src=src.replace("    ctx->end = 0;", "    if (!widths) return;\n    ctx->end = 0;")
units.append(src)
for key in ("4f58.legacy_sp3","5088","54a4.sp1p2"):
    src=main_unit(key)
    start=src.index("int func_020054a4(" if key.startswith("54") else "void func_0200"+key[:4]+"(")
    src=src[start:].replace("func_02004ef4(","func_02003f70(")
    src=src.replace("void *a, char *b, int c,","TextState *a, char *b, char *c,")
    src=src.replace("void *a0, char *a1, int a2,","TextState *a0, char *a1, char *a2,")
    src=src.replace("const char *text","char *text")
    src=src.replace("(int)text","text").replace("(int)b, c,", "b, (uintptr_t)c,")
    src=src.replace("(int)a1, a2,", "a1, (uintptr_t)a2,")
    src=src.replace("func_02003f70(","func_02003f70((Text *)")
    units.append(src)
Path("build/font.inc").write_text("\n".join(units[:3]))
Path("build/text.inc").write_text("\n".join(units[3:]))
with Path("build/ov018_title.c").open("a") as f:
    f.write("\nint title_pending_bg(void) { return gOv018_Title.bgWaiting; }\n")
