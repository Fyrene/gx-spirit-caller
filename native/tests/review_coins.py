"""Offline ABI proof for the two CoinSet views in the EUR janken animation."""
from pathlib import Path
import tempfile
from review_objects import production_flags, build, compare, TARGETS

unit = Path('pc/janken/Ov003_AddCoins.c')
original = Path('../src/overlay003/Ov003_AddCoins.c').read_text()
# Every loop moves exactly one CoinSet and only reads set->coins[0].
# Keep the owning Janken pointer intact for the sprite calls.
assert original.count('set = NEXT_SET(set)') == 6
assert original.count('set->') == 13
loops = [line.strip() for line in original.splitlines() if 'set = NEXT_SET(set)' in line]
for loop, side in zip(loops, ('side2','side3','side4','side','side','side'), strict=True):
    assert loop.startswith(f'for ({side} = 0; {side} < SIDES; ')
    assert sorted(loop.split('; ')[2].split(') {')[0].split(', ')) == sorted([side+'++','set = NEXT_SET(set)'])
branch = original.split('if (data->result != 0) {')[1].split('} else if (data->result < 0)')[0]
assert branch.split() == 'if (data->result > 0) { cursor3 = SIDE_PLAYER; engine = ENGINE_SUB; hand3 = COIN_EDGE_Y - 28;'.split()
candidate = original
for old, new, n in [
    ('((Janken *)((char *)(set) + sizeof(CoinSet)))', '((set) + 1)', 1),
    ('Janken *set = janken;', 'CoinSet *set = janken->coins;', 6),
    ('set->coins[0].', 'set->', 13),
    # Signed int, no call or assignment between the tests. The nonzero
    # value excluded by >0 must be negative.
    ('} else if (data->result < 0) {', '} else {', 1),
]:
    assert candidate.count(old) == n
    candidate = candidate.replace(old, new)
candidate += """
_Static_assert(SIDES==2 && sizeof(((Janken *)0)->coins)==2*sizeof(CoinSet),"both sides");
_Static_assert(_Generic(&((JankenData *)0)->result, int *:1, default:0),"signed result");
"""
flags = production_flags()
with tempfile.TemporaryDirectory(dir='build', prefix='review-coins-') as scratch:
    directory = Path(scratch)
    for target in TARGETS:
        objects = []
        for label, source in [('native', unit.read_text()), ('eur', candidate)]:
            obj, msg = build(directory / unit.name, target, label, directory, source,
                             unit.parent, flags[target, str(unit)])
            if not obj:
                raise ValueError(msg)
            objects.append(obj)
        status, digest = compare(*objects)
        print(target, status, digest)
        if status != 'equal':
            raise ValueError(target)
