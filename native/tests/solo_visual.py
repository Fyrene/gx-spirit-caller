"""EUR visual receipts. Pair by the game clock, never by pixel similarity."""
import argparse
from collections import Counter
import csv
import ctypes
from hashlib import sha256
from itertools import groupby
import os
from pathlib import Path
import subprocess
import tempfile

import numpy as np
from compare import reference
from solo_donors import ROUTES, check, controls
from solo_extras import academy
from shop_campaign import route as shop_inputs
from deck_campaign import edit
from mail_campaign import read as read_mail

# Inclusive logical start, scene. Separate the first summon from the stable board.
SCENES = {
    'lesson': [(6240, 'lesson'), (6750, 'academy-back'), (8030, 'map-back'), (8366, 'room-back')],
    'shop': [(6240, 'shop'), (7078, 'academy'), (8220, 'revisit'), (8298, 'academy-back'),
             (9158, 'map-back'), (9494, 'room-back')],
    'deck': [(1192, 'deck'), (1948, 'room-back')],
    'mail': [(1241, 'mail'), (1580, 'room-back')],
    'disk': [(692, 'room'), (2036, 'map'), (2649, 'order'), (3268, 'opening'),
             (4211, 'board'), (4448, 'summon'), (4823, 'return'), (4945, 'battle'),
             (6846, 'later-turns'), (53979, 'result'), (55395, 'map-back'),
             (56759, 'room-back')],
    'puzzle': [(690, 'room'), (2076, 'map'), (5464, 'academy'), (6240, 'list'),
               (6627, 'opening'), (7012, 'fusion'), (8972, 'exchange'),
               (11246, 'battle'), (12037, 'result'), (12934, 'list-back'),
               (14310, 'academy-back'), (15590, 'map-back'), (15926, 'room-back')],
}


def inputs(name, source):
    if name == 'disk':
        route = next(r for r in ROUTES if r.name == name)
        expected = route.source_hash
        count, keys = route.frames, controls(route)
    else:
        expected = 'c8cfbdae35fbe65aa0a684221c85056d5e75ad5f5170b07f57f02dde6803afc2'
        if name in ('deck', 'mail'):
            expected = 'b028143847602d8ac8476f5d907f36ff1318c1c44030f276d02245883f68d04a'
            length, buttons = (2500, edit()) if name == 'deck' else (2100, read_mail)
        elif name == 'shop':
            length, buttons = 10500, shop_inputs(True)
        else:
            case = 'victory' if name == 'puzzle' else 'read'
            _, length, buttons = next(c for c in academy() if c[0] == case)
        count = length + 488
        keys = {t+488: pad for t, pad in buttons.items()}
    check(sha256(source.read_bytes()).hexdigest() == expected, source)
    return [keys.get(t, 0) for t in range(count)]


def oracle(rom, source, keys):
    # One independent process per run. Only the disposable device is writable.
    reference.options.update({b'desmume_internal_resolution': b'256x192',
                              b'desmume_frameskip': b'0', b'desmume_num_cores': b'1'})
    events = {}
    previous = state = None

    def observe(tick, core):
        nonlocal previous, state
        ram = core.retro_get_memory_data(2)
        check(ram and core.retro_get_memory_size(2) >= 0x2d1200, 'EUR RAM')

        def word(offset):
            return ctypes.c_uint32.from_address(ram + offset).value

        shared, duel = 0x1040ac, 0x2cf16c
        f = word(shared + 0x38)
        if tick > 450 and f != previous and f+1 < len(keys) and keys[f+1]:
            events[tick+1] = (keys[f+1], 0, 0, 0)
        previous = f
        state = (f, tick, events.get(tick, (0,))[0], word(shared+0xb64),
                 word(shared+0xba0), word(shared+0xb6c), word(duel+0x1cf0),
                 word(duel+0x1cf8), word(duel), word(duel+0x868), word(duel+0x1ce4))

    cwd = Path.cwd()
    blank = Path('build/reference/empty-eur.dsv').read_bytes()
    check(sha256(blank).hexdigest() == '3a814ce4dd08610b6b86dd630a4b0e468523a2025e0eb1550b2c1d5e489791cf',
          'wrong formatted device')
    with tempfile.TemporaryDirectory(dir='build') as tmp:
        path = Path(tmp).resolve()
        lib = path/'rom'
        lib.mkdir()
        (path/'private-eur.dsv').write_bytes(source.read_bytes()+blank[262144:])
        try:
            for _, image, _ in reference.capture(rom, len(keys)+5000, events, lib, observe,
                                                 continue_save=True):
                if state[0] >= len(keys):
                    return
                yield state, image
            raise ValueError('incomplete EUR run')
        finally:
            os.chdir(cwd)


