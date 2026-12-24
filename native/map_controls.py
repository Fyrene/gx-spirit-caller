"""Keep DS source files intact. Bind the already loaded bank to native controls."""
from pathlib import Path
root=Path('../src/overlay011')
out=Path('build')
s=(root/'ov011_buttons.c').read_text()
call='SpriteList_AddCell(ENGINE_MAIN, sprite->cell,'
if s.count(call)!=1:raise ValueError('button cell')
s=s.replace(call,'map_add_animation(ENGINE_MAIN, sprite,')
(out/'map_buttons.inc').write_text(s)
s=(root/'ov011_input.c').read_text()
if s.count('(nextAreas.next - 1)[value]')!=4:raise ValueError('next area')
(out/'map_input.inc').write_text(s.replace('(nextAreas.next - 1)[value]','nextAreas.next[value - 1]'))
# The rest of StartMap runs in the existing replay setup. Keep its
# initialization loop intact, outside the frame callback.
s=(root/'Ov011_StartMap.c').read_text()
s=s[s.index('    for (i = 0; i < (u32)BUTTONS;'):s.index('    Ov011_CreatePathFinder(')]
if s.count('map->buttonList[i] = button;')!=1:raise ValueError('button ownership')
(out/'map_controls.inc').write_text(s)
