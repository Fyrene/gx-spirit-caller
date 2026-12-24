from pathlib import Path
# The EUR 4-byte return-only hook accepts an entry address from both queues.
hook=Path('../libs/nitro/func_ov002_0229cd40.legacy.c').read_text()
if hook.count('int unused0')!=1:raise ValueError('command hook')
Path('build/command_hook.c').write_text(hook.replace('int unused0','void *unused0'))
