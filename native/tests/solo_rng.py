"""Observe the EUR main-loop counter, independently of the emulator's VBlank count."""
import argparse
from collections import defaultdict
import ctypes
import multiprocessing
from hashlib import sha256
import os
from pathlib import Path
import tempfile

from compare import reference
from opening_campaign import play
from solo_donors import ROUTES, check, controls

# Stop after the opening deal. No reward, win or draw is requested.
LIMITS = {'disk': 3700, 'belt': 6200}


def observe_eur(rom, source, route, keys, out, shift):
    before = source.read_bytes()
    blank = Path('build/reference/empty-eur.dsv').read_bytes()
    check(len(blank) > len(before) == 262144, 'EUR device')
    base = Path.cwd()
    events = {}
    limit = LIMITS[route.name] if shift else 705
    previous = None

    def observe(tick, core):
        nonlocal previous
        ram = core.retro_get_memory_data(2)
        check(ram and core.retro_get_memory_size(2) >= 0x2d1200, 'main RAM')

        def word(offset):
            return ctypes.c_uint32.from_address(ram + offset).value

        shared, duel = 0x1040ac, 0x2cf16c
        frame = word(shared + 0x38)
        mode, stage = word(shared + 0xb64), word(shared + 0xba0)
        # observe runs AFTER retro_run. Schedule the next poll, then verify the
        # counter actually seen with each pulse. Some loads span several VBlanks.
        if tick > 450 and frame != previous and frame + shift <= limit:
            pad = keys.get(frame + shift, 0)
            if pad:
                events[tick+1] = (pad, 0, 0, 0)
        previous = frame
        if tick < 450 or frame > limit:
            return
        random = word(0x102c64) | (word(0x102c68) << 32)
        print('rng', tick, frame, mode, word(shared+0xb6c), stage,
              f'{random:016x}', word(0x102aa0), word(duel+0x1ce4),
              events.get(tick, (0,))[0], word(shared+0xc38), file=trace)
        if mode == 4 and frame == route.meeting:
            for i in range(1,10):
                p = 0x1d4660 + 40*i
                if word(p+24) & 128:
                    print('person', frame, 'slot', i, 'kind', word(p+8)&3, 'id',
                          (word(p+8)>>11)&255, 'xy', word(p)>>12, word(p+4)>>12, file=trace)
        if mode == 52 and stage == 3 and word(duel+12) == 5:
            print('deal', word(duel+0x1cec),
                  *(word(duel+0x120+4*j)&8191 for j in range(5)), file=trace)

    with out.open('x') as trace, tempfile.TemporaryDirectory(dir='.') as tmp:
        path = Path(tmp).resolve()
        lib = path/'rom'
        lib.mkdir()
        (path/'private-eur.dsv').write_bytes(before+blank[len(before):])
        try:
            for _ in reference.capture(rom, limit+300, events, lib, observe, continue_save=True):
                pass
        finally:
            os.chdir(base)
    check(source.read_bytes() == before, 'source changed')


def rows(lines):
    return [s.split()[1:] for s in lines if s.startswith('rng ')]


