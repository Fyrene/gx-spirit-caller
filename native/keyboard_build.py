"""Preserve shared keyboard offsets when compiling the original units for x64."""
from pathlib import Path
import re
root=Path("../src/overlay005")
out=Path("build/keyboard")
out.mkdir(parents=True,exist_ok=True)
def adapt(addr,*changes):
    source,=root.glob("*021a"+addr+".c")
    s=source.read_text()
    for old,new in changes:
        assert s.count(old)==1,(source,old)
        s=s.replace(old,new)
    s=re.sub(r'\(volatile (u16|u32|int|unsigned int) \*\)0x0?400([0-9a-f]{4})',
             r'(volatile \1 *)(host_io+0x\2)',s)
    (out/source.name).write_text('#include "keyboard_refs.h"\n'+s)

adapt("d018",("d018(int a,","d018(char *a,"),("f_44 = a;","f_44 = keyboard_bind_name(a);"))
adapt("d030",("d030(int a,","d030(char *a,"),("f_8 = a;","f_8 = keyboard_bind_font(a);"))
adapt("d060",("    func_ov005_021adf3c(p);","    if (!func_ov005_021adf3c(p)) return 0;"),("char *source;","uint32_t source;"),
      ("char *source =","uint32_t source ="),
      ("} State;",''' } State;
_Static_assert(__builtin_offsetof(State,source)==0x44,"source reference");
_Static_assert(__builtin_offsetof(State,text)==0x48,"text");
_Static_assert(__builtin_offsetof(State,widths)==0x68,"widths");'''),
      ("strcpy(p->text, p->source);","strcpy(p->text, keyboard_name(p->source));"))
adapt("d20c",("func_0201ef3c(o[12], &o[14], &o[15]);","keyboard_release(o);"),
      ("strcpy(o[17], &o[18]);","strcpy(keyboard_name(o[17]), (char *)&o[18]);"))
adapt("cb50",("    func_ov005_021ad060(data_ov005_021b1e6c);","    if (!func_ov005_021ad060(data_ov005_021b1e6c)) abort();"),
      ("    func_02005bfc(3);","    host_set_tile_planes(1); func_02005bfc(3);"),
      ("#include <nitro/mi.h>","#include <nitro/mi.h>\n#include <stdlib.h>\nextern void host_set_tile_planes(int);"),
      ("if (data_02104f4c.language == 0) {","if (data_02104f4c.language == 0) {\n        abort(); /* Japanese font path is not bound */"),
      ("        if (data_ov005_021b1e4c.c) func_0200197c(4,data_ov005_021b1e4c.c,data_ov005_021b1e4c.d);",""),
      ("        else func_020018d4(4);",""),
      ("func_0200197c(int,int,int)","func_0200197c(int,void *,int)"),
      )
adapt("ef74",("int buffer=G2S_GetBG2CharPtr();","char *buffer=G2S_GetBG2CharPtr();"),
      ("func_02004f58(int a, char *b, int c,","func_02004f58(void *a, char *b, char *c,"),
      ("(int)&data_02102c90, p->text","&data_02102c90, (char *)p->text"))
adapt("f8ec",("(unsigned char *)0x06600000 + offset","keyboard_obj(offset)"))

# Use the common scene2d descriptor. Its first member is a host pointer.
src=(root/"func_ov005_021adf3c.c").read_text()
state=src[src.index("typedef struct { int f0,f4; } Out;"):src.index("extern state_t")]
paths=src[src.index("extern char data_ov005_021b1b84"):src.index("extern void func_02001d0c")]
code=src[src.index("extern int func_02034784"):]
for old,new in [
    ("data_02102c90,","&data_02102c90,"),
    ("Obj o;","BackgroundLoad o;"),("    Req req;",""),
    ("int base;","char *base;"),("(char *)0x06600000","keyboard_obj(0)"),
    ("(int)(vram","(vram"),("o.a=(int)","o.a="),("o.a","o.file"),
    ("o.c=","o.map="),("o.enabled","o.useExtendedPalette"),
    ("o.palette","o.paletteOffset"),("o.bank","o.extendedSlot"),("o.offset","o.tileOffset"),
    ("func_0201e5b8(&o);","if (!func_0201e5b8(&o)) return 0;"),
    ("    req=data_ov005_021b157c;",""),
    ("func_0201ef90(&p->a,&p->b,&p->c,0xee80,0,2,&req,1,0x200,&p->out);",
     "if (!keyboard_resources((int *)p)) return 0;"),
    ("(volatile unsigned int *)0x04000000","(volatile unsigned int *)host_io"),
    ("(volatile unsigned int *)0x04001000","(volatile unsigned int *)(host_io+4096)")]:
    assert old in code,old
    code=code.replace(old,new)
