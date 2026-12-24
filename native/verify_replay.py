"""Check both independent-reference identity and exact native pixels for each replay."""
from pathlib import Path
import re
import sys

logs = [Path(name) for name in sys.argv[1:]]
baseline = dict(line.split()[::-1] for line in Path('baseline.sha256').read_text().splitlines())
for case, digest in baseline.items():
    for exe in ('native', 'gx.exe'):
        matches = [p for p in logs if p.name.endswith(f'-{case}-{exe}.log')]
        if len(matches) != 1:
            raise SystemExit(f'{case} {exe}: need one log, got {len(matches)}')
        lines = re.findall(rf'^{case} \d+ frames, different 0 pixels top/bottom \[0 0\] reference SHA256 ([0-9a-f]+)$',
                           matches[0].read_text(), re.M)
        if lines != [digest]:
            raise SystemExit(f'{matches[0]}: mismatch or invalid reference, inspect trace')
        print(case, exe, 'OK')
