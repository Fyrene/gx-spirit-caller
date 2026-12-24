"""Compile the bounded opening path of the EUR event VM and original window animation."""
from pathlib import Path

def unit(n):
    return next(Path("../src/overlay000").glob("*021"+n+".c")).read_text()

parts=[]
fade=unit("b2db4")
parts.append(fade[:fade.index("extern struct State")]+"""
static struct Fade fade;
"""+fade[fade.index("extern void func_ov000_021ab5ac"):].replace("struct State *p = &data_ov000_021c7c8c;","").replace("p->fade","fade").replace("data_ov000_021c8c8c.fade","fade"))
s=unit("b2b08")
s=s[s.index("extern void func_ov000_021ab520"):].replace("struct Overlay *overlay = &data_ov000_021c7c8c;","")
for prefix in ["overlay->state.","data_ov000_021c8c8c."]:
    for field,alias in zip("previous current step value flag mask".split(),"start end step remaining mode screens".split()):
        s=s.replace(prefix+field,"fade."+alias)
parts.append(s)
s=unit("b2d94")
parts.append(s[s.index("int func_ov000_021b2d94"):].replace("data_ov000_021c8c8c.value","fade.remaining"))
Path("build/event.inc").write_text("\n".join(parts))

def main_unit(code):
    return Path("../src/main/func_0200"+code+".c").read_text()
mono=main_unit("2c3c")
mono=mono[mono.index("static inline u32 expand"):mono.index("static inline u32 mask")]+mono[mono.index("void func_02002c3c"):]
mono=mono.replace("u32 src","uintptr_t src").replace("readword(src)","*(const u8 *)src")
mono=mono.replace("data_02102c7c[4] ? data_02102c7c[1] : data_02102c7c[2]","data_02102c7c.pad[1] ? data_02102c7c.reserved : data_02102c7c.colour")
mono=mono.replace("(a >> (32 - shift))","(shift ? a >> (32 - shift) : 0)")
mono=mono.replace("(b >> (32 - shift))","(shift ? b >> (32 - shift) : 0)")
printer=main_unit("5298")
printer=printer[printer.index("void func_02005298"):]
printer=printer.replace("void *a, int b, int c","Text *a, char *b, uintptr_t c")
# Keep both ink slots and the shadow flag in the same Font as 02003f70.
# Inline colour changes must apply before drawing the current glyph.
for off,field in (("4","reserved"),("8","colour"),("10","pad[1]")):
    printer=printer.replace("*(int *)(data_02102c7c + 0x"+off+")","data_02102c7c."+field)
printer=printer.replace("func_02004ef4((int)a","func_02003f70(a")
Path("build/mono.inc").write_text(mono)
Path("build/printer.inc").write_text(printer)

# Overlay 0 keeps 160-byte portrait records. Keep callback handles in native arrays.
s=unit("acaf8")
s=s[s.index("struct State {"):].replace("void *handles[30];","int handles[30];")
s=s.replace("void **p;","CellAnimation **p;").replace("p = &s->handles[s->index * 3];","p = portraits[(s-people)][s->index*3] ? &portraits[s-people][s->index*3] : NULL;\n    if (!p) return;")
s=s.replace("struct State","struct Actor")
s=s.replace("void func_ov000_021acaf8", """_Static_assert(sizeof(struct Actor)==160,"actor layout");
struct Actor data_ov000_021c9c18[2];
#define people data_ov000_021c9c18
static CellAnimation *portraits[2][24];
void func_ov000_021acaf8""")
s=s.replace("        enabled = 1;","        if (!*p) continue;\n        enabled = 1;")
s=s.replace("        } else {\n            func_0201e800(*p, 0);","        } else {\n            func_0201e800(*p, 0);")
t=unit("acc58")
t=t[t.index("struct Pos"):].replace("extern unsigned char data_ov000_021c758c;","static u8 data_ov000_021c758c;").replace("extern short data_020bef80[];","")
t="\n".join(line for line in t.splitlines() if "extern void *func_0201e964" not in line)
t=t.replace("struct Item *items[28];","int items[28];")
t=t.replace("data_020bef80[((data_ov000_021c758c * 65535 / 255) >> 4) * 2]","data_020bef80[(data_ov000_021c758c * 65535 / 255) >> 4][0]")
t=t[:t.index("  if (p->items[i])")]+"""  CellAnimation *a=portraits[p==(struct Obj *)&people[1]][i];
  if (a) host_obj_cell(a,pos.x,pos.y,p->xscale,p->yscale,p->layer,p->mode);
 }
}
"""
t=t.replace("data_ov000_021c758c","portrait_phase")
t=t.replace("if (!p->visible) return;","if (!p->visible || p->group>=6) return;")
v=unit("b2220")
v=v.replace("extern state_021ac85c_t data_ov000_021c9c18[];","").replace("state_021ac85c_t *p = data_ov000_021c9c18;","state_021ac85c_t *p = (state_021ac85c_t *)people;")
v=v.replace("            func_ov000_021acaac((int *)p);","            return 0;").replace("(i ? -256 : 256) << 12","(i ? -256 : 256) * 4096")
Path("build/portraits.inc").write_text(s+"\n"+t+"\n"+v)
outline=main_unit("2ffc")
outline=outline[outline.index("void func_02002ffc"):].replace("u32 src","uintptr_t src").replace("readWord(src)","*(const u8 *)src")
outline=outline[:outline.index("    if (data_02102c7c.mode")]+"    color=data_02102c7c.pad[1] ? data_02102c7c.reserved : data_02102c7c.colour;\n"+outline[outline.index("    shift ="):]
outline=outline.replace("(a >> (32 - shift))","(shift ? a >> (32 - shift) : 0)").replace("(b >> (32 - shift))","(shift ? b >> (32 - shift) : 0)")
label=main_unit("5374")
label=label[label.index("void func_02005374("):].replace("obj_t *a, int b, int c","Text *a, char *b, uintptr_t c")
label=label.replace("a->f_24.raw","*(u32 *)((u8 *)a+0x24)")
for index,field in ((1,"reserved"),(2,"colour"),(4,"pad[1]")):
    label=label.replace(f"data_02102c7c[{index}]","data_02102c7c."+field)
label=label.replace("func_02004ef4(a","func_02003f70(a")
Path("build/outline.inc").write_text(outline+"\n"+label)
