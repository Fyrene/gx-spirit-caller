"""Check static BSC command coverage. No claim about reachable states."""
from pathlib import Path
import sys
from next_day import audit

calls, bound, modes = audit(Path(sys.argv[1]))
print(sum(calls.values()), 'calls')
print('Unbound unused IDs:', sorted(set(range(1, 54)) - bound - calls.keys()))
for mode, names in modes.items():
    print('SetNextMode', mode, len(names), 'scripts, e.g.', min(names))