def verify(folder, route, keys):
    host = (folder/'host.log').read_text()
    check(host == (folder/'win.log').read_text(), 'different native traces')
    native = host.splitlines()
    ds = (folder/'aligned.log').read_text().splitlines()
    pc, eur = rows(native), rows(ds)
    late = rows((folder/'late.log').read_text().splitlines())
    limit = LIMITS[route.name]
    pulses = [(t, key) for t,key in keys.items() if t <= limit]
    for series in (pc, eur):
        check([(int(r[1]), int(r[8])) for r in series if int(r[8])] == pulses, 'input timing')
    check([int(r[1]) for r in late if int(r[8])] == [531,601], 'late control')
    # Compare the two DS runs at equal logical frames, not equal video indices.
    normal_steps = {r[1]: r[3] for r in eur}
    change = next(r for r in late if r[1] in normal_steps and r[3] != normal_steps[r[1]])
    check(change[1] == '660', 'late title transition')
    for series, expected in ((late,693),(pc,692),(eur,692)):
        first = next(r for r in series if int(r[5],16))
        check(int(first[1]) == int(first[5],16) == expected, 'scene seed')
    # Advance only local copies of the observed states. Neither game is seeded here.
    draws, setup = {'disk': (115, 2650), 'belt': (374, 5310)}[route.name]
    scene = int(next(r[5] for r in eur if r[1] == '692'), 16)
    for _ in range(draws):
        scene = (scene * 0x5d588b656c078965 + 0x269ec3) % (1 << 64)
    duel = setup
    for _ in range(80):
        duel = (duel * 0x343fd + 0x269ec3) % (1 << 32)
    for series in (pc, eur):
        last = series[-1]
        check(int(last[1]) == limit and int(last[5], 16) == scene, 'map endpoint')
        check(int(last[9]) == setup and int(last[7]) == duel, 'shuffle endpoint')
    for column in (5,6,7,9):
        a,b = defaultdict(list),defaultdict(list)
        for series, dest in ((pc,a),(eur,b)):
            for r in series:
                dest[int(r[1])].append(r[column])
        common = sorted(f for f in b if len(a[f]) == len(b[f]) == 1)
        diff = [f for f in common if a[f] != b[f]]
        print(route.name, ('map','rand','duel','setup')[(5,6,7,9).index(column)],
              len(common)-len(diff), '/', len(common), 'different frames', diff[:8])
        check(len(common) >= {'disk': 3214, 'belt': 5721}[route.name], 'too few unique counters')
        if column == 5 and route.name == 'belt':
            # One DS observation can land inside the burst of placement calls.
            initial = int(a[2981][0],16)
            for i in range(1,95):
                initial = (initial * 0x5d588b656c078965 + 0x269ec3) & ((1<<64)-1)
                if i == 50 and diff:
                    check(int(b[2982][0],16) == initial, 'intermediate map draw')
            check(diff in ([],[2982]) and int(a[2982][0],16) == initial
                  and a[2983] == b[2983] == a[2982], 'map sequence')
        else:
            check(not diff, 'different random state')
    people = lambda trace: {s for s in trace if s.startswith(f'person {route.meeting} ')}
    check(people(native) == people(ds) and any(f' id {route.donor} ' in s for s in people(ds)), 'map')
    hand = next(s.split() for s in native if s.startswith('command ') and len(s.split()) == 33)
    deal = next(s.split()[1:] for s in ds if s.startswith('deal '))
    check([hand[3], *hand[28:]] == deal, 'first side and hand')
    print(route.name, len(pulses), 'keys,', len(people(ds)), 'people, first side and hand', *deal)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('rom','campaign','out'):
        parser.add_argument(key, type=Path)
    parser.add_argument('action', choices=('eur','host','win','verify'))
    args = parser.parse_args()
    args.rom = args.rom.resolve()
    for route in ROUTES:
        folder = args.out/route.name
        source = (args.campaign/f'g{route.generation:03}'/'host.bin').resolve()
        check(sha256(source.read_bytes()).hexdigest() == route.source_hash, source)
        keys = controls(route)
        if args.action == 'verify':
            for t in ('host','win'):
                check((folder/(t+'.bin')).read_bytes() == source.read_bytes(), 'unexpected write')
            verify(folder,route,keys)
            continue
        folder.mkdir(parents=True, exist_ok=True)
        if args.action == 'eur':
            for shift, name in enumerate(('late','aligned')):
                # The libretro core owns process-wide state. Start it once per device.
                proc = multiprocessing.get_context('spawn').Process(
                    target=observe_eur, args=(args.rom, source, route, keys, folder/(name+'.log'), shift))
                proc.start()
                proc.join()
                check(proc.exitcode == 0, (route.name, name, proc.exitcode))
        else:
            os.environ.update(GX_TEST_BOOT='1',GX_TEST_RNG='1',GX_TEST_COMMANDS='1',GX_TEST_SCHEDULE='1')
            play(args.rom,folder,args.action,keys,LIMITS[route.name]+1,source)


if __name__ == '__main__':
    main()
