"""Link the actual frame root without test fixtures. Never run an uninitialized scene."""
from collections import Counter, defaultdict
from pathlib import Path
import argparse
import os
import re
import shlex
import subprocess
import tempfile

from direct_reach import audit

ROOT = "func_ov002_0229a98c"


def candidates(path):
    owners = defaultdict(set)
    if path:
        output = subprocess.check_output(["nm", "-A", "-g", "--defined-only", path], text=True)
        for line in output.splitlines():
            fields = line.split()
            if len(fields) == 3 and fields[1] in "TDBRS":
                owners[fields[2]].add(fields[0].split(":")[-2])
    return owners


def group(name):
    if name.startswith(("data_", "gCard", "gManual", "gKeys", "gSave", "gShared", "gSin")):
        return "storage"
    if (name.startswith(("Script", "Object3d", "pc_script_", "duel_script_")) or
            (re.fullmatch(r"func_020[0-9a-f]{5}", name) and
             "func_02023274" <= name <= "func_0202a998")):
        return "scripts"
    if name.startswith(("G3", "Graphics", "MTX_", "func_0208", "func_02005")):
        return "graphics"
    if name.startswith(("CardText", "Text_")):
        return "text"
    if name.startswith(("Sound_", "func_02037")):
        return "sound"
    if name.startswith(("func_ov002_0229", "func_ov002_022a", "func_ov002_022b")):
        return "duel_display"
    if name.startswith(("func_ov002_", "Ov002_")):
        return "duel_core"
    return "services"


def check(archive, compiler, out, providers):
    paths = audit(archive, ROOT)
    target = archive.parent.name
    log = out / (target + ".log")
    with tempfile.TemporaryDirectory(dir=out) as work:
        command = compiler + ["-Wl,-u," + ROOT,
                              str(Path(__file__).with_name("frame_link.c")),
                              str(archive), "-lm", "-o", str(Path(work) / "link-only.exe")]
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, env=dict(os.environ, LC_ALL="C"))
    log.write_text(result.stdout)
    names = set(re.findall(r"undefined (?:reference to .|symbol: )([\w.$@]+)", result.stdout))
    # Zig's MinGW driver can add a CRT wrapper even with -nostartfiles.
    # Keep it in the raw log and distinguish startup from the frame graph.
    if "WinMain" in names and "crtexewin" in result.stdout and "WinMain" not in paths:
        print(target, "additional CRT dependency WinMain")
        names.remove("WinMain")
    if result.returncode and not names:
        raise RuntimeError(f"link failed without recognizable diagnostics, see {log}")
    if names - paths.keys():
        raise RuntimeError(f"unclassified linker diagnostics {names - paths.keys()}, see {log}")
    report = out / (target + ".tsv")
    with report.open("w") as stream:
        print("family", "missing", "mixed_candidate_only", "path", sep="\t", file=stream)
        for name in sorted(names, key=lambda n: (group(n), n)):
            print(group(name), name, ",".join(sorted(providers[name])),
                  " <- ".join(reversed(paths[name])), sep="\t", file=stream)
    print(target, "link status", result.returncode, "missing", len(names),
          dict(Counter(map(group, names))), "with mixed candidates",
          sum(bool(providers[n]) for n in names))
    return result.returncode, names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, default=Path("build/frame-link"))
    parser.add_argument("--direct", type=Path, default=Path("build/direct"))
    parser.add_argument("--mixed", type=Path, help="optional comparison archive, never linked")
    args = parser.parse_args()
    args.out.mkdir(exist_ok=True, parents=True)
    wincc = os.getenv("WINCC", "x86_64-w64-mingw32-gcc")
    if os.getenv("ZIG"):
        wincc = shlex.quote(os.environ["ZIG"]) + " cc -target x86_64-windows-gnu"
    providers = candidates(args.mixed)
    results = [check(args.direct / target / "libgxpc.a", shlex.split(cc), args.out, providers)
               for target, cc in (("host", os.getenv("CC", "cc")), ("win64", wincc))]
    diff = results[0][1] ^ results[1][1]
    if diff:
        print("target differences", sorted(diff))
    return int(bool(diff) or any(code for code, _ in results))


if __name__ == "__main__":
    raise SystemExit(main())
