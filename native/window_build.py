"""Keep the full dialogue update, with native pointers and latched display registers."""
from pathlib import Path

def source(code):
    return Path("../src/overlay000/func_ov000_021a"+code+".c").read_text()

s=source("ed8c").replace("#include <nnsys/g2d.h>",'')
# Widen three object pointers. Align Obj at 0x1b0, retaining the control words at 0x26c.
s=s.replace("pad2[0x198]","pad2[0x190]").replace("pad5[0x8c]","pad5[0x7c]")
s=s.replace("extern State data_ov000_021c75c4;", "State data_ov000_021c75c4;")
s=s.replace("extern Initial data_ov000_021c758c;", "extern unsigned char data_ov000_021c758c[];")
s=s.replace("data_ov000_021c758c.phase","((Initial *)data_ov000_021c758c)->phase")
s=s.replace("*(volatile unsigned *)0x04001018","window_scroll[0]").replace("*(volatile unsigned *)0x0400101c","window_scroll[1]")
s=s.replace("s->flags.phase=(unsigned char)phase;", "s->flags.phase=(unsigned char)phase; window_publish();")
Path("build/window.inc").write_text(s)
s=source("e218").replace("pad0[0x1ac]", "pad0[0x1b0]").replace("pad1[0xa0]", "pad1[0x9c]")
Path("build/window_input.c").write_text(s)
