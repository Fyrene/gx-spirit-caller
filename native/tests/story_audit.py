"""Strict whole-unit inventory. Never link these audit objects into the game."""
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import shlex
import subprocess

import sys
RUNTIME = set("""
_GLOBAL_OFFSET_TABLE_ ___chkstk_ms __imp___acrt_iob_func _tls_index
abort ceil fclose feof ferror fgetc floor fmax fmin fopen fprintf fread free fseek ftell
fwrite getenv lround malloc memchr memcmp memcpy memmove memset realloc round sin snprintf
sprintf sscanf stderr strcat strchr strcmp strcpy strlen strncmp strstr
""".split())

sources = sorted(f for d in ("overlay000", "overlay011")
                 for f in (Path("../src") / d).rglob("*.c"))
flags = "-DGX_DIRECT -I. -Ipc -I../include -I../libs/nitro/include -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing".split()


with_main = "--main" in sys.argv[1:]
entries = ["Ov011_RunMapScene", "Ov011_StartMap", "Ov000_UpdateStory", "Ov000_SearchRoute"]
if with_main:
    entries.extend(["Story_PrepareScript", "StoryEvent_Prepare", "func_020186c8"])
    # Only existing translation units. Equal basenames are not proof of
    # a unique definition. Check their global symbols again after compilation.
    candidates = defaultdict(list)
    for src in Path("../src/main").rglob("*.c"):
        candidates[src.name.split(".")[0]].append(src)

def inventory(target, compiler):
    root = Path("build/story-main-audit" if with_main else "build/story-audit") / target
    root.mkdir(parents=True, exist_ok=True)
    archive = Path("build/direct") / target / "libgxpc.a"
    if not archive.is_file():
        raise FileNotFoundError(archive)
    def compile_one(src):
        local = Path("pc") / src.name
        chosen = local if local.is_file() else src
        obj = root / (src.parent.name + "-" + src.name + ".o")
        result = subprocess.run([*shlex.split(compiler), *flags, "-c", chosen, "-o", obj],
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        obj.with_suffix(".log").write_bytes(result.stdout)
        return src, chosen, obj if result.returncode == 0 else None

    with ThreadPoolExecutor(max_workers=2) as pool:
        results = list(pool.map(compile_one, sources))
    if with_main:
        tried = set()
        needed = set(entries)
        supplied = set()
        batch = [archive, *(obj for _, _, obj in results if obj)]
        while batch:
            symbols = subprocess.check_output(["nm", "-g", "-P", *batch], text=True)
            for line in symbols.splitlines():
                parts = line.split()
                if len(parts) < 2:
                    continue
                name, kind = parts[:2]
                if kind == "U":
                    needed.add(name)
                elif kind in ("T", "R", "D", "B", "C", "S"):
                    supplied.add(name)
            names = sorted(needed - supplied - tried - RUNTIME)
            tried.update(names)
            extra = [candidates[n][0] for n in names if len(candidates[n]) == 1]
            if not extra:
                break
            with ThreadPoolExecutor(max_workers=2) as pool:
                more = list(pool.map(compile_one, extra))
            results.extend(more)
            batch = [obj for _, _, obj in more if obj]
    with (root / "units.tsv").open("w") as output:
        for src, chosen, obj in results:
            print(src, chosen, obj or "failed", sep="\t", file=output)
    print(target, Counter((src.parent.name, "failed" if not obj else
                           "original" if src == chosen else "adapted")
                          for src, chosen, obj in results))
    imports = defaultdict(set)
    providers = defaultdict(set)
    objects = [obj for _, _, obj in results if obj]
    lines = subprocess.check_output(["nm", "-A", "-g", "-P", archive, *objects], text=True)
    for line in lines.splitlines():
        owner, _, rest = line.partition(": ")
        if not rest:
            continue
        symbol, kind, *_ = rest.split()
        if kind == "U":
            imports[owner].add(symbol)
        elif kind in ("T", "R", "D", "B", "C", "S") and not symbol.startswith("."):
            providers[symbol].add(owner)

    for entry in entries:
        seen = set()
        pending = [entry]
        missing = {}
        while pending:
            name = pending.pop()
            supplied = providers[name]
            native = {v for v in supplied if v.startswith(str(archive) + "[")}
            choices = native or supplied
            if len(choices) != 1:
                missing[name] = "ambiguous" if choices else "runtime" if name in RUNTIME else "missing"
                continue
            owner = next(iter(choices))
            if owner not in seen:
                seen.add(owner)
                pending.extend(imports[owner])
        counts = Counter("archive" if "[" in owner else "candidate" for owner in seen)
        (root / (entry + ".objects")).write_text("".join(o + "\n" for o in sorted(seen)))
        print(target, entry, dict(counts), dict(Counter(missing.values())))
        with (root / (entry + ".tsv")).open("w") as output:
            for name in sorted(missing):
                print(name, missing[name], ",".join(sorted(o for o in seen if name in imports[o])),
                      sep="\t", file=output)


inventory("host", os.environ.get("CC", "cc"))
inventory("win64", os.environ.get("WINCC", "x86_64-w64-mingw32-gcc"))
