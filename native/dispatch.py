"""Bind EUR scene indices to native callbacks. Keep saved scene IDs at 32 bits."""
from pathlib import Path
import re
import struct

root=Path("../src/main")


def main_unit(n):
    return (root/("func_0200"+n+".c")).read_text()


table=(root/"data/data_020c4204.s").read_text().split("data_020c4204:")[1]
entries=re.findall(r"\.word (\w+)\s+\.byte ([^\n]+)\s+\.word (\w+)",table)
if len(entries)!=44:
    raise ValueError(len(entries))
out=[]
handlers=(root/"data/data_020c3bc0.c").read_text()
out.append(handlers[handlers.index("int data_020c3bc0[58]"):].replace("(int)func_02000c44","-2"))
out.append("static const Registration registry[]={")
for name,values,_ in entries:
    bank,aux=struct.unpack("<ii",bytes(int(x,16) for x in values.split(",")))
    callback=name if name in ("Ov018_RunTitleScene","func_ov011_021d0afc","Ov014_RunCharaMakeScene") else "NULL"
    out.append(f'    {{"{name}",{bank},{aux},{callback}}},')
out.append("};")
resolver=main_unit("0c4c")
resolver=resolver[resolver.index("int func_02000c4c(int idx)"):].replace("int func_02000c4c", "static Handler func_02000c4c")
resolver=resolver.replace("    int v =", """    selected=NULL;
    if ((unsigned)idx>=58) { dispatch_error=1; return NULL; }
    int v =""")
resolver=resolver.replace("return v2;", "return v2==-2?func_02000c44:NULL;")
resolver=resolver.replace("ent_020c4204_t *e = &data_020c4204[v];","const Registration *e = selected = &registry[v];")
resolver=resolver.replace("e->f_4","e->overlay").replace("e->f_8","e->aux")
resolver=resolver.replace("data_020c4204[v3].f_0","registry[v3].handler")
out.append(resolver)
# The stack contains 16-byte records, each with a state number and three values.
push=main_unit("0cc4")
push=push[push.index("void func_02000cc4(void)"):]
push=push.replace("unsigned int base = (unsigned int)data_02105904;", "char *base = data_02105904;")
push=push.replace("*(void **)(count * 0x10 + base) = func_02000cb4();",
                  "*(int *)(count * 0x10 + base) = *(int *)(data_021040ac+0xb64);")
push=push.replace("    char *rec;", "    char *rec;\n    if (count>=8) { dispatch_error=1; return; }")
out.append(push)
for code in ["0d4c","0d9c"]:
    part=main_unit(code)
    out.append(part[part.index("int func_0200"+code+"(void)"):])

# Both original files use int for code pointers. The native callback has pointer width.
advance=main_unit("0f84")
advance=advance[:advance.index("extern State_")]+advance[advance.index("void func_02000f84"):]
advance=advance.replace('data_021040ac.', '((State_02000f84 *)data_021040ac)->')
out.append(advance.replace("*(int *)data_02102c60","data_02102c60.callback"))
main=main_unit("1540")
out.append(main[:main.index("extern State")])
main=main[main.index("int func_02001540(void)"):]
main=main.replace("State *p = &data_021040ac;","State *p = (State *)data_021040ac;").replace("data_021040ac.","p->")
main=main.replace("*(int *)&data_02102c60.callback","data_02102c60.callback")
# Fail closed on callbacks outside the current port. Do not stub out game logic.
case4=main[main.index("            case 4:"):main.index("            case 8:")]
case42=next(line for line in main.splitlines() if "case 42:" in line)
main=main[:main.index("            case 6:")]+"#ifndef GX_PROTOTYPE\n"+case4+case42+"\n#endif\n"+"""            default: dispatch_error=1; return 0;
            }
"""+main[main.rindex("            func_02000f84();"):]
out.append(main)
Path("build/dispatch.inc").write_text("\n".join(out))
