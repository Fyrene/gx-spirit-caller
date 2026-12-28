"""Audit only. Resolve interior EUR labels to their owning typed objects."""
import re
import sys
import subprocess
from pathlib import Path


def dump(*args):
    return subprocess.check_output(args, text=True)


def section(obj, symbol, size, section_name):
    [(pos, kind, name)] = [line.split() for line in dump('nm','-g','--defined-only',obj).splitlines()
                          if line.split()[-1] == symbol]
    assert kind == ('D' if section_name == '.data' else 'R')
    [header] = [line.split() for line in dump('objdump','-h',obj).splitlines()
                if len(line.split()) >= 7 and line.split()[1] == section_name]
    offset = int(pos,16)
    assert offset + size <= int(header[2],16)
    start = int(header[5],16) + offset
    return offset, obj.read_bytes()[start:start+size]


def check(rom):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from overlay_data import overlay
    labels = {}
    images = {}
    for i in (5,11,12,17,22):
        text = Path(f'../config/eur/arm9/overlays/ov{i:03}/symbols.txt').read_text()
        labels.update({name:int(addr,16) for name,addr in
                       re.findall(r'^(\w+) kind:(?:data\(any\)|bss) addr:(0x\w+)',text,re.M)})
        images[i] = overlay(rom,i)
    def table(i, name, size):
        base,data = images[i]
        start = labels[name]-base
        assert 0 <= start <= len(data)-size
        return data[start:start+size]
    assert labels['data_ov005_021b1a76'] == labels['gOv005_KeyboardButtons']+5*10
    assert labels['data_ov011_021d4800']+3*4 == labels['gOv011_WalkGrid']
    assert labels['gOv012_ButtonAnimations']+0x24 == labels['gOv012_ButtonSizes']+0x10
    assert labels['gOv022_MessageLengths'] == labels['gOv022_Messages']+13*2
    game = labels['gOv022_GameOver']
    assert game == labels['gOv022_Allocator']+0x48
    assert game+0x1150 == labels['data_ov022_021acaa0']+0x198
    for target,ro,rel in [('host','.rodata','R_X86_64_64'),('win64','.rdata','IMAGE_REL_AMD64_ADDR64')]:
        root = Path('build/direct')/target
        for i,path,name,size,sec in [
                (5,'creation/gOv005_KeyboardButtons','gOv005_KeyboardButtons',100,'.data'),
                (12,'gOv012_ButtonSizes','gOv012_ButtonSizes',36,ro),
                (22,'over/storage','gOv022_Messages',6*28,ro)]:
            assert section(root/(path+'.o'),name,size,sec)[1] == table(i,name,size)
        obj = root/'closet/storage.o'
        block = dump('objdump','-r',obj).split('RELOCATION RECORDS FOR ['+ro+']:')[1].split('\n\n')[0]
        refs = {int(pos,16):name for pos,name in re.findall(r'^(\w+) +'+rel+r' +(\S+)$',block,re.M)}
        for symbol,names in [('pc_closet_buttons','Clothes Disk Spirit Title Back'),
                             ('pc_choice_buttons','ListOk ListBack')]:
            buttons = ['gOv017_'+name+'Button' for name in names.split()]
            offset,raw = section(obj,symbol,len(buttons)*8,ro)
            assert not any(raw)
            for j,name in enumerate(buttons):
                assert refs[offset+j*8] == name
                assert labels[name] == labels[buttons[0]]+10*j
                unit = root/(buttons[j-j%2]+'.o')
                assert section(unit,name,10,'.data')[1] == table(17,name,10)


RULES = {
    'overlay005': [('data_ov005_021b1a76','&gOv005_KeyboardButtons[BUTTON_RETURN]')],
    'overlay011': [('data_ov011_021d4800.grid.tiles','gOv011_WalkGrid.tiles')],
    'overlay012': [('*(OutlineAnimations *)((char *)gOv012_ButtonAnimations + 0x24)',
                    'gOv012_ButtonSizes.outlines')],
    'overlay017': [('&gOv017_ClothesButton + menu->button','pc_closet_buttons[menu->button]'),
                   ('&gOv017_ListOkButton + list->button','pc_choice_buttons[list->button]')],
    'overlay022': [('data_ov022_021acaa0.coloursChanged','gOv022_GameOver.coloursChanged'),
                   ('gOv022_MessageLengths[gSave.language].length','gOv022_Messages[gSave.language].length')]
                  + [('gOv022_Allocator.gameOver.'+field,'gOv022_GameOver.'+field)
                     for field in ('timer','fadeLength','animationFile','cellFile')]
}


def rewrite(body,module):
    original = body
    for src,dst in RULES.get(module,[]):
        body = re.sub(r'(?<![\w.])'+re.escape(src)+r'(?!\w)',dst,body)
    return body, 'original' if body == original else 'owner-alias-'+module


if __name__ == '__main__':
    check(Path(sys.argv[1]).read_bytes())
    for module,rules in RULES.items():
        for src,dst in rules:
            assert rewrite(src,module)[0] == dst
            for bad in ('other.'+src,src+'Extra'):
                assert rewrite(bad,module)[0] == bad
            assert rewrite(src,'overlay000')[0] == src
    print('EUR aliases checked on both targets')
