"""Rebind MMIO and overlapping BSS views for the original overlay 11 setup."""
from pathlib import Path
import re

def unit(n,folder=0):
    root=Path("../src/overlay%03d"%folder)
    name=("ov000_" if n=="021ab21c" else "func_ov%03d_"%folder)+n+".c"
    s=(root/name).read_text()
    s=re.sub(r"^#include .*?$","",s,flags=re.M)
    s=re.sub(r"0x0?400([01][0-9a-f]{3})\b",r"(host_io+0x\1)",s)
    s=s.replace("0x6800000","host_vram").replace("0x7000000","host_oam").replace("0x5000000","host_palette")
    return s

parts=[]
for n in ["021ab21c","021ab850","021ab474","021ab258","021ab798","021ab6ec","021ab740","021ab8f8"]:
    s=unit(n)
    if n=="021ab258":
        s=s.replace("Window","MapWindow").replace("Display","MapDisplay")
        s=s.replace("extern MapDisplay data_ov000_021c7540[];","")
        s=s.replace("data_ov000_021c7540[display]","(*(MapDisplay *)(display_ram+16+44*display))")
    if n=="021ab798":
        s=s.replace("extern Bits_ov000_021ab798 data_ov000_021c7588;","")
        s=s.replace("&data_ov000_021c7588","(Bits_ov000_021ab798 *)(display_ram+88)")
        s=s.replace("factor << 4","factor * 16")
    if n in ("021ab6ec","021ab740"):
        s=s.replace("extern struct State data_ov000_021c7588[];","")
        s=s.replace("unsigned address = (unsigned)data_ov000_021c7588;","char *address = display_ram+88;")
        # ARM unsigned byte result saturates for the zero-duration initialization call.
        s=s.replace("((b >> 1) + 0xff) / b","b ? ((b >> 1) + 0xff) / b : 255")
        s=s.replace("struct State","struct FadeState"+n)
    if n=="021ab8f8":
        s=s.replace("extern Display data_ov000_021c7530[];","")
        s=s.replace("extern void func_0208e2f4(unsigned short *, int, int);","")
        s=s.replace("&data_ov000_021c7530[i]","(Display *)(display_ram+44*i)")
        s=s.replace("G2x_SetBlendAlpha_((int *)","G2x_SetBlendAlpha_((volatile u16 *)")
        s=s.replace("extern void func_ov000_021ab474();","")
        s=s.replace("func_ov000_021ab474(i);","func_ov000_021ab474(i,display->mode);")
    parts.append(s)
s=unit("021ceebc",11)
s=re.sub(r"extern struct (State|ModeState|Point).*?;","",s)
s=s.replace("&data_ov011_021d403c","(struct ModeState *)(map_ram+0x3c)")
s=s.replace("data_ov011_021d4000.f2a0","((struct State *)map_ram)->f2a0")
s=s.replace("void func_ov011_021ceebc",'''extern const struct Point data_ov011_021d300c[];
static struct Point data_ov011_021d3034[5];
void func_ov011_021ceebc''').replace("struct Point *p;","const struct Point *p;")
parts.append(s)
s=unit("021ca0c4",11)
s=s[s.index("int func_ov011_021ca0c4(void) {"):]
s=s.replace("data_ov011_021d403c","(map_ram+0x3c)").replace("data_ov011_021d4000","map_ram")
parts.append(s)
Path("build/map.inc").write_text("\n".join(parts))

# Use the title header's native typed declaration instead of ARM pointer-sized ints.
source=Path("../src/main/func_0201ef90.c").read_text()
body=source[source.index("    int t20[9]"):]
for old,new in [("int h;","void *h;"),("r->f0","r->ncer"),("r->f4","r->nanr"),
                ("r->f8","r->ncgr"),("r->fc","r->nclr"),
                ("out->f0","out[0]"),("out->f4","out[1]"),
                ("(int)a1","a1"),("(int)a0","a0"),("(int)&","&"),
                ("(int *)*a0","*a0"),("*(int *)(x4 + 4) = s3;",""),
                ("func_0201ee1c((int *)x4, s0, s1, t0c, s4);",
                 "host_obj_palette(x4,s0,s1,s3,s4);"),
                ("Task_InvokeLocked(h);","(void)h; /* pack-owned */")]:
    body=body.replace(old,new)
prototype="""void func_0201ef90(AnimationBank **a0,CellBank **a1,CellAnimation **a2,
 int a3,int s0,int s1,SpriteFiles *r,int s3,int s4,void **out) {
    void *x8,*x4;
"""
loader=unit("021cb574",11)
loader=loader[loader.index(" *(volatile unsigned short *)"):loader.index(" func_ov000_021af4d8(0,66")]
loader=loader.replace("cfg=*(const Config *)data_ov011_021d30f8;","").replace("extra=data_ov011_021d2fd4;","")
loader=loader.replace("func_0201e7e0();","")
for i in range(5):
    dest=f"sets[{i}]"
    args=",".join([f"&{dest}.bank",f"&{dest}.cells",f"{dest}.sprites"])
    loader=re.sub(r"func_0201ef90\(&data_ov011_\w+,&data_ov011_\w+,&data_ov011_\w+,",
                  f"func_0201ef90({args},",loader,count=1)
    loader=loader.replace(f"&cfg.a[{i}]" if i<4 else "&extra",f"&{dest}.files")
    loader=re.sub(r"&data_ov011_021d\w+\);",dest+".loaded);",loader,count=1)
