"""Audit EUR scene providers and, optionally, a chain of paired solo saves."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import struct
import subprocess
import zlib

from next_day import audit, root
from overlay_data import backwards
from shop_campaign import read_generation, saved_generation


def handlers(rom):
    # Scene_RequestByMode: skip the direct boot function and -1 sentinels.
    raw = rom.read_bytes()
    start, _, base, size = struct.unpack_from('<4I', raw, 32)
    image = raw[start:start+size]
    extra, = struct.unpack_from('<I', image, size-4)
    image = backwards(image, size+extra)
    indexes = struct.unpack_from('<58i', image, 0x020c3bc0-base)
    source = (root.parent/'src/main/data/gSceneTable.c').read_text()
    callbacks = re.findall(r'^\s*\{\s*(\w+)\s*,', source, re.M)
    if len(callbacks) != 44 or indexes[0] != 0x02000c44:
        raise ValueError('unexpected EUR scene table')
    return {i: callbacks[n] for i, n in enumerate(indexes) if i and n != -1}


def providers(directory, wanted):
    # Require unique definitions. The .d file identifies the actual C unit
    # compiled for this target, including versioned native adaptations.
    files = defaultdict(list)
    for dep in directory.rglob('*.d'):
        files[dep.stem+'.o'].append(dep)
    result = {}
    symbols = subprocess.check_output(['nm', '-A', '-g', '--defined-only',
                                       directory/'libgxpc.a'], text=True)
    for line in symbols.splitlines():
        if ' T ' not in line:
            continue
        location, name = line.split(' T ', 1)
        if name not in wanted:
            continue
        obj = location.rsplit(':', 2)[1]
        candidates = files[obj]
        if len(candidates) != 1 or name in result:
            raise ValueError(('ambiguous provider', name, obj, candidates))
        dep = candidates[0].read_text().replace('\\\n', ' ')
        result[name] = dep.split(':', 1)[1].split()[0]
    return result


def entries(log):
    return Counter(map(int, re.findall(r'^transition \d+ frame \d+ mode (\d+) stage 0 ', log, re.M)))


def supplementary(pairs):
    modes = Counter()
    identical = 0
    for host, win in pairs:
        log = host.read_text()
        if (host.samefile(win) or log != win.read_text() or 'failed:' in log
                or '\nfixture ' in log or not entries(log)):
            raise ValueError(('invalid supplementary traces', host, win))
        modes.update(entries(log))
        a, b = host.with_suffix('.bin'), win.with_suffix('.bin')
        if a.stat().st_size != 262144 or b.stat().st_size != 262144 or a.samefile(b):
            raise ValueError(('expected two backup images', a, b))
        if a.read_bytes() == b.read_bytes():
            identical += 1
        else:
            if 42 not in entries(log):
                raise ValueError(('different supplementary saves', a, b))
            left, right = a.read_bytes(), b.read_bytes()
            if left[:0x20000] != right[:0x20000] or left[0x28000:] != right[0x28000:]:
                raise ValueError('unexpected changes outside generation one')
            x, y = (read_generation(device, 1) for device in (left, right))
            for data in (x, y):
                if zlib.crc32(data[0xc24:0xc60]) != struct.unpack_from('<I', data, 0xc60)[0]:
                    raise ValueError('invalid guest record checksum')
            # Only the random process-local temporary identifier and its CRC
            # can differ on independent new games. Never normalize the saves.
            changed = {i for i in range(len(x)) if x[i] != y[i]}
            if not changed or changed.difference(range(0xc28, 0xc34), range(0xc60, 0xc64)):
                raise ValueError(('unexpected new game differences', sorted(changed)))
            print('Different new game saves:', len(changed), 'guest ID/CRC bytes', a, b)
    print(len(pairs), 'supplementary trace pairs,', identical, 'identical saves')
    return modes


def visits(source, folders):
    previous = source.read_bytes()
    modes = Counter()
    wins = 0
    for seq, folder in enumerate(folders, 5):
        log = (folder/'host.log').read_text()
        image = (folder/'host.bin').read_bytes()
        if log != (folder/'win.log').read_text() or image != (folder/'win.bin').read_bytes():
            raise ValueError(('different native results', seq))
        data = saved_generation(previous, image, seq)
        wins += log.count('\nfixture ')
        modes.update(entries(log))
        previous = image
    if len(folders) != 124 or struct.unpack_from('<II', data, 0x928) != (45, 1) or not data[0x905] & 128:
        raise ValueError('expected generations 5 through 128 and a cleared save')
    print(len(folders), 'paired save generations,', wins, 'accelerated rounds')
    return modes


def main(rom, args, extra):
    calls, bound, modes = audit(rom)
    print(sum(calls.values()), 'calls')
    print('Unbound unused IDs:', sorted(set(range(1, 54)) - bound - calls.keys()))
    for mode, names in modes.items():
        print('SetNextMode', mode, len(names), 'scripts, e.g.', min(names))
    if extra and len(args) < 2:
        raise ValueError("supply the campaign chain first")
    if not args:
        return
    table = handlers(rom)
    # Trading, local wireless, developer effect viewer, friends and Wi-Fi.
    excluded = {14, 22, 40, 46, 54, 56}
    solo = {i: name for i, name in table.items() if i not in excluded}
    targets = [providers(args[0]/target, set(solo.values())) for target in ('host', 'win64')]
    if targets[0] != targets[1] or set(targets[0]) != set(solo.values()):
        raise ValueError(('incomplete or inconsistent providers', targets))
    observed = visits(args[1], args[2:]) if len(args) > 1 else None
    direct = 0
    for i, name in solo.items():
        unit = targets[0][name]
        direct += unit.startswith('../src/')
        print(i, name, unit, 'entries', observed[i] if observed is not None else '-')
    print(len(solo), 'solo entries in both archives,', direct, 'from original source units')
    if observed is not None:
        print(len(set(solo) & set(observed)), 'distinct solo modes entered in these logs')
    if extra:
        combined = observed + supplementary(extra)
        print('Additional modes:', sorted(set(solo).intersection(combined).difference(observed)))
        print('Missing solo modes:', sorted(set(solo).difference(combined)))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom', type=Path)
    parser.add_argument('paths', nargs='*', type=Path, help='build/direct [generation4.bin g5 ... g128]')
    parser.add_argument('--extra', action='append', nargs=2, type=Path, metavar=('HOST_LOG', 'WIN_LOG'))
    options = parser.parse_args()
    main(options.rom, options.paths, options.extra)
