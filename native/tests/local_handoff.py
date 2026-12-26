"""Keep only the local player's deck in a private post-RPS handoff."""
from pathlib import Path
import struct
import sys


def compact(path, output):
    data = path.read_bytes()
    if len(data) != 592 or data[560:564] != b'GXH1':
        raise ValueError('expected GXH1 input')
    if struct.unpack_from('<3I', data, 4) != (0, 0, 1):
        raise ValueError('expected local vs CPU')
    local, opponent = struct.unpack_from('<2I', data, 580)
    if local or not 0 < opponent < 145 or output.resolve() == path.resolve():
        raise ValueError('expected distinct output and a catalog opponent')
    output.write_bytes(b'GXH2' + data[564:588] + b'\xff'*4 + data[:284] + data[548:560])


if __name__ == '__main__':
    compact(*(Path(p) for p in sys.argv[1:]))
