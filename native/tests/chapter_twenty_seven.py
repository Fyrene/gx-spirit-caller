"""Solo routes after the Old Castle. All actions are controller samples."""
from pathlib import Path
import os
import struct
import sys
from chapter_four import encounters, replay_save, save, travel
from chapter_eighteen import route as earlier_route

# Frames, chapter, part, level, experience, points, accelerated wins, last opponent.
CHECKS = {
    82: (20900, 27, 4, 15, 1058, 129894, 0, 53),
    83: (17900, 28, 1, 15, 1228, 130132, 1, 54),
    84: (20800, 28, 7, 15, 1228, 130132, 0, 54),
    85: (18000, 29, 1, 15, 1402, 130374, 1, 55),
    86: (15500, 29, 1, 15, 1402, 130374, 0, 55),
    87: (15500, 29, 1, 15, 1402, 130374, 0, 55),
    88: (27700, 30, 1, 15, 1579, 130619, 1, 56),
    89: (25900, 31, 1, 15, 1759, 130867, 1, 57),
}

REPEAT = {86: 78, 87: 78}


def route(seq):
    if seq in REPEAT:
        return earlier_route(REPEAT[seq])
    keys = {530: 1, 600: 1, 990: 16, 1006: 16, 1022: 1, 1096: 128, 1125: 1}

    def confirm(start, end, period=82):
        keys.update(dict.fromkeys(range(start, end, period), 1))

    if seq == 85:
        # Sleep triggers the visit. From the bed, left selects the door.
        confirm(1220, 3490, 90)
        keys.update({3780: 32, 3810: 1})
        encounters(keys, [(4650, 2, 3, 160, 128)])
        confirm(9450, 15840)
        keys[16050] = 2
    else:
        confirm(1220, 2010, 90)
        keys.update({2470: 16, 2500: 1})
    if seq in (82, 84):
        confirm(2690, 3770 if seq == 82 else 3850, 72)
        keys.update({4110: 128, 4140: 128, 4170: 128, 4200: 1})
        confirm(4470, 6300 if seq == 82 else 11490)
    if seq in (82, 83):
        # The same Colosseum on two successive days.
        if seq == 82:
            keys.update({6880: 2, 7130: 2, 7380: 2, 7850: 2, 7980: 16, 8020: 1, 8050: 1})
        else:
            confirm(2690, 3130, 72)
            keys.update({3850: 2, 4100: 2, 4350: 16, 4400: 1, 4430: 1})
        encounters(keys, [(8750 if seq == 82 else 5100, 8, 37, 96, 32)])
        end = 15150 if seq == 82 else 12090
        confirm(13600 if seq == 82 else 9900, end)
        back = 15300 if seq == 82 else 12300
        keys[back] = 2
        travel(keys, back+400, 6)
    elif seq == 84:
        keys[11700] = 2
        travel(keys, 12100, 14)
    elif seq == 88:
        confirm(2690, 9350, 48)
        confirm(9500, 10200)
        travel(keys, 10600, 15)
        keys.update(dict.fromkeys(range(17600, 17683), 32))
        keys.update(dict.fromkeys(range(17710, 17714), 128))
        keys.update({17783: 1, 17803: 1, 25600: 2})
        confirm(18063, 25350, 75)
    elif seq == 89:
        confirm(2690, 3130, 72)
        keys.update({3550: 1, 3900: 128, 3930: 128, 3960: 128, 3990: 1})
        confirm(4250, 5340)
        keys.update({5630: 2, 5900: 2, 6130: 2, 6700: 1, 6720: 128, 6740: 128, 6760: 1})
        confirm(7090, 8720)
        keys.update({8990: 16, 9020: 1})
        # MapPlace_GetOpenNow excludes the Haunted Dorm before night.
        travel(keys, 9600, 11, False)
        keys.update({14850: 2, 14980: 64, 15020: 1, 15050: 1})
        encounters(keys, [(15700, 3, 42, 144, 16)])
        confirm(20500, 23520)
        keys[23800] = 2
    count = CHECKS[seq][0]
    save(keys, 26700-count)
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(count)).encode()


def replay(rom, source, folder, seq, verify):
    count, chapter, part, level, xp, dp, outcomes, opponent = CHECKS[seq]
    pads = route(seq)
    if pads.count(b'\n') != count:
        raise ValueError(('controller length', seq))
    log, data = replay_save(rom, source, folder, seq, verify, pads, outcomes)
    result = struct.unpack_from('<II', data, 0x928) + struct.unpack_from('<HI8xI', data, 0xa52)
    last = (struct.unpack_from('<I', data, 0x8dc)[0] >> 4) & 255
    if result != (chapter, part, level, xp, dp) or last != opponent:
        raise ValueError((seq, result, last))
    exams = tuple(sum(v.bit_count() for v in data[j:j+40]) for j in (0x1ab8, 0x1ae0))
    expected = (90, 33, 16) if seq < 88 else (100, 36, 3)
    if exams != expected[:2] or data[0x8f2:0x8f4] != bytes([expected[2], expected[1]]):
        raise ValueError(('exam history', seq, exams))
    if seq == 89 and 'place 113 level 15 chapter 30/4' not in log:
        raise ValueError('missing Haunted Dorm encounter')
    print(seq, result, 'accelerated outcomes', outcomes)
    return folder/'host.bin'


if __name__ == '__main__':
    args = [Path(s).resolve() for s in sys.argv[1:] if s != '--verify']
    rom, source, *folders = args
    if not 1 <= len(folders) <= len(CHECKS):
        raise ValueError('expected ROM, generation 81 and consecutive output directories')
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1')
    for seq, out in enumerate(folders, 82):
        source = replay(rom, source, out, seq, '--verify' in sys.argv)
