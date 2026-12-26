"""Cross-check the keyboard run against the same game's direct controller run."""
from pathlib import Path
import sys


def compare(directory, trace, backup):
    # The window counts frames from 1, title-run from -7. Board ticks
    # start at 1 on both targets and are compared without adjustment.
    pads = list(map(int, (directory / "keys.txt").read_text().split()))
    expected = {}
    for row in (directory / "host.log").read_text().splitlines():
        p = row.split()
        if row.startswith("board "):
            expected[int(p[1])] = [int(p[3]) + 8, p[5], p[7], p[9], p[11], p[13], p[15], p[17]]
        if row.startswith("cards "):
            expected[int(p[1])].extend((p[3], p[5], p[7]))

    frame = board = checked = 0
    pending = None
    lines = trace.read_text().splitlines()
    for row in lines:
        p = row.split()
        if row.startswith(("opening ", "tick ")):
            frame += 1
            if pending or int(p[1]) != frame or int(p[3]) != pads[frame-1]:
                raise ValueError(f"window input or missing board at {frame}")
            if row.startswith("tick "):
                pending = p
        elif row.startswith("board "):
            board += 1
            if not pending or int(p[1]) != board:
                raise ValueError(f"board sequence at {board}")
            if board in expected:
                ref = expected[board]
                got = [frame, *pending[3:12:2], p[7], p[3], *pending[13:18:2]]
                if got[:len(ref)] != ref:
                    raise ValueError((board, ref, got))
                checked += 1
            pending = None
    if pending or frame != len(pads) or board != 5000 or checked != len(expected):
        raise ValueError((frame, board, checked))
    if not lines[-1].startswith(f"Continue exit 0 frames {frame} mismatches 0 player turn "):
        raise ValueError("incomplete window test")
    if backup.read_bytes() != (directory / "host.bin").read_bytes():
        raise ValueError("different backup after attack")
    print(frame, "inputs,", board, "board ticks,", checked, "matching samples")


if __name__ == "__main__":
    compare(*map(Path, sys.argv[1:]))
