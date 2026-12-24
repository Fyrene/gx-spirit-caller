"""Generate full-width text side storage and bind the shared window view."""
from pathlib import Path

root=Path("../src/overlay000")
src=(root/"func_ov000_021ae394.c").read_text()
# Keep the 32-bit region intact. Both strings are used only by 021ae95c.
src=src.replace("unsigned int index, int a, int b,", "unsigned int index, char *a, char *b,")
src=src.replace("data_ov000_021c758c.a = a;", "choice_text[0] = a;")
src=src.replace("data_ov000_021c758c.b = b;", "choice_text[1] = b;")
assert src.count("choice_text")==2
Path("build/choice_init.c").write_text("char *choice_text[2];\n"+src)
src=(root/"func_ov000_021ae69c.c").read_text()
assert src.count("extern State data_ov000_021c75c4;")==1
src=src.replace("extern State data_ov000_021c75c4;",'''
#include <stddef.h>
_Static_assert(offsetof(State,flags)+0x38==offsetof(Initial,flags),"choice flags");
_Static_assert(offsetof(State,selection)+0x38==offsetof(Initial,selection),"choice index");
extern void *choice_window(void);
#define data_ov000_021c75c4 (*(State *)choice_window())''')
Path("build/choice_input.c").write_text(src)

# Preserve all ten selector cases. OBJ addresses use the same storage as GX_LoadOBJ.
src=(root.parent/"main/func_0201d530.c").read_text()
src=src.replace("int func_0201d530(", "void *func_0201d530(")
src=src.replace("return 0x6400000;", "return host_obj_tiles[0];")
src=src.replace("return 0x6600000;", "return host_obj_tiles[1];")
assert src.count("host_obj_tiles")==2
Path("build/0201d530.c").write_text("extern unsigned char host_obj_tiles[2][0x40000];\n"+src)
src=(root/"func_ov000_021add24.c").read_text()
src=src.replace("int a0,", "char *a0,").replace("021ac7dc(int a)", "021ac7dc(signed char *a)").replace("021ac7dc(a0)", "021ac7dc((signed char *)a0)")
Path("build/choice_center.c").write_text(src)

# The second DS text cursor starts at 0x214, unaligned for a native end
# pointer. Both are scratch for this call. Leave shared flags at DS offsets.
src=(root/"func_ov000_021adfc4.c").read_text()
src=src.replace("#include <nitro/std.h>", """#include <stdint.h>
#include <string.h>
#include <stdlib.h>
extern void *choice_window(void);
#define data_ov000_021c75c4 ((char *)choice_window())""")
src=src.replace("extern char data_ov000_021c75c4[];", "")
src=src.replace("extern int func_0201d", "extern void *func_0201d")
src=src.replace("offset + func_0201d530(2)", "offset + (unsigned char *)func_0201d530(2)")
src=src.replace("next + func_0201d530(2)", "next + (unsigned char *)func_0201d530(2)")
src=src.replace("void *, char *, int,", "void *, char *, uintptr_t,")
src=src.replace("int vram;", "unsigned char *vram;").replace("int destAddr;", "unsigned char *destAddr;")
src=src.replace("offset+vram,", "(uintptr_t)(offset+vram),").replace("buf,destAddr,", "buf,(uintptr_t)destAddr,")
src=src.replace("char storage[0x40];", "_Alignas(8) char title[56], row[56];\n    char storage[0x40];")
src=src.replace("m+0x1e0","title").replace("m+0x214","row")
# The line splitter has a 64-byte local array. Reject an oversized line
# before copying the message into the DS region preceding the task at +154.
src=src.replace("STD_CopyString(m+0x9c, lines);", r"""if (strlen(lines)>=0x154-0x9c) abort();
        for (const char *p=lines; *p; ) {
            size_t length=strcspn(p,"\n");
            if (length>=sizeof storage) abort();
            p+=length;
            if (*p) ++p;
        }
        strcpy(m+0x9c, lines);""")
assert src.count("(uintptr_t)")==2 and "STD_" not in src and src.count("choice_window")==2
Path("build/choice_draw.c").write_text(src)

# Generate one translation unit, so all six accessors agree on the same
# native widget layout. Avoid passing the original 32-bit VRAM address
# directly to the glyph renderer.
def widget_body(addr):
    text=(root/f"func_ov000_021b{addr}.c").read_text()
    return text[text.index(f"void func_ov000_021b{addr}("):]

widget="""#include "choice_widget.h"
#include <nitro/mi.h>
#include <stdlib.h>
extern void func_02005374(void *,char *,uintptr_t,int,int,int);
extern void *func_0201d530(int);
extern int func_0201e928(int);
extern void func_02001d0c(void *,int,int);
extern void func_02001d68(int);
extern void func_02001c98(unsigned,unsigned);
extern char data_02102c90[];
extern struct { int field0; unsigned mode:3; } data_02104f4c;
"""
init=widget_body("3314").replace("Obj *obj","ChoiceWidget *obj").replace("sizeof(Obj)","sizeof(*obj)")
for old,new in {"value":"offset","arg":"which","x":"width","y":"height","w":"style","h":"slot",
                "a":"palette","b":"colorA","c":"colorB","callback":"draw"}.items():
    init=init.replace(f"obj->{old} =",f"obj->{new} =")
