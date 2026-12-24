"""Check isolated deck loader outputs against an independent EUR capture."""
from pathlib import Path
from hashlib import sha256
import sys

def digest(payload):
    return sha256(payload).hexdigest()

lines=[line for line in Path(sys.argv[1]).read_text().splitlines() if line.startswith('opponent ')]
if digest(('\n'.join(lines)+'\n').encode())!='2d5ce37ae81faae423168599d004b31a44ab1fb0f4514954e080ef2b2907bc4e':
    raise ValueError('unexpected opponent reference sequence')
_,tick,stage,level,deck,name=lines[2].split()
for host in ('linux','win'):
    buf=Path('build/loaded-deck-123.'+host).read_bytes()
    if len(buf)!=290 or digest(buf[:264])!=deck or digest(buf[264:])!=name:
        raise ValueError(host+' deck or name mismatch')
    print(host,'isolated deck and padded French name agree with EUR at',tick,'stage',stage,'level',level)
