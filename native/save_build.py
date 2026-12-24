"""Resolve overlapping EUR save symbols as offsets in the same native object."""
from pathlib import Path
import re

root=Path("../src/main")


def body(name):
    unit=(root/(name+".c")).read_text()
    start=re.search(r"^(?:unsigned char|int|void) "+name+r"\(",unit,re.M)
    return unit[start.start():]


def function(code):
    return body("func_020"+code)


out=[]
symbols=(root/"data/data_020b476c.s").read_text()
for symbol in ["020b476c","020b477c","020b4794"]:
    raw=symbols.split("data_"+symbol+":")[1].split(".global")[0]
    values=re.findall(r"0x[0-9a-f]{2}",raw)
    out.append("_Alignas(4) static unsigned char data_"+symbol+"[]={"+",".join(values)+"};")
out.append(body("PlayerTitle_Unlock").replace("data_02104f3c.dirty","data_02104f4c.newTitle").replace("1 << bit","1u << bit"))
out.append(function("097a4"))
events=(root/"func_0200a014.c").read_text()
events=events[events.index("#define EVENT_COUNT"):events.index("} Save;")]+"} EventData;"
out.append(events)
out.append(function("0a014").replace("Save *save = &data_02104f4c;", "EventData *save=(EventData *)&data_02104f4c;")
           .replace("data_02104f4c.","save->").replace("data_0210693c.index","save->index")
           .replace("1 << (id","1u << (id"))
out.append("typedef struct { u16 s[12]; } Tbl_0200a26c;")
out.append(function("0a26c"))
out.append(function("0a454").replace("dst = data_02104f4c","dst = (u32 *)&data_02104f4c")
           .replace("data_020b476c[i]","((u32 *)data_020b476c)[i]"))
out.append(function("07f38").replace("data_02104f3c.flags","data_02104f4c.looks"))
out.append(function("07278").replace("int c = info.text", "unsigned int c = info.text").replace("data_02104f3c.language","data_02104f4c.language")
           .replace("data_02104f3c.savedLanguage","data_02104f4c.nameLanguage")
           .replace("data_02104f3c.flag","data_02104f4c.name[20]")
           .replace("data_02105989","data_02104f4c.name").replace("__memcpy","memcpy"))
out.append(function("2b9ec").replace("func_0202b9ec(void)","func_0202b9ec(int id)")
           .replace("func_0202b0b4()","func_0202b0b4(id)"))
for code in ["2ba38","2bc38","2bc84","2bb20","2bb0c","2bb64","2ba94"]:
    out.append(function(code).replace("int func_0202bb0c","void func_0202bb0c").replace("int func_0202bb64","void func_0202bb64").replace("return func_0202bc38","func_0202bc38").replace("func_0202b9ec(arg0, arg1)","func_0202b9ec(arg0)"))
out.append(function("138b8").replace("func_0202adf8((int)buffer)","func_0202adf8(buffer)")
           .replace("data_02104f4c.mode","data_02104f4c.language")
           .replace("data_02104f4c.saved","*save_at(0xb00)")
           .replace("(int)data_020c59c4","0").replace("data_02105a4d","(char *)save_at(0xb01)")
           .replace("&data_02105a68","(Out *)save_at(0xb1c)"))
out.append(function("07f58").replace("MI_CpuFill8(data_02104f4c","memset(&data_02104f4c")
           .replace("data_0210593c.field_62","data_02104f4c.level")
           .replace("data_0210593c.field_68","data_02104f4c.wifiLevel")
           .replace("(data_02104f3c + 0xa70)","save_at(0xa60)")
           .replace("(data_02104f3c + 0x14)","save_at(4)")
           .replace("(data_02105f3c + 0x858)","save_at(0x1848)"))
Path("build/save.inc").write_text("\n".join(out))
