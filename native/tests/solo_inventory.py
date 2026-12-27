"""Check static BSC command coverage. No claim about reachable states."""
import hashlib
from pathlib import Path
import re
import struct
import sys
from collections import Counter, defaultdict

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
from prepare import read_file

rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest() != (root.parent / 'gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Expected the original EUR ROM')
source = (root / 'pc/story_commands.c').read_text()
table = source.split('static const StoryCommand calls[COMMANDS] = {', 1)[1].split('};', 1)[0]
bound = set(map(int, re.findall(r'\[(\d+)\]\s*=\s*[a-zA-Z_]', table)))
calls = Counter()
modes = defaultdict(set)
scripts = [s for s in read_file(rom, 'BSC', listing=True) if s.endswith('.bysc')]
for script in scripts:
    previous = None
    for op, a, b in struct.iter_unpack('<iii', read_file(rom, 'BSC/' + script)):
        if op in (5, 6):
            calls[b] += 1
            if b == 45:
                modes[previous].add(script)
        previous = a if op == 0 else None
print(len(scripts), 'scripts,', sum(calls.values()), 'calls,', len(calls), 'commands')
print('Unbound unused IDs:', sorted(set(range(1, 54)) - bound - calls.keys()))
for mode, names in modes.items():
    print('SetNextMode', mode, len(names), 'scripts, e.g.', min(names))
if calls.keys() - bound:
    raise SystemExit(f'Missing bindings: {sorted(calls.keys() - bound)}')
