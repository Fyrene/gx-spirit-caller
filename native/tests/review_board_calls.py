"""Run from native with WINCC and the solo duel records."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
for suffix in ['809c','52e4','53c4']:
    name='func_ov002_022b'+suffix
    body=Path('../src/overlay002/'+name+'.c').read_text()
    if suffix=='809c':
        body=body[body.index('#define I'):].replace(name,'request_eur')
    else:
        body=body[body.index('{',body.index('void '+name+'(')):]
        body=body.replace('int h;', 'void *h;').replace('p->f0','p->script')
        body=body.replace('CardText_GetState()[0]','state.active').replace('CardText_GetState()[1]','state.id')
        body=body.replace('gKeys.flags','gKeys.pressed').replace('data_ov002_022d1b7c,','&data_ov002_022d1b7c,')
        body=body.replace('char buf[0x3c]', '_Alignas(4) char buf[0x3c]').replace('func_02022b74(buf)','capture(buf)')
    template=template.replace('/* '+suffix+' */',body)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'calls.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['pc/card_focus.c','pc/card_focus_update.c','pc/board_message.c','pc/board_request.c']:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
