"""Continue the first title-return save. Emit Win32 inputs for the identical run."""
from pathlib import Path
import sys
from opening_campaign import CASES, play


def encounter(rom, out, source):
    out.mkdir(exist_ok=False)
    original = source.read_bytes()
    keys = dict(CASES["skip"][1])
    keys.update({510: 16, 540: 1})
    keys.update({t: 16 for t in range(800, 860)})
    keys.update({t: 64 for t in range(875, 901)})
    keys.update({1000: 1, 1010: 1})
    keys.update({t: 1 for t in range(1320, 2600, 90)})
    for row in Path(__file__).with_name("resume-attack.txt").read_text().splitlines():
        tick, pad = map(int, row.split())
        if not 2600 <= tick < 7221 or tick in keys or pad not in (1, 2, 16, 32):
            raise ValueError(row)
        keys[tick] = pad
    with (out / "keys.txt").open("x") as stream:
        for tick in range(-7, 7221):
            print(keys.get(tick, 0), file=stream)
    reports = []
    for target in ("host", "win"):
        events = play(rom, out, target, keys, 7221, source)
        trace = (out / (target+".log")).read_text().splitlines()
        if original != source.read_bytes() or original != (out/(target+".bin")).read_bytes():
            raise ValueError("unexpected save write")
        if not any(s.startswith("person 900 slot 3 kind 0 id 70 ") for s in trace):
            raise ValueError("expected duelist 70 in slot 3")
        if not any(s.startswith("map 1000 ") and "signal 3 slot 3 " in s for s in trace):
            raise ValueError("radar did not select slot 3")
        if "transition 2220 frame 2230 mode 52 stage 3 first 1" not in events:
            raise ValueError("missing board handoff")
        turns = [s for s in events if s.startswith("board ") and " turn 1 side 0 " in s]
        if not turns:
            raise ValueError("no player turn")
        for expected in ("cards 3900 field 4390/4106 battle 7 action 11 ",
                         "cards 4100 field 4390/0 battle 10 action 11 ",
                         "cards 4200 field 4390/0 battle 1 ",
                         "board 5000 tick 7220 pad 0 turn 1 side 0 phase 4 hand 5 LP 8000/8600 "):
            if not any(s.startswith(expected) for s in events):
                raise ValueError(expected)
        print(target, turns[0], "attack and return OK", flush=True)
        reports.append(events)
    if reports[0] != reports[1]:
        raise ValueError("different transitions or board traces")


if __name__ == "__main__":
    encounter(Path(sys.argv[1]).resolve(), Path(sys.argv[2]), Path(sys.argv[3]).resolve())
