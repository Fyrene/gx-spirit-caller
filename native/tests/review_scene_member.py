"""From native with the EUR image, solo pack and WINCC."""
from pathlib import Path
import sys
rom=str(Path(sys.argv[1]).resolve())
prefix=Path('tests/review_missing_member.py').read_text().split('pair(Path(__file__)')[0]
exec(prefix.replace('[exe],check=True)',"[exe,('Z:' if target=='win64' else '')+rom],cwd='build/solo',check=True)"))
units+=['card_update']
assert 'd->f0  = s->f18;' in Path(base+'func_0200b59c.c').read_text()
assert 'func_0200b59c((Src13 *)func_0207dca8((int)path))' in body(base+m+'.c',m)
assert 'func_02025fe4(o,&c[n],-1,-1);' in Path(base+'func_02024630.c').read_text()
driver=body(pc,'pc_load_card_command').replace('pc_load_card_command','observe')
driver=driver.replace('abort();','return -1;').replace('ScriptObject_ReadOperand','read_operand')
inc=Path(__file__).with_suffix('.inc').read_text()
pair(inc.replace('/* SOURCE */',ref+driver),[])