widget+=init
widget+=widget_body("3414").replace("State *","ChoiceWidget *").replace("state->flag","state->enabled")
widget+=widget_body("342c").replace("State *","ChoiceWidget *")
widget+="""
static void *func_ov000_021b3458(const ChoiceWidget *obj) {
    int layer=func_0201e928(obj->which);
    unsigned cap=layer==4 ? 0x40000 : 0x20000;
    unsigned w,h;
    func_ov000_021b342c(obj,&w,&h);
    if (!layer || obj->offset>cap || w*h*32>cap-obj->offset) abort();
    return (unsigned char *)func_0201d530(layer)+obj->offset;
}
"""
update=widget_body("3474").replace("Object *","ChoiceWidget *").replace("int width, height;","unsigned width, height;")
update=update.replace("obj->source, dest,", "obj->source, (uintptr_t)dest,").replace("obj->palette","obj->font")
widget+=update
sprites=(root/"func_ov000_021b3544.c").read_text()
widget+=sprites[sprites.index("typedef struct {\n    union"):sprites.index("extern void func_ov000_021b3474")]
widget+=sprites[sprites.index("extern int func_0201e954"):].replace("State *state","ChoiceWidget *state").replace(
    "MIi_CpuClear16(0, (int)sprite, 8);","if (!sprite) abort();\n            MIi_CpuClear16(0, sprite, 8);")
assert "obj->slot = h;" in widget and "obj->draw = func_02005374;" in widget
# A selection reuses the line buffer filled by 021adfc4. The temporary
# 64-byte string is consumed synchronously by 021b3474.
widget+="""
typedef struct { int x,y,z; } Vec;
ChoiceWidget choice_widget;
"""
widget+=widget_body("33d8").replace("Obj *obj, unsigned int value","ChoiceWidget *obj, char *value").replace(
    "obj->value","obj->source").replace("obj->mode","obj->font").replace("obj->enabled","obj->dirty")
widget+=widget_body("33f8").replace("Object *","ChoiceWidget *").replace("obj->pos = pos;", "memcpy(obj,&pos,sizeof pos);")
select=(root/"func_ov000_021ae2cc.c").read_text()
select=select[select.index("typedef struct { unsigned int low:21"):]
select=select.replace("extern char data_ov000_021c7660[];", "extern void *choice_window(void);")
select=select.replace("extern Object data_ov000_021c763c[];", "")
select=select.replace("021add24(int a0","021add24(char *a0").replace("021add24((int)text","021add24(text")
select=select[:select.index("extern void func_ov000_021b33d8")]+select[select.index("void func_ov000_021ae2cc("):]
select=select.replace("unsigned int obj = (unsigned int)data_ov000_021c763c;", "ChoiceWidget *obj=&choice_widget;")
select=select.replace("data_ov000_021c7660", "(char *)choice_window()+0x9c").replace("(Object *)obj","obj")
select=select.replace("    func_ov000_021b3474(obj);", "    func_ov000_021b3474(obj);\n    obj->source=NULL;")
assert "Object" not in select and "obj->source=NULL" in select
Path("build/choice_widget.c").write_text(widget+select)

# 021ad084 installs two sequences at +0x40. 021ad660 installs a different
# eight-sequence bank at +0x48. They cannot share native pointer slots.
cursor=(root/"func_ov000_021ad49c.c").read_text()
cursor=cursor[cursor.index("void func_ov000_021ad49c("):]
cursor=cursor.replace("int a4,", "int *a4,").replace("char *o = data_ov000_021c7604[idx];", """if ((unsigned)idx>=2 || !choice_cursor[idx]) abort();
    CellAnimation *o=choice_cursor[idx];""")
cursor=cursor.replace("func_0201e800(o, (unsigned short)a1);", "abort(); /* Only the automatic (-1) mode is bound. */")
cursor=cursor.replace("func_0201e964(1, *(int *)(o + 44), a4, 0, 0, 0, a3, a2, 115712, 416, a5, 0);",
    "if (!host_draw_cell(1,o->cellBank,o->cell,a4,115712,416,a3,a2,a5,0)) abort();")
cursor=cursor.replace("func_0201e7ec(o, 1);","o->control.active=1;")
assert "func_0201e" not in cursor
Path("build/choice_cursor.c").write_text("""#include "host2d.h"
#include <stdlib.h>
CellAnimation *choice_cursor[2];
"""+cursor)
move=(root/"func_ov000_021ae510.c").read_text()
move=move.replace("int a4,", "int *a4,").replace("(int)&s->outx","&s->outx")
move=move.replace("extern State data_ov000_021c75c4;", """extern void *choice_window(void);
#define data_ov000_021c75c4 (*(State *)choice_window())""")
assert "int *a4," in move and "(int)&" not in move
Path("build/choice_move.c").write_text(move)
