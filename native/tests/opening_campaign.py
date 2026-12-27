"""Direct entry tests. Only pass button masks and fresh backup paths to the game."""
from pathlib import Path
import subprocess
import sys
from compare import CASES
from map_reference import opening_keys


def pc_walk():
    # Separate recording for West with the natural PC clock. The DS route
    # remains unchanged in opening_keys. No game state is read to steer play.
    keys = {t: pad for t, pad in opening_keys().items() if t < 42530}
    keys.update({t: 16 for t in range(42530, 42563)})
    keys.update({t: 64 for t in range(42575, 42617)})
    keys.update({42775: 1, 42785: 1})
    keys.update({t: 1 for t in range(43100, 44001, 90)})
    return keys


def play(rom, out, target, keys, count, source=None, *, frames=False):
    win = target == "win"
    cmd = ["wine", "direct/win64/title-run.exe"] if win else ["direct/host/title-run"]
    drive = "Z:" if win else ""
    backup = out / (target+".bin")
    display = str(out/(target+".rgb555")) if frames else "-"
    cmd.extend([drive+str(rom), str(backup), display, str(count)])
    if source:
        cmd.append(drive+str(source))
    log = out / (target+".log")
    with log.open("xb") as trace:
        subprocess.run(cmd, input="".join(f"{keys.get(i,0)}\n" for i in range(count)).encode(),
                       stderr=trace, check=True)
    lines = log.read_text().splitlines()
    if not any(line.startswith(f"tick {count-1} ") for line in lines):
        raise ValueError(f"{target}: short replay")
    return [s for s in lines if s.startswith(("transition ", "creation ", "board ", "cards ",
                                              "campaign ", "backup "))]


def home_keys():
    keys = pc_walk()
    for row in Path(__file__).with_name("title-return.txt").read_text().splitlines():
        tick, pad = map(int, row.split())
        if not 44000 < tick < 75000 or tick in keys or not 0 < pad <= 1023:
            raise ValueError(row)
        keys[tick] = pad
    return keys


def check_home(out, events):
    from compare_home import read_save
    if "campaign 58555 mode 4" not in events or not any(
            s.startswith("transition 59226 ") and " mode 6 " in s for s in events):
        raise ValueError("duel did not return through map and dormitory")
    if not any(s.startswith("board ") and "turn 12 side 1 " in s and " LP 0/9000 " in s
               for s in events):
        raise ValueError("missing final attack")
    host, win = (read_save(out / (name+".bin")) for name in ("host", "win"))
    diff = [i for i, pair in enumerate(zip(host, win)) if pair[0] != pair[1]]
    print("different save offsets", *map(hex, diff))
    if any(not (0xc28 <= i < 0xc34 or 0xc60 <= i < 0xc64) for i in diff):
        raise ValueError("different save bytes outside temporary guest ID and its CRC")


def run(rom, out, source=None, home=False):
    out.mkdir(exist_ok=False)
    if source:
        original = source.read_bytes()
        count, keys = 1200, dict(CASES["skip"][1])
        keys.update({510: 16, 540: 1})  # Select the door, then leave the dormitory.
    elif home:
        count, keys = 75000, home_keys()
    else:
        count, keys = 45000, pc_walk()
    reports = []
    for target in ("host", "win"):
        events = play(rom, out, target, keys, count, source)
        print(target, *[s for s in events if s.startswith(("transition ", "creation ", "backup "))],
              sep="\n", flush=True)
        if source:
            if original != source.read_bytes() or original != (out/(target+".bin")).read_bytes():
                raise ValueError("unexpected save write")
            if not any(" mode 6 stage " in line for line in events):
                raise ValueError("Continue did not reach the saved room")
            if not any(" mode 4 stage " in line for line in events):
                raise ValueError("the loaded character could not return to the map")
        else:
            if "creation 6177 DeSmuMa 52008442" not in events:
                raise ValueError("character did not return")
            if not any(s.startswith("board ") and "turn 1 side 0 " in s for s in events):
                raise ValueError("first player turn not reached")
        reports.append(events)
    if reports[0] != reports[1]:
        raise ValueError("different native transitions or board traces")
    if home:
        check_home(out, reports[0])
        for name in ("host", "win"):
            loaded = run(rom, out / ("load-"+name), (out / (name+".bin")).resolve())
            if not loaded[-1].startswith("backup ") or loaded[-1] != reports[0][-1]:
                raise ValueError("different character, appearance, chapter or points on reload")
    return reports[0]


if __name__ == "__main__":
    arg = sys.argv[3] if len(sys.argv) > 3 else None
    run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]),
        Path(arg).resolve() if arg and arg != "--home" else None, arg == "--home")
