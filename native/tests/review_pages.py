"""Only the two guarded picture copies in the EUR lesson reader."""
from pathlib import Path
import sys
import review_shared_ui as ui
from review_ai_choice import compare_batch,obj
allowed=ui.approved(obj.production_flags(),obj.TARGETS)
required={'Ov015_'+x for x in ('ClearMap','SetScrollRange','SetScrollValue','GetScrollValue','CanScroll','UpdateScrollBar')}
assert required<=allowed,required-allowed

def project(name,s):
    s,kind=ui.rewrite(s,required)
    assert kind=='shared-ui'
    if name=='Ov010_OpenTutorialPage':
        assert s.count('(TextPlace *)text')==1
        s=s.replace('(TextPlace *)text','text')
        old='Copy32(*tiles, vram + TILE_SIZE_256, picture->width << 11);'
        assert s.count(old)==1
        s=s.replace(old,'''int rows = picture->height < 32 ? picture->height : 32;
    Copy32(*tiles, vram + TILE_SIZE_256, picture->width * rows * TILE_SIZE_256);''')
    else:
        assert name=='Ov010_UpdateTutorialPage' and s.count('ROW > picture->height')==1
        s=s.replace('ROW > picture->height','ROW >= picture->height')
    return s

negative={'Ov010_OpenTutorialPage':('width * rows * TILE_SIZE_256','width * (rows-1) * TILE_SIZE_256'),
          'Ov010_UpdateTutorialPage':('ROW >= picture->height','ROW + 1 >= picture->height')}
compare_batch(Path(sys.argv[1]),'lesson-pages',negative.keys(),project,negative)