def compare(linux, samples, count, out):
    # Read the full physical sequence. A repeated counter has no unique LCD pair.
    groups = groupby(samples, key=lambda pair: pair[0][0])
    current = next(groups, None)
    for f in range(count):
        data = linux.read(196608)
        check(len(data) == 196608, ('short Linux stream', f))
        lcd = np.frombuffer(data, '<u2').reshape(2, 192, 256)
        hashes = [sha256(screen).hexdigest() for screen in lcd]
        errors = (-1, -1)
        if current:
            check(current[0] >= f, 'nonmonotonic EUR counter')
        if current and current[0] == f:
            group = current[1]
            state, image = next(group)
            print(*state, file=out['eur'])
            repeated = False
            for state, _ in group:
                print(*state, file=out['eur'])
                repeated = True
            if not repeated:
                errors = np.count_nonzero(lcd != image.reshape(2, 192, 256), axis=(1, 2))
            current = next(groups, None)
        print(f, *errors, *hashes, file=out['lcd'])
    check(current is None and not linux.read(1), 'extra frames')


def replay(name, rom, source, folder, keys, win):
    folder.mkdir(exist_ok=True, parents=True)
    tag = 'win' if win else 'host'
    drive = 'Z:' if win else ''
    exe = ['wine', 'direct/win64/title-run.exe'] if win else ['direct/host/title-run']
    dest = folder/(tag+'.bin')
    check(not dest.exists(), dest)
    cmd = exe + [drive+str(rom), drive+str(dest), '--lcd-sha256' if win else '--rgb555-stdout',
                 str(len(keys)), drive+str(source)]
    env = dict(os.environ, GX_TEST_BOOT='1', GX_TEST_RNG='1', GX_TEST_COMMANDS='1')
    env['GX_TEST_SCHEDULE' if name == 'disk' else 'GX_TEST_LESSONS'] = '1'
    env.pop('GX_ALSA_DEVICE', None)
    env.pop('GX_AUDIO_INVENTORY', None)
    with tempfile.TemporaryFile() as pads, (folder/(tag+'.log')).open('xb') as log:
        pads.write(''.join(f'{k}\n' for k in keys).encode())
        pads.seek(0)
        if win:
            with (folder/'win.sha').open('xb') as sums:
                subprocess.run(cmd, stdin=pads, stderr=log, stdout=sums, env=env, check=True)
        else:
            with subprocess.Popen(cmd, stdin=pads, stdout=subprocess.PIPE, stderr=log, env=env) as pc:
                with (folder/'eur').open('x') as eur, (folder/'lcd').open('x') as lcd:
                    compare(pc.stdout, oracle(rom, source, keys), len(keys), dict(eur=eur, lcd=lcd))
                check(pc.wait() == 0, 'Linux failed')


