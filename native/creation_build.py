"""Build typed host variants at the resource boundaries. No menu logic here."""
from pathlib import Path
import re

root=Path("../src/overlay014")
dest=Path("build/creation")
dest.mkdir(exist_ok=True)
for name in ("Ov014_AddPlayerSprites","ov014_menu"):
    s=(root/(name+".c")).read_text()
    s,n=re.subn(r'((?:player->parts\[PART_\w+\]|menu->sprites)\.sprite)->cell',r'host_cell_ref(\1)',s)
    assert n==(5 if name.startswith("Ov014") else 6)
    (dest/(name+".c")).write_text(s.replace('#include "game/ov014_core.h"','#include "game/ov014_core.h"\nextern int host_cell_ref(CellAnimation *);'))

# Static symbol names, no embedded art. Filename strings come from the local pack.
symbols=Path("../config/eur/arm9/overlays/ov014/symbols.txt").read_text()
names=re.findall(r"^(gOv014_Path\w+) kind:data",symbols,re.M)
assert len(names)==26
with (dest/"paths.c").open("w") as f:
    f.write('#include <stdio.h>\n#include <string.h>\n')
    for name in names:
        f.write(('unsigned ' if name.endswith('FaceNclr') else '')+'char '+name+'[64];\n')
    f.write('static void *paths[]={'+','.join(names)+'};\n')
    f.write('''int creation_paths(void) {
    FILE *f=fopen("creation.bin","rb");
    if (!f) return 0;
    int ok=1;
    for (unsigned i=0;ok && i<sizeof paths/sizeof paths[0];i++) {
        char *p=paths[i];
        ok=fread(p,1,64,f)==64 && !p[63] && *p=='/';
        if (ok && strchr(p,'%')) {
            char *fmt=strchr(p,'%');
            ok=!strncmp(fmt,"%02d",4) && !strchr(fmt+1,'%');
        }
    }
    ok=ok && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
''')
# Keep both whole loader bodies with shared pointer fields instead of int addresses.
src=Path("../src/main")
s=(src/"func_0202ae1c.c").read_text()
s=s[s.index("void func_0202ae1c"):]
for offset,path in zip(("697c","6990","69a4","69c0","69d4","69e8","69fc","6a10"),
    ("bin/CARD_Prop.bin","bin/CARD_IntID.bin","card/CARD_5tx128_idx.bin","bin/CARD_Indx_#.bin","bin/CARD_Name_#.bin","bin/CARD_Sort_#.bin","bin/DLG_Indx_#.bin","bin/DLG_Text_#.bin")):
    s=s.replace("&data_020c"+offset,'"'+path+'"')
s=s.replace("s32 arg0","int arg0").replace("data_0219a93c->unk","resources.f_")
s=re.sub(r'\.f_([048C]) ',r'.f_0\1 ',s).replace("f_0C","f_0c").replace("f_2C","f_2c")
release=(src/"func_0202af40.c").read_text()
release=release[release.index("void func_0202af40"):].replace('data_0219a93c->','resources.')
release=release.replace("void func_0202af40(void) {","void func_0202af40(void) {\n    creation_unbind();")
s=s[:s.rindex("}")]+"    if (!creation_tables()) abort();\n}\n"
(dest/"card_files.inc").write_text(release+"\n"+s)
