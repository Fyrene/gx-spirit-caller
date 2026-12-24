"""Read-only verification of both callback tables, original thunks and EUR relocations."""
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_paths import OverlayPaths, word

bank = OverlayPaths(Path(sys.argv[1]).read_bytes(), 2)
cfg = Path("../config/eur/arm9/overlays/ov002/symbols.txt")
symbols = {name:int(addr, 16) for name,addr in re.findall(
    r"^(\w+) kind:function\(arm,.*? addr:(0x\w+)", cfg.read_text(), re.M)}
native = Path("pc/standby_checks.c").read_text()
units = set(re.findall(r"standby_units \+= (\w+)", Path("pc/standby_units.mk").read_text()))
thunks = 0
for name, label, count in (("checks","022c84c4",4), ("effects","022c84d4",67)):
    base = bank.names["data_ov002_" + label]
    table = native.split(f"pc_standby_{name}[{count}] = {{",1)[1].split("};",1)[0]
    entries = re.findall(r"^    (\w+),$",table,re.M)
    if len(entries) != count:
        raise ValueError(name)
    for i, callback in enumerate(entries):
        fn = callback.removeprefix("side_")
        pos = base + 4*i
        target = word(bank.data, pos-bank.base)
        if symbols[fn] != target or bank.refs[pos] != target:
            raise ValueError((name,i,fn))
        original = Path("../src/overlay002",fn+".c").read_text()
        args, = re.findall(r"^int "+fn+r"\(([^)]*)\)", original, re.M)
        if "," in args:
            # The ARM declarations have three unused parameters. No other
            # operation may precede/follow the call in the original body.
            body, = re.findall(r"^int "+fn+r"\([^)]*\)\s*\{\s*(return [^;]+;)\s*\}",original,re.M)
            if f"static int {fn}(int a) {{ {body} }}" not in native:
                raise ValueError(("thunk",fn))
            thunks += 1
        elif fn not in units and fn != "func_ov002_02267644":
            raise ValueError(("missing provider",fn))
        if callback != fn and f"return {fn}((unsigned)a);" not in native:
            raise ValueError(("unsigned",fn))
print("71 original EUR targets and relocations,",thunks,"single-argument thunk bodies verified")

# The mixed probe links only verified commands. Check every case against
# the full switch compiled by pc.mk, not against generated probe C.
pairs = r"case (\d+): (\w+)\(\); return;"
original = dict(re.findall(pairs,Path("../src/overlay002/Ov002_DispatchCommand.c").read_text()))
bridge = dict(re.findall(pairs,Path("tests/queue_bridge.c").read_text()))
if len(original) != 103 or not all(str(i) in bridge for i in range(12,18)):
    raise ValueError("phase dispatcher coverage")
for index,fn in bridge.items():
    if original[index] != fn:
        raise ValueError((index,fn))
print(len(bridge),"probe commands verified against",len(original),"original cases")
