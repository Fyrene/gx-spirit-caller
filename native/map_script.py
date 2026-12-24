"""Keep the interpreter's four-byte file handle and both EUR ScriptWork views."""
from pathlib import Path
h=Path('../include/game/ov000_core.h').read_text()
a=h.index('typedef struct {',h.index('/* What a script talks about'))
b=h.index('} ScriptWork;',a)
fields=h[a:b]
if fields.count('void *script;')!=1:raise ValueError('script handle')
fields=fields.replace('void *script;','u32 script;')+'} EurStory;\n'
s=Path('../src/overlay011/ov011_script.c').read_text()
for old,new,count in [
    ('data_ov011_021d4000.work.script.chapterScript','gOv011_Script.chapterScript',1),
    ('map->script.flags','gOv011_Script.flags',2),
    ('map->script.chapterScript','gOv011_Script.chapterScript',1),
    ('&map->script)','&gOv011_Script)',1),
    ('(char *)map + 0x268','(char *)&map->view + sizeof map->view',1),
]:
    if s.count(old)!=count:raise ValueError(old)
    s=s.replace(old,new)
Path('build/map_script.inc').write_text(fields+s)
