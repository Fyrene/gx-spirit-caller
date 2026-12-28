"""Restrict each icon and label comparison to its reviewed pointer conversion."""
from pathlib import Path
import re

for family,arg,kind in [('Attribute','attribute','ATTRIBUTE'),('Type','type','TYPE'),
                        ('SpellTrap','icon','SPELL_TRAP')]:
    unit='Ov006_Load'+family+'Icon.c'
    src=Path('../src/overlay006',unit).read_text()
    declaration=r'extern const char gOv006_Path'+family+r'Icon\[\]; +/\* [^\n]* \*/\n\n'
    src,n=re.subn(declaration,'',src)
    if n!=1:
        raise ValueError(unit)
    src=src.replace('    BackgroundLoad load;\n    char path[32];',
                    '    (void)page;\n    BackgroundLoad load;')
    src=src.replace(f'OS_SPrintf(path, gOv006_Path{family}Icon, gOv006_{family}IconNames[{arg}]);',
                    f'const char *path = pc_deck_icon_path(PC_{kind}, {arg});\n        if (!path) return 0;')
    if src!=Path('pc/deck',unit).read_text():
        raise ValueError(unit)

for name in ['ClearName','ClearText','GetLabelTiles']:
    unit='Ov000_'+name+'.c'
    src=Path('../src/overlay000',unit).read_text()
    if name=='GetLabelTiles':
        src=src.replace('return (char *)(label->tiles + (label->engine == ENGINE_MAIN ? 0x6400000 : 0x6600000));',
                        'int layer = label->engine == ENGINE_MAIN ? LAYER_OBJ : LAYER_DB_OBJ;\n'
                        '    return (char *)Layer_GetTiles(layer) + label->tiles;')
    else:
        src=src.replace('(void *)(tiles + (int)Layer_GetTiles(LAYER_DB_BG3))',
                        '(char *)Layer_GetTiles(LAYER_DB_BG3) + tiles')
    if src!=Path('pc',unit).read_text():
        raise ValueError(unit)
for name in ['DrawName','DrawText']:
    unit='Ov000_'+name+'.c'
    src=Path('../src/overlay000',unit).read_text()
    if src.count('(char *)(tiles + memory)')!=(1 if name=='DrawName' else 2):
        raise ValueError(unit)
    src=src.replace('int memory;', 'char *memory;')
    src=src.replace('memory = (int)Layer_GetTiles','memory = Layer_GetTiles')
    src=src.replace('(char *)(tiles + memory)','memory + tiles')
    if src!=Path('pc',unit).read_text():
        raise ValueError(unit)
