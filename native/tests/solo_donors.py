"""Reproduce the two natural victories. Report an unsuccessful draw as an open route."""
import argparse
from dataclasses import dataclass
from hashlib import sha256
import os
from pathlib import Path
import struct

from opening_campaign import CASES, play
from shop_campaign import read_generation, saved_generation


@dataclass(frozen=True)
class Route:
    name: str
    donor: int
    generation: int
    source_hash: str
    frames: int
    pad_hash: str
    meeting: int
    turn: int
    knockout: int
    life: int
    back: int
    room: int
    saved: int
    sample_tick: int
    threshold: int
    item: int


ROUTES = (
    Route('disk', 41, 85, 'ac5b092780cd41f24753173dc10ba7290fdfa5b9783fb91b12b70bc0cf9eac62',
          58409, '71e56395ab2f8b035a2dd04a0421fbc0c97a7d9f30b31d3c8110e2d0ff6e7ce4',
          2100, 17, 53979, 4100, 55395, 56759, 57538, 55440, 5, 17),
    Route('belt', 28, 82, '0b2706dcece563ab77cb4dbd65fd919a045275a0c5819de441c0df660b593717',
          82201, '1e89ddfbcfffd123dfae793a7923e24972c0c926cc60a990795e8cedcb981eaf',
          4800, 29, 77484, 4000, 78813, 80551, 81330, 78870, 20, 3),
)


def check(ok, detail):
    if not ok:
        raise ValueError(detail)


def controls(route):
    # Consecutive nonzero pads: first tick, key mask, duration.
    keys = {}
    path = Path(__file__).with_name('solo_' + route.name + '.txt')
    end = 0
    for line in path.read_text().splitlines():
        tick, key, duration = map(int, line.split())
        check(end <= tick and duration > 0 and key in (1, 2, 16, 32, 64, 80, 128), line)
        end = tick + duration
        check(end <= route.frames, line)
        keys.update(dict.fromkeys(range(tick, end), key))
    raw = ''.join(f'{keys.get(t,0)}\n' for t in range(route.frames)).encode()
    check(sha256(raw).hexdigest() == route.pad_hash, path)
    return keys


def inspect(route, log, before, device):
    old = read_generation(before, route.generation)
    new = saved_generation(before, device, route.generation + 1)
    # Both donor numbers map directly to the same numbered person in EUR.
    offset = 12 + 24 * (route.donor - 1)
    check(old[offset+20:offset+23] == bytes(3), 'prior record')
    check(new[offset+20:offset+23] == bytes([1,0,0]), 'first win')
    changed = [i+1 for i in range(86) if old[32+24*i:35+24*i] != new[32+24*i:35+24*i]]
    check(changed == [route.donor], 'unexpected duel history')
    check(old[offset+16] & 12 == 0, 'prior gifts')
    check(struct.unpack_from('<I', old, 0xa64)[0] & 0x1f00000 == 0, 'active spirit')
    check(struct.unpack_from('<I', new, 0xa60)[0] > struct.unpack_from('<I', old, 0xa60)[0],
          'no duel points awarded')
    check(struct.unpack_from('<I', old, 0xa68)[0] == 0x10001, 'initial outfit')
    check('fixture ' not in log and log.count('mode 52 stage 3 ') == 1, 'ordinary duel')
    for marker in (f'person {route.meeting} slot 1 kind 0 id {route.donor} ',
                   f'campaign {route.back} mode 4\n',
                   f'transition {route.room} frame {route.room} mode 6 ',
                   f'tick {route.saved} mode 6 step 2 result 0 pc 30\n',
                   f'tick {route.frames-1} mode 6 '):
        check(marker in log, marker)
    command = log.split(f'\ncommand {route.knockout} ', 1)[1].split('\n', 1)[0].split()
    check(int(command[0]) == route.turn and command[14:16] == [str(route.life),'0'], 'LP')
    # Read the already sampled state from the post-duel map log. The selected
    # ticks were independently checked at Duelist_GetClosetItemChance on Linux.
    row = log.split(f'\nmap {route.sample_tick} ', 1)[1].split('\n', 1)[0]
    state = int(row.split(' rng ')[1].split()[0], 16)
    roll = ((state >> 32) * 101) >> 32
    received = roll < route.threshold
    expected = 0x10001 | ((1 << route.item) if received else 0)
    check(struct.unpack_from('<I', new, 0xa68)[0] == expected, 'item ownership')
    check((new[offset+16] & 12) == (4 if received else 0), 'donor gift record')
    return roll, received


def run(args, route):
    source = (args.campaign / f'g{route.generation:03}' / 'host.bin').resolve()
    before = source.read_bytes()
    check(sha256(before).hexdigest() == route.source_hash, source)
    keys = controls(route)
    folder = args.out / route.name
    if not args.verify:
        folder.mkdir(parents=True)
        for t in ('host', 'win'):
            os.environ.update(GX_TEST_BOOT='1', GX_TEST_COMMANDS='1',
                              GX_TEST_SCHEDULE='1', GX_TEST_REWARDS='1')
            play(args.rom, folder, t, keys, route.frames, source)
        for key in ('BOOT', 'COMMANDS', 'SCHEDULE', 'REWARDS'):
            os.environ.pop('GX_TEST_' + key)
        for t, other in [('host','win'),('win','host')]:
            (folder/t).mkdir()
            play(args.rom, folder/t, t, {**CASES['skip'][1],510:16,540:1}, 1200,
                 (folder/(other+'.bin')).resolve())
    check(source.read_bytes() == before, 'source changed')
    log = (folder/'host.log').read_text()
    device = (folder/'host.bin').read_bytes()
    check(log == (folder/'win.log').read_text(), 'different native logs')
    check(device == (folder/'win.bin').read_bytes(), 'different devices')
    roll, received = inspect(route, log, before, device)
    for t in ('host','win'):
        reload_log = (folder/t/(t+'.log')).read_text()
        check((folder/t/(t+'.bin')).read_bytes() == device, 'device changed on reload')
        check('transition 586 frame 593 mode 4 ' in reload_log and
              'tick 1199 ' in reload_log and log.splitlines()[-1] in reload_log, 'continue')
    print(route.name, 'win + save + both cross-loads', sha256(device).hexdigest(),
          'draw', roll, 'threshold', route.threshold,
          'received, equipment not checked' if received else 'no award, equipment still open')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('rom', 'campaign', 'out'):
        parser.add_argument(key, type=Path)
    parser.add_argument('--verify', action='store_true')
    parser.add_argument('--only', choices=['disk', 'belt'])
    args = parser.parse_args()
    args.rom = args.rom.resolve()
    for route in ROUTES:
        if not args.only or route.name == args.only:
            run(args, route)
