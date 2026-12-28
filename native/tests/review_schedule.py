"""Bound the EUR NPC candidate table independently of story and RNG filters."""
from collections import Counter
from pathlib import Path
import struct
import sys
import tempfile
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards
from review_objects import production_flags, build, compare, TARGETS

rom = Path(sys.argv[1]).read_bytes()
start, _, base, size = struct.unpack_from('<4I', rom, 32)
raw = rom[start:start+size]
image = backwards(raw, size + struct.unpack_from('<I',raw,size-4)[0])
main = Path('../src/main')
caller = (main/'Area_PlaceAllDuelists.c').read_text().split('void Area_PlaceAllDuelists(void) {')[1]
assert ' '.join(caller.split()) == (
    'int i; GetSystemWork(); for (i = 0; i < 5; i++) { Area_PlaceDuelists(i + 1); } '
    'for (i = 0; i < 16; i++) { Area_PlaceDuelists(i + 0x11); } }')
assert 'Area_PickDuelists(owner, 1, cards, &count);' in (main/'Area_PlaceDuelists.c').read_text()
assert 'card_main_data(0x020b6ec4, data_020b6ec4, sizeof data_020b6ec4)' in Path('pc/map_schedule.c').read_text()
categories = set(range(1,6)) | set(range(17,33))
peaks = []
for phase in range(8):
    peak = 0
    for day in range(2):
        rows = [struct.unpack_from('<hh16B', image, 0x020b6ec4-base+20*((phase*96+i)*2+day))
                for i in range(1,96)]
        # For a fixed slot and category, the overlap of closed intervals
        # can increase only at a start point. Include even disabled NPCs.
        for score in {row[0] for row in rows}:
            for slot in range(16):
                counts = Counter(row[2+slot] for row in rows if row[0]<=score<=row[1])
                peak = max(peak, max(counts[k] for k in categories))
    peaks.append(peak)
print('EUR candidate maxima before eligibility filters',peaks)
if max(peaks)>16:
    raise ValueError('capacity not proven')

unit = Path('pc/Area_PickDuelists.c')
original = (main/unit.name).read_text()
assert original.count('        n++;') == 1
assert 'Slot candidates[16];' in original
# Retain the proven inactive check. Keep the EUR struct declarations
# independent, including the const schedule and the three u64 RNG words.
candidate = '#include <stdlib.h>\n' + original.replace(
    '    Slot candidates[16];','    (void)unused;\n    Slot candidates[16];').replace(
    '        n++;','        if (n >= 16) abort();\n        n++;')
checks = """
_Static_assert(sizeof(Schedule)==20 && __builtin_offsetof(Schedule,categories)==4,"schedule");
_Static_assert(sizeof(Random)==24 && __builtin_offsetof(Random,increment)==16,"RNG");
_Static_assert(sizeof(Slot)==4 && sizeof(CharParam)==7,"residents");
"""
flags = production_flags()
with tempfile.TemporaryDirectory(dir='build',prefix='review-schedule-') as scratch:
    directory = Path(scratch)
    for target in TARGETS:
        objects = []
        for label, source in [('native',unit.read_text()), ('eur',candidate)]:
            obj, msg = build(directory / unit.name, target, label, directory, source+checks,
                             unit.parent, flags[target, str(unit)])
            if not obj:
                raise ValueError(msg)
            objects.append(obj)
        status, digest = compare(*objects)
        print(target,status,digest)
        if status != 'equal':
            raise ValueError(target)
