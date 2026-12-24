"""Adapt overlay 0's script evaluator to bounded native buffers and host calls."""
from pathlib import Path

source = Path("../src/overlay000/func_ov000_021b1444.c").read_text()
start = source.index("        switch (ins.op)")
call = source.index("        case 5:", start)
end = source.index("        case 7:", call)
loop = source[start:call] + """        case 5:
            event->command=ins.b;
            event->argc=argc;
            sp-=argc;
            memcpy(event->args,stack+sp,argc*sizeof(int));
            goto done;
        case 6:
            stack[sp++]=ins.b==11?answer:ins.b==18?saved:0;
            break;
""" + source[end:source.index("    } while (pc);", end)]
Path("build/bysc.inc").write_text(loop)