(out/"func_ov005_021adf3c.c").write_text('''#include "host2d.h"
#include "card.h"
#include "keyboard_refs.h"
extern void func_02001d84(void *,int,int);
''' + state+paths+code)

def input_unit(name,changes):
    s=(root/name).read_text()
    for old,new in changes:
        assert old in s,old
        s=s.replace(old,new)
    s=re.sub(r'\(volatile unsigned(?: int)? \*\)0x0400([0-9a-f]{4})',
             r'(volatile unsigned *)(host_io+0x\1)',s)
    (out/name).write_text('#include "keyboard_refs.h"\n'+s)

input_unit("func_ov005_021ae5a4.c",[
    ("data_ov005_021b1ab2, data_ov005_021b1a76;","data_ov005_021b1ab2, data_ov005_021b1a76[5];"),
    ("&data_ov005_021b1a44[i+6]","&data_ov005_021b1a76[i+1]"),
    ("021aeefc(int,","021aeefc(void *,"),
    ("021aeefc((int)s,","021aeefc(s,"),
    ("021b1000(Dialog *)","021b1000(void)"),("021b1000(&data_ov005_021b224c)","021b1000()")])
input_unit("func_ov005_021aeefc.c",[("021aeefc(int a0","021aeefc(void *a0")])
input_unit("func_ov005_021b1000.c",[])
input_unit("func_ov005_021b103c.c",[("((s->height - delta","((unsigned)(s->height - delta")])
input_unit("func_ov005_021b1388.c",[
    ("(int)&sprite","&sprite"),("(int)func_02005dac","func_02005dac"),
    ("void *func_020061ac","int func_020061ac")])
# The original loop scans through the string terminator. Ensure it exists on x64.
input_unit("func_ov005_021afba0.c",[("char buf[32];","char buf[32]={0};")])
dialog=(root/"func_ov005_021b0b30.c").read_text()
dialog=dialog[dialog.index("typedef struct { int pad[3]"):dialog.index("extern state_t")]+dialog[dialog.index("extern char data_ov005_021b224c"):dialog.index("extern void func_02001d0c")]+dialog[dialog.index("#define BG0"):]
for old,new in [
    ("Obj obj;","BackgroundLoad obj;"),("int vram;","char *vram;"),
    ("(int)Vram_GetBankBaseCD()","(char *)Vram_GetBankBaseCD()"),
    ("(int)(vram","(vram"),("data_02102c90","&data_02102c90"),
    ("(unsigned int)func_02006c0c","func_02006c0c"),("obj.mode","obj.layer"),
    ("obj.addr","obj.tileOffset"),("obj.flag","obj.useExtendedPalette"),
    ("obj.size","obj.paletteOffset"),("obj.unk8","obj.map"),
    ("func_0201e5b8(&obj);","if (!func_0201e5b8(&obj)) abort();"),
    ("OS_SPrintf(buf,func_0202c0c0(31));",'snprintf(buf,sizeof buf,"%s",func_0202c0c0(31));')]:
    assert old in dialog,old
    dialog=dialog.replace(old,new)
dialog=re.sub(r'\(volatile unsigned int \*\)0x0400([0-9a-f]{4})',r'(volatile unsigned *)(host_io+0x\1)',dialog)
(out/"func_ov005_021b0b30.c").write_text('''#include "host2d.h"
#include "nitro/g2.h"
#include "nitro/os_format.h"
#include "card.h"
#include <stdlib.h>
'''+dialog)

input_unit("func_ov005_021ad35c.c",[
    ("Assets *assets;","u32 assets;"),
    ("extern int func_02034810(void);","#include <stdlib.h>"),
    ("int tile=func_02034810();","abort(); /* wireless play is not available */ int tile=0;"),
    ("extern void *func_020061ac","extern int func_020061ac"),
    ("data_ov005_021b1a76,data_ov005_021b1ab2","data_ov005_021b1a76[5],data_ov005_021b1ab2"),
    ("data_ov005_021b1a44[p->index+6]","data_ov005_021b1a76[p->index+1]"),
    ("data_ov005_021b1a44[zone+6]","data_ov005_021b1a76[zone+1]"),
    ("r=&data_ov005_021b1a76;","r=data_ov005_021b1a76;"),
    ("(int)p,(u16 *)0x050006b8","0,(u16 *)(host_palette+0x6b8)"),
    ("extern int func_ov005_021b0a10","extern unsigned char host_palette[0x800];\nextern int func_ov005_021b0a10"),
    ("func_ov005_021aee84((int)p","func_ov005_021aee84(0"),
    ("func_0201e964(2,(p)->assets->sprites+(cell)*8,pos,0,0,0,slot,priority,0xee80,0,0,0)",
     "keyboard_cell((p)->assets,cell,pos,slot,priority)")])
