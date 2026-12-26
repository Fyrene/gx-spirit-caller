"""Report possible ABI disagreements. Never modify a translation unit."""
from collections import Counter, defaultdict
from pathlib import Path
import re
import subprocess
import sys

out = Path(sys.argv[1])
rows = [line.split("\t") for line in (out / "inventory.tsv").read_text().splitlines()]
status = [row[0] for row in rows if row[1] in ("ok", "error")]
if status != (out / "units").read_text().splitlines():
    raise ValueError("incomplete AST inventory")
print(len(status), "units", Counter(row[1] for row in rows))
declarations = defaultdict(set)
for path, kind, *info in rows:
    if kind in ("def", "decl"):
        declarations[info[0]].add(info[1])
with (out / "contracts.tsv").open("w") as report:
    for name, types in sorted(declarations.items()):
        if len(types) > 1:
            print(name, *sorted(types), sep="\t", file=report)

# Only review known end-phase table providers. check_frame_bindings.py
# separately verifies table order, duplicate entries and EUR relocations.
table = Path("pc/end_tables.c").read_text()
candidates = set(re.findall(r"^extern int (func_ov002_[0-9a-f]{8})\(", table, re.M))
expected = []
for name in ("end_effects", "end_countdown"):
    expected.extend(line for line in Path(f"pc/{name}.c").read_text().splitlines()
                    if line.startswith("int func_ov002_"))
selected = [line.split("(")[0].split()[1] for line in expected]
if len(candidates) != 75 or len(set(selected)) != 44 or not set(selected) <= candidates:
    raise ValueError("unexpected end-phase provider set")
for path, kind, *info in rows:
    if kind == "call" and info[0] in selected:
        raise ValueError(("additional direct caller requires review", path, info[0]))
    if kind == "error" and Path(path).stem in candidates:
        raise ValueError(("candidate parse failed", path))

def review(names):
    return subprocess.run([out / "thunks"], input="".join(n+"\n" for n in names),
                          capture_output=True, text=True)

positive = review(selected)
(out / "positive.log").write_text(positive.stderr)
positive.check_returncode()
if positive.stdout.splitlines() != expected:
    raise ValueError("Clang call or arguments differ from reviewed C")
negative = review(sorted(candidates-set(selected)))
(out / "negative.log").write_text(negative.stderr)
rejected = re.findall(r"^(\w+) refused \d+$", negative.stderr, re.M)
if negative.returncode != 1 or negative.stdout or rejected != sorted(candidates-set(selected)):
    raise ValueError("negative case was not rejected explicitly")
print(len(expected), "matching one-player forwarders,", len(rejected), "refusals")
