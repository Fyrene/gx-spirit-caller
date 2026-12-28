"""Run from native with WINCC and the solo pack."""
from pathlib import Path
src=Path('tests/review_shape_capacity.py').read_text().split('src=Path(__file__)')[0]
exec(src.replace('+[exe],check=True)',"+[exe],cwd='build/solo',check=True)"))
graph={}
exec(Path('tests/review_dispatch_steps.py').read_text().split('from pathlib import Path')[0],graph)
a=graph['a']
rows={i for i,k,_,_,r in graph['seen'] if k==5 and r in (48106,48125)
      and a[i]>>24 in (128,129)}
assert len(rows)==126
tiles=sorted(0 if a[i]>>24==128 else a[i+2] for i in rows if a[i]&65535)
assert tiles==list(range(0,125*1024,1024))
assert all(a[i+1]==0x20fb040 and (a[i]>>24==128 or a[i+3]==0) for i in rows)
units+=['script_sprite','sprite_image','script_shared']
inc=Path(__file__).with_suffix('.inc').read_text()
pair(inc.replace('/* SOURCE */',cb+ref+pc.replace(name,'checked')),[])
