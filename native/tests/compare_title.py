"""Run identical controller inputs. Only the comparator reads the DS captures."""
import filecmp
from pathlib import Path
import subprocess
import sys
import numpy as np
from compare import CASES


def run(rom, case, out):
    count, keys = CASES[case]
    if case == "touch":
        raise ValueError("pad replay only")
    out.mkdir(exist_ok=False)
    pads = "".join(f"{keys.get(i, 0)}\n" for i in range(count)).encode()
    for name, cmd in (("host", ["direct/host/title-run", str(rom)]),
                      ("win", ["wine", "direct/win64/title-run.exe", "Z:" + str(rom)])):
        base = out / name
        with base.with_suffix(".log").open("xb") as log:
            subprocess.run([*cmd, str(base)+".bin", str(base)+".raw", str(count)],
                           stderr=log, input=pads, check=True)
    if not filecmp.cmp(out/"host.raw", out/"win.raw", shallow=False):
        raise ValueError("native pixels differ")


def states(path):
    return np.array([list(map(int, line.split()[1::2]))
                     for line in path.read_text().splitlines() if line.startswith("tick ")])


def compare(case, out, ref):
    count = CASES[case][0]
    pc = states(out/"host.log")
    np.testing.assert_array_equal(pc, states(out/"win.log"))
    np.testing.assert_array_equal(pc[:, 0], np.arange(-7, count))
    ds = np.load(ref/"rows.npy")[-len(pc):]
    np.testing.assert_array_equal(pc[:, 0], ds[:, 0])
    if pc[-1, 1] != 4:
        raise ValueError("opening did not return to the map controller")
    if case == "character":
        changes = np.flatnonzero((ds[:-1, 2] == 42) & (ds[1:, 2] == 4))
        if len(changes) != 1:
            raise ValueError("missing DS creation return")
        tick = int(ds[changes[0]+1, 0])
        save = (ref / f"save-{tick}.bin").read_bytes()
        name = save[0xa3d:0xa52].split(b"\0", 1)[0].decode("ascii")
        looks = int.from_bytes(save[0xa64:0xa68], "little")
        for target in ("host", "win"):
            lines = (out / (target+".log")).read_text().splitlines()
            events = [s.split() for s in lines if s.startswith("creation ")]
            if events != [["creation", str(tick), name, f"{looks:08x}"]]:
                raise ValueError((target, events, tick, name, looks))
        print("creation return", tick, name, hex(looks))
    for i, label in enumerate(["scene", "step", "result", "script"], 1):
        if i == 4 and ds.shape[1] < 8:
            continue
        a, b = ds[:, 7 if i == 4 else i+1], pc[:, i]
        diff = np.flatnonzero(a != b)
        print(label, "equal", len(a)-len(diff), "/", len(a), "first (tick, DS, PC)",
              [(int(pc[t, 0]), int(a[t]), int(b[t])) for t in diff[:1]])
    shape = (count, 2, 192, 256)
    truth = np.load(ref/"screens.npy", mmap_mode="r").reshape(shape)
    raw = np.memmap(out/"host.raw", dtype="<u2", mode="r").reshape(count+7, 2, 192, 256)
    d = np.array([np.sum(a != b, axis=(1, 2)) for a, b in zip(truth, raw[7:])])
    print("upper/lower exact", (d == 0).sum(axis=0), "/", count,
          "first mismatch", [next(iter(np.flatnonzero(x)), None) for x in d.T])


if __name__ == "__main__":
    _, path, case, dest, reference = sys.argv
    run(Path(path).resolve(), case, Path(dest))
    compare(case, Path(dest), Path(reference))