def records(folder, keys):
    log = (folder/'host.log').read_text()
    check(log == (folder/'win.log').read_text(), 'native event logs differ')
    check((folder/'host.bin').read_bytes() == (folder/'win.bin').read_bytes(), 'native saves differ')
    states, commands, eur = {}, {}, {}
    for line in log.splitlines():
        r = line.split()
        if line.startswith('rng '):
            states[int(r[1])] = tuple(int(r[i]) for i in (2, 3, 5, 4, 8, 9))
        if line.startswith('command '):
            commands[int(r[1])] = tuple(int(r[i]) for i in (2, 4, 16, 17))
    last = -1
    for line in (folder/'eur').read_text().splitlines():
        f, tick, *state = map(int, line.split())
        check(f >= last and len(state) == 9, ('EUR sample', tick))
        last = f
        eur.setdefault(f, []).append(state)
    check(last == len(keys)-1, 'short EUR trace')
    with (folder/'lcd').open() as host, (folder/'win.sha').open() as win:
        for i, pad in enumerate(keys):
            idx, top, bottom, h, l = host.readline().split()
            check(idx == str(i) and win.readline().split() == [idx, h, l], ('LCD', i))
            counter, mode, stage, step, seed, actual = states[i]
            check(pad == actual, ('pad', i))
            count = len(eur.get(i, []))
            if count != 1:
                reason = 'repeat' if count else 'missing'
            else:
                button, m, s, q, turn, phase, lp, foe, random = eur[i][0]
                check(0 <= int(top) <= 49152 and 0 <= int(bottom) <= 49152, i)
                if pad != button:
                    reason = 'input'
                elif counter != i or (mode, stage, step) != (m, s, q):
                    reason = 'scene'
                elif stage == 3 and (commands.get(i) != (turn, phase, lp, foe) or seed != random):
                    reason = 'duel'
                else:
                    reason = 'paired'
            yield i, reason, count, int(top), int(bottom)
        check(not host.read() and not win.read(), 'extra native samples')


def report(name, folder, keys, csv_path=None):
    data = list(records(folder, keys))
    if csv_path:
        with csv_path.open('x', newline='') as stream:
            writer = csv.writer(stream)
            writer.writerow(('route', 'scene', 'counter', 'status', 'eur_samples', 'top', 'bottom'))
            for i, status, count, top, bottom in data[SCENES[name][0][0]:]:
                scene = next(label for start, label in reversed(SCENES[name]) if start <= i)
                writer.writerow((name, scene, i, status, count,
                                 top if status == 'paired' else '', bottom if status == 'paired' else ''))
    print('scene start end paired missing repeat extra input scene duel exact-top exact-bottom both '
          'pixels-top pixels-bottom first top bottom')
    cuts = SCENES[name] + [(len(keys), '')]
    for (lo, label), (hi, _) in zip(cuts, cuts[1:]):
        block = data[lo:hi]
        reasons = Counter(r[1] for r in block)
        pairs = [(i, u, l) for i, reason, _, u, l in block if reason == 'paired']
        first = next((r for r in pairs if r[1] or r[2]), ('-', '-', '-'))
        print(label, lo, hi-1, len(pairs), reasons['missing'], reasons['repeat'],
              sum(max(0, r[2]-1) for r in block), reasons['input'], reasons['scene'], reasons['duel'],
              sum(u == 0 for _, u, l in pairs), sum(l == 0 for _, u, l in pairs),
              sum(u == l == 0 for _, u, l in pairs), sum(u for _, u, l in pairs),
              sum(l for _, u, l in pairs), *first)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['host', 'win', 'report'])
    parser.add_argument('name', choices=SCENES)
    for arg in ('rom', 'source', 'folder'):
        parser.add_argument(arg, type=Path)
    parser.add_argument('--csv', type=Path, help='per-counter output for report')
    args = parser.parse_args()
    keys = inputs(args.name, args.source)
    if args.action == 'report':
        report(args.name, args.folder, keys, args.csv)
    else:
        replay(args.name, args.rom.resolve(), args.source.resolve(), args.folder.resolve(), keys,
               args.action == 'win')
        check(keys == inputs(args.name, args.source), 'input changed')