Path("build/map_sprites.inc").write_text(prototype+body+"\nstatic void load_objects(void) {\n"+loader+"}\n")

# Keep the DS actor records at stride 20. Native pointers live outside this array.
actor=unit("021cb574",11)
decl=next(line for line in actor.splitlines() if line.endswith("} Actor;"))
loop=actor[actor.index(" for(i=0;i<5u;i++)"):actor.rindex(" func_ov011_021d2c64(")]
loop=loop.replace("s->actors[i]","actors[i]").replace("func_ov011_021cc4c8","MAP_DRAW_BUTTON")
loop=loop.replace("data_ov011_021d41a0","records")
source=unit("021ca324",11)
start=source.index("    *(int *)(s + 0x294) = func_02006c0c")
body=source[start:].replace("*(int *)(s + 0x294)","area.file").replace("*(int *)(s + 0x28C)","area.tiles")
body=body.replace("*(int *)(s + 0x290)","area.map").replace("func_02006c0c(r5, 4, 0)","area_data")
body=body.replace("func_0201d710()","func_0201d710(area.file)")
body=body.replace("*(int *)(s + 0x29C)","area.flags")
units=[]
for addr in ("d620","d710","d738","d6f8","d6b4"):
    text=Path("../src/main/func_0201"+addr+".c").read_text()
    if addr!="d620":
        text=text[text.index("\n",text.index("extern "))+1:]
    text=text.replace("int func_0201d6f8(int arg", "u8 *func_0201d6f8(void *arg")
    text=text.replace("return func_0201d620(arg,", "return (u8 *)func_0201d620(arg,")
    text=text.replace("func_0201d6b4(int x)","func_0201d6b4(void *x)").replace("*r = func_0201d620","*r = (u8 *)func_0201d620")
    units.append(text)
Path("build/resource_blocks.c").write_text("\n".join(units))
Path("build/area.inc").write_text("""
extern void *func_0201d710(void *);
extern u8 *func_0201d6f8(void *);
extern int func_0201d6b4(void *);
static void area_load(void) {
"""+body+"\n"+decl+"""
typedef struct { u16 a,b; } Pair;
extern const Pair data_ov011_021d2fe4[],data_ov011_021d2ff8[];
extern const u8 data_ov011_021d2fb4[][2];
extern void func_ov000_021ac478(Actor *,unsigned,unsigned,unsigned,unsigned);
extern void func_ov000_021ac508(int *,int,int);
extern void func_ov000_021ac530(void *,int);
_Static_assert(sizeof(Actor)==20,"EUR actor stride");
static Actor *actors[5];
static void actors_init(void) {
    Actor *records=(Actor *)(map_ram+0x1a0);
    Actor *actor;
    int i;
    enum { MAP_DRAW_BUTTON=1 }; /* callback ID, no host pointer in the DS record */
"""+loop+"}\n")

# Reassemble the two adjacent EUR byte arrays before indexing their six pairs.
base11=Path("../src/overlay011")
sizes=(base11/"data_ov011_021d2fc8.c").read_text().split("const Ov011Bytes1 ")[1]
values=re.findall(r"0x[0-9a-fA-F]{2}\b",sizes)
assert len(values)==12
pieces=["""#include "host2d.h"
#include "card.h"
extern unsigned char data_ov011_021d4000[];
extern void *map_view(void);
extern const char *map_resource(unsigned);
extern void Task_Invoke(void *);
extern int trigger_missing(const char *);
static const unsigned char dimensions[12]={"""+",".join(values)+"};\n"]
for name in ('func_ov011_021cca04','Bg_SetScroll','func_ov011_021cb3b4'):
    text=(base11/(name+'.c')).read_text()
    text=re.sub(r'^#include .*|^extern .*data_ov011_.*;', '',text,flags=re.M)
    text=text.replace('= data_ov011_021d403c;', '= map_view();').replace('= &data_ov011_021d403c;', '= map_view();')
    text=text.replace('0x04000010','(host_io+16)').replace('0x04000014','(host_io+20)')
    text=text.replace('data_ov011_021d2fc8[','dimensions[').replace('data_ov011_021d2fc9[','dimensions[1+')
    if name.endswith('b3b4'):
        text=text[text.index('struct View {'):].replace('Obj cfg;', 'BackgroundLoad cfg;')
        fields=dict(resource='file',kind='layer',a='width',b='height',f8='map',fc='tileOffset',f10='paletteOffset',
                    enabled='useExtendedPalette',z='extendedSlot',c='left',d='top',e='right',f='bottom',flag16='useArea')
        text=re.sub(r'cfg\.(\w+)',lambda m:'cfg.'+fields.get(m[1],m[1]),text)
        text=text.replace('data_ov011_021d38d0[s->kind]', 'map_resource(s->kind)').replace('data_ov011_021d38a8[10]', 'map_resource(0)')
        text=text.replace('case 1: {','case 1: {\n        if (!s->kind || s->kind>5) { trigger_missing("region outside table"); return; }')
        text=text.replace('    func_0201e5b8(&cfg);','    if (!cfg.file || !func_0201e5b8(&cfg)) { trigger_missing("BGDT upload"); return; }')
    pieces.append(text)
Path("build/map_view.c").write_text("\n".join(pieces))
