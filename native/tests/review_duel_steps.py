"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, re, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
from prepare import read_file
image=Path(rom).read_bytes()
base,ov=overlay(image,2)
for addr in (0x022ab3e0,0x022b8098,0x022bdb84):
    assert ov[addr-base:addr-base+4]==bytes.fromhex('1eff2fe1')
import struct
tree=read_file(image,'DataRoom/puzzletree.bin',ignore_case=True)
ids=[r[4]&65535 for r in struct.iter_unpack('<7i',tree[40:]) if not r[3]]
assert len(set(ids))==45
template=Path(__file__).with_suffix('.inc').read_text().replace('/* IDS */',','.join(map(str,ids)))
for index,unit in [('7e8','duel_start'),('98c','duel_frame')]:
    key='func_ov002_0229a'+index
    src=Path('../src/overlay002/'+key+'.c').read_text()
    eur=src[src.index('int '+key+'(void) {'):].replace(key,'eur_'+index)
    pc=Path('pc/'+unit+'.c').read_text()
    pc=pc[pc.index('static void '+('start_puzzle' if index=='7e8' else 'draw_board_clock')):]
    for k,v in [('x','unkbbc[0]'),('y','unkbbc[1]'),('f2c','unk2c'),('mode','duelType'),('entry','puzzle'),('limit','extraFrames'),('count','frame')]:
        eur=eur.replace('gSharedState.'+k,'gSharedState.'+v)
    for k,v in [('f_d0','0'),('f_d4','1'),('f_d8','2'),('timer','1')]:
        eur=eur.replace('data_ov002_022d0f2c.'+k,'words['+v+']')
    eur=eur.replace('Copy32(data_02104ce4,data_ov002_022cd73c,0x22c);','memcpy(&data_ov002_022cd73c,(char *)&gSharedState+0xc38,0x22c);')
    eur=eur.replace('data_ov002_022d11bc','pc_menu_state()').replace('(int)data_ov002_', 'data_ov002_')
    for addr in ('1af8','1b7c','1410','1a48','1400','28fc'):
        eur=re.sub(r'(?<!&)data_ov002_022d'+addr,r'&data_ov002_022d'+addr,eur)
    eur=eur.replace('&data_ov002_022d1af8+','(char *)&data_ov002_022d1af8+')
    eur=eur.replace('0x04000050','(host_io+0x50)').replace('0x04001050','(host_io+0x1050)')
    eur=eur.replace('*(volatile u32 *)0x04000540','swap_word')
    eur=eur.replace('func_ov002_021aea7c(task);','observe_bytes(task,duel_block_length(task));')
    pc=pc.replace('func_ov002_021aea7c(text);','CHECK(text[size]==0);observe_bytes(text,size);')
    pc=pc.replace('data_ov002_022d1410);','&data_ov002_022d1410);') if index=='98c' else pc
    template=template.replace('/* '+index+' */',eur+'\n'+pc)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'room.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['duel_start','duel_frame']:
            sp.run(cc+['-c','pc/'+unit+'.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
