"""Compile the original map choice callback and phase loop for isolated tests."""
from pathlib import Path
import re,sys
island=sys.argv[1:]==['--island']

root=Path("../src/overlay000")
def unit(addr):
    return (root/("func_ov000_021"+addr+".c")).read_text()
def regs(s):
    return re.sub(r"\*\(volatile (u16|u32|unsigned) \*\)0x040000(..)",r"*(volatile \1 *)(host_io+0x\2)",s)

s=unit("ad660")
body=s[s.index("void func_ov000_021ad660("):]
# Use the same file view and sprite lifetime as the keyboard and map.
src="""#include "host2d.h"
#include "choice_widget.h"
#include "card.h"
#include <stdlib.h>
extern int host_text_bg(BackgroundLoad *);
extern void *func_0201d4b4(int);
extern const unsigned short data_020b4748[16];
extern void Task_InvokeLocked(void *);
extern void *choice_window(void);
typedef struct { int x,y,z; } Vec;
extern void func_ov000_021b33f8(ChoiceWidget *,Vec);
extern const Vec data_ov000_021b5650;
typedef struct { const char *p[3]; } Table;
static const Table data_ov000_021b5644={{"/Map/Menue_2Tak.LZ5bg","/Map/Menue_3Tak.LZ5bg","/Map/Menue_4Tak.LZ5bg"}};
typedef SpriteFiles Req;
static const Req data_ov000_021b568c={"map/SitaMapButton.LZNCER","map/SitaMapButton.LZNANR",
                                       "map/SitaMapButton.LZNCGR","map/SitaMapButton.LZNCLR"};
typedef struct { char pad[0x2a4]; unsigned low:21,index:2,high:9; } WindowFlags;
extern WindowFlags data_ov000_021c758c;
static AnimationBank *bank;
static CellBank *cells;
CellAnimation *choice_buttons[8];
static void *loaded[2];
void choice_buttons_release(void) {
    if (bank) func_0201ef3c(bank,choice_buttons,loaded);
    bank=NULL;
    cells=NULL;
}
""" +s[s.index("typedef struct {\n    unsigned active"):s.index("struct Global")]
src+="""
extern const Pair data_ov000_021b5600[],data_ov000_021b561c[];
extern const unsigned char data_ov000_021b55dc[][2];
// Same 20-byte actor records as the map. +16 holds a callback ID,
// not a truncated pointer. Only mode 0 is currently exercised.
enum { CHOICE_BUTTON=1 };
_Static_assert(sizeof(State)==20,"actor stride");
""" +s[s.index("extern void func_ov000_021ac478"):s.index("void func_ov000_021ad660(")]
body=regs(body).replace("Obj o;","if (arg>=3 || bank) abort();\n    BackgroundLoad o;")
for a,b in [("resource","file"),("mode","layer"),("unk8","map"),("unkc","tileOffset"),("unk10","paletteOffset")]:
    body=body.replace("o."+a,"o."+b)
body=body.replace("func_0201e5b8(&o);","if (!host_text_bg(&o)) abort();")
body=body.replace("object=data_ov000_021c763c;","object=&choice_widget;")
body=body.replace("GX_LoadOBJPltt(data_020b4748,0x1c0,0x20);","MIi_CpuCopyFast(data_020b4748,host_palette+0x3c0,0x20);")
body=body.replace("data_ov000_021c75c4,data_ov000_021c75c8,data_ov000_021c760c","&bank,&cells,choice_buttons").replace("data_ov000_021c758c.out","loaded")
body=body.replace("    func_0201ef90(","""    const u8 *a=func_02006c0c(req.nanr,4,0);
    if (card_length(a)<48 || a[24]!=8 || a[25]) abort();
    func_0201ef90(""")
body=body.replace("p=data_ov000_021c7718;","if (!choice_buttons[7]) abort();\n    p=(State *)((u8 *)choice_window()+0x154);")
body=body.replace("data_ov000_021b55e4[i]","CHOICE_BUTTON")
assert "0x0400" not in body and "host_text_bg" in body
if not island: Path("build/choice_setup.c").write_text(src+body)

s=unit("ae95c")
s=s[:s.index("typedef struct { char pad[0x78]")]+"""typedef struct { char pad[0x26c]; Flags flags; Selection selection;
 struct { unsigned low:14, mask:8, high:10; } display; } State;
extern Initial data_ov000_021c758c;
extern void *choice_window(void);
extern char *choice_text[2];
extern void choice_release(void);
extern void func_ov000_021ad660(unsigned);
""" +s[s.index("extern void func_ov000_021ab4bc"):]
s=s.replace("extern void func_ov000_021b3544(void *);","").replace("func_ov000_021ae95c(void)","choice_tick(void)")
start=s.index("  if(s->flags.bits.mode==1)")
stop=s.index("  func_ov000_021ae510(s->selection")
if island:
    s=s[:start]+"""  if(s->flags.bits.mode==1) {
   extern void update_menu_back(void *);
   unsigned *record=(unsigned *)((unsigned char *)s+0x154);
   if(record[4]!=1) abort();
   update_menu_back(record);
  }
"""+s[stop:]
    guard="if (s->flags.bits.mode>1) abort();"
else:
    s=s[:start]+s[stop:]
    guard="if (s->flags.bits.mode) abort();"
s=s.replace("State *s=&data_ov000_021c75c4;", "State *s=choice_window();\n "+guard)
s=s.replace("s->widget","&choice_widget")
s=s.replace("func_ov000_021adb58(s->flags.bits.index);","func_ov000_021ad660(s->flags.bits.index);")
s=s[:s.index("  func_ov000_021adfc4(s->a")]+"""  func_ov000_021adfc4(choice_text[0],choice_text[1]);
  s->flags.raw |= 0x800;
  choice_release();
  """+s[s.index("s->selection.high++;",s.index("s->b=0;")):]
s=regs(s)
assert "0x0400" not in s
Path("build/variant/choice_tick.c" if island else "build/choice_tick.c").write_text('#include "choice_widget.h"\n#include <stdlib.h>\nextern unsigned char host_io[];\n'+s)
