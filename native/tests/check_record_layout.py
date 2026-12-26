"""Check every private record destination without requiring a ROM."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from duel_data import layout


def verify(source, header):
    cursor = 0
    records = []
    for line in source.splitlines():
        if line.startswith(".zero "):
            cursor += int(line.split()[1])
        if line.startswith("RECORD("):
            symbol, length = line[7:-1].split(",")
            records.append((symbol, cursor, int(length)))
            cursor += int(length)
    expected = []
    pos = 0
    prev = None
    for start, end, name in layout():
        if start != prev:
            pos += (start-pos) % 16
        expected.append((name, pos, end-start))
        pos += end-start
        prev = end
    if records != expected or pos != cursor or not re.search(r"duel_records\[%d\]" % pos,header):
        raise ValueError("DR01 destination layout differs from EUR")
    return len(records), pos


if __name__ == "__main__":
    source, header = (Path("pc/records."+ext).read_text() for ext in ("S","h"))
    count, size = verify(source, header)
    try:
        verify(source.replace(".zero 4\n", ".zero 8\n", 1), header)
    except ValueError:
        print(count, "EUR destinations", size, "bytes, rejected displaced first record")
    else:
        raise AssertionError("invalid offset accepted")
