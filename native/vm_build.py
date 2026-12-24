"""Bind the EUR VM's overlapping linker views to one allocation on x64."""
from pathlib import Path
import re

for part in ("1268","12a4","13e4","13f4","1414","142c","1888","18c8","1910","2104","215c","23b0","284c","28d4","1444"):
    src=Path("../src/overlay000/func_ov000_021b"+part+".c").read_text()
    # The script task word is a card index. Resolve only when dereferenced.
    src=src.replace("void *task","unsigned task")
    src=src.replace("Task_InvokeLocked(ctx->task)", "Task_InvokeLocked(card_handle(ctx->task))")
    src=src.replace("struct Instruction *code;", "unsigned code;")
    src=src.replace("= data_ov000_021c8c40.code;", "= card_handle(data_ov000_021c8c40.code);")
    src=src.replace("func_ov000_021adc50(int arg)", "func_ov000_021adc50(char *arg)")
    src=src.replace("(int)func_ov000_021b11f4", "func_ov000_021b11f4")
    src=src.replace("extern int func_ov000_021b32f4(int index);","")
    def view(match):
        typ,symbol=match.groups()
        delta=int(symbol[-8:],16)-0x21c7c40
        return f"#define {symbol} (*({typ} *)(vm_ram+{delta:#x}))"
    src=re.sub(r"extern ((?:struct )?\w+) (data_ov000_021c(?:7c40|7c8c|8c40|8c8c));",view,src)
    src=src.replace("extern int data_ov000_021c9bcc[];", "#define data_ov000_021c9bcc ((int *)(vm_ram+0x1f8c))")
    header='#include "card.h"\nextern unsigned char vm_ram[];\n'
    ext=".inc" if part=="1444" else ".c"
    Path("build/vm_"+part+ext).write_text(header+src)
