"""Continue from the day-two password test, meet duelist 4 and save at the dorm."""
from pathlib import Path
import os
import struct
import sys
from opening_campaign import play, run
from shop_campaign import saved_generation


def lighthouse():
    keys = {40: 1, 110: 1, 510: 16, 540: 1}
    # Spend the afternoon travelling. The lighthouse receives duelist 4
    # after dark in chapter 3/2. Select the building, not its entrance.
    for i, direction in enumerate((32, 16, 32, 16, 32, 16, 16, 32)):
        t = 810 + 450*i
        keys.update({t: 2, t+130: direction, t+170: 1, t+200: 1})
    keys.update(dict.fromkeys(range(4400, 4483), 32))
    keys.update(dict.fromkeys(range(4510, 4514), 128))
    keys.update({4570: 1, 4590: 1})
    keys.update(dict.fromkeys(range(4850, 5600, 75), 1))
    keys.update({5650: 1, 5670: 128, 5690: 128, 5710: 1})
    keys.update({5960: 16, 5976: 16})
    keys.update(dict.fromkeys((5992, 6084, 6160, 6240, 6300, 6370, 6460), 1))
    return keys


def check(rom, source, out):
    out.mkdir()
    os.environ['GX_TEST_SCHEDULE'] = '1'
    keys = lighthouse()
    original = source.read_bytes()
    (out/'input').write_text(''.join(f'{keys.get(t, 0)}\n' for t in range(6900)))
    logs = []
    for target in ('host', 'win'):
        play(rom, out, target, keys, 6900, source)
        log = (out/(target+'.log')).read_text()
        for text in ('schedule 4230 time 206 place 0 level 1 chapter 3/2 occupants 5=4',
                     'schedule 4800 time 254 place 106 level 1 chapter 3/3 occupants',
                     'transition 5756 frame 5763 mode 6'):
            if text not in log:
                raise ValueError((target, text))
        logs.append(log)
        file = (out/(target+'.bin')).resolve()
        image = saved_generation(original, file.read_bytes(), 3)
        if struct.unpack_from('<II', image, 0x928) != (3, 3):
            raise ValueError('chapter not saved')
        events = run(rom, out/('reload-'+target), file)
        if not events[-1].endswith('chapter 3/3 points 13'):
            raise ValueError('chapter not restored')
    if logs[0] != logs[1] or (out/'host.bin').read_bytes() != (out/'win.bin').read_bytes():
        raise ValueError('native targets differ')
    if source.read_bytes() != original:
        raise ValueError('source modified')
    print('Lighthouse, third generation and reload OK')


def compare(source, out, eur):
    data = source.read_bytes()
    images = [saved_generation(data, file.read_bytes(), 3)
              for file in (out/'host.bin', eur/'device.bin')]
    states = {int(row[0]): tuple(map(int, row[2:]))
              for row in (line.split() for line in (eur/'rows.txt').read_text().splitlines())}
    total = match = 0
    first = None
    for line in (out/'host.log').read_text().splitlines():
        if not line.startswith('schedule '):
            continue
        parts = line.split()
        tick = int(parts[1])
        state = (4, 2, int(parts[3]), int(parts[5]), *map(int, parts[9].split('/')))
        total += 1
        if states[tick] == state:
            match += 1
        elif first is None:
            first = tick
    print('map samples', match, '/', total, 'first difference', first)
    for image in images:
        if struct.unpack_from('<II', image, 0x928) != (3, 3):
            raise ValueError('chapter not saved')
    print('save differences', [hex(i) for i, (a, b) in enumerate(zip(*images)) if a != b])



if __name__ == '__main__':
    if sys.argv[1] == '--compare':
        compare(*(Path(v).resolve() for v in sys.argv[2:]))
    else:
        check(*(Path(v).resolve() for v in sys.argv[1:]))
