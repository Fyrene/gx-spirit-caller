"""Generate controller streams or check paired, isolated campaign receipts."""
from hashlib import sha256
from pathlib import Path
import struct
import sys

from shop_campaign import saved_generation
from solo_donors import ROUTES, check, controls


def sequence(route, reload=False):
    disk = route.name == 'disk'
    if reload:
        keys = {530: 1, 600: 1, 990: 16, 1006: 64, 1022: 1, 1480: 1, 1640: 2, 1760: 2}
        if disk:
            keys[1380] = 16
        end = 1980
    else:
        start, door, confirm = (4210, 5500, 7000) if disk else (6880, 8010, 9440)
        keys = {t: v for t, v in controls(route).items() if t < start}
        keys.update(dict.fromkeys(range(start, door - 20, 80), 1))
        for t, v in [(0, 1), (42, 128), (84, 128), (126, 1),
                     (548, 16), (590, 64), (632, 1), (770, 1)]:
            keys[door + t] = v
        if disk:
            keys[confirm - 390] = 16
        for t, v in [(-320, 1), (-230, 128), (-140, 1), (0, 1), (120, 2),
                     (510, 32), (590, 1), (700, 1), (810, 1), (920, 1), (1030, 1)]:
            keys[confirm + t] = v
        end = confirm + 1340
    return ''.join(f'{keys.get(i, 0)}\n' for i in range(end)).encode()


def verify(root, name, route, before, accepted):
    number = route.generation + 1
    roll = route.threshold - int(accepted)
    expected = 0x10001 | ((1 << route.item) if accepted else 0)
    expected_looks = {3: 0x52009042, 17: 0x52010442}[route.item] if accepted else 0x52008442
    logs = []
    devices = []
    for target in ('lin', 'win'):
        def read(suffix, kind):
            return root / f'{name}{suffix}.{target}.{kind}'
        device = read('', 'bin').read_bytes()
        block = saved_generation(before, device, number)
        offset = 12 + 24 * (route.donor - 1)
        check(block[offset + 20:offset + 23] == bytes([1, 0, 0]), name)
        check(block[offset + 16] & 12 == 4 * accepted, name)
        check(struct.unpack_from('<II', block, 0xa64) == (expected_looks, expected), name)
        check(read('load', 'bin').read_bytes() == device, name)
        result = read('', 'log').read_text().splitlines()
        reload = read('load', 'log').read_text().splitlines()
        check(sum(s.startswith('fixture ') for s in result) == 1, name)
        check([s for s in result if s.startswith('closet-roll ')] ==
              [f'closet-roll {route.donor} {roll} {route.threshold} {int(accepted)}'], name)
        for lines in (result, reload):
            entries = [s.split() for s in lines if s.startswith('closet ')]
            check(int(entries[-1][-1], 16) == expected_looks, name)
            check(any(int(r[8]) == int(route.item == 17) and int(r[9]) == 1 + accepted
                      and r[4] == '1' and r[5] == str(int(route.item == 17))
                      for r in entries), name)
        row, = [s.split() for s in reload if s.startswith('closet 1540 ')]
        expected_player = (4, 1) if route.item == 3 else (1, 2)
        check(tuple(map(int, row[12:14])) == (expected_player if accepted else (1, 1)), name)
        check(int(row[10]) == int(accepted), name)
        check(not any(s.startswith(('fixture ', 'closet-roll ')) for s in reload), name)
        logs.append((result, reload))
        devices.append(device)
    check(devices[0] == devices[1] and logs[0] == logs[1], name)
    print(name, number, hex(expected), hex(expected_looks), sha256(devices[0]).hexdigest())


if __name__ == '__main__':
    if len(sys.argv) not in (2, 3):
        sys.exit('usage: solo_reward_check.py RECEIPTS [CAMPAIGN]')
    folder = Path(sys.argv[1])
    folder.mkdir(exist_ok=True)
    for route in ROUTES:
        for accepted in (False, True):
            name = route.name[0] + ('yes' if accepted else 'no')
            for suffix in ('', 'load'):
                file = folder / (name + suffix + '.input')
                data = sequence(route, bool(suffix))
                if len(sys.argv) == 2:
                    with file.open('xb') as f:
                        f.write(data)
                else:
                    check(file.read_bytes() == data, file)
            if len(sys.argv) == 3:
                source = Path(sys.argv[2]) / f'g{route.generation:03}' / 'host.bin'
                before = source.read_bytes()
                check(sha256(before).hexdigest() == route.source_hash, source)
                verify(folder, name, route, before, accepted)
