"""Bind all 18 font pointers and both path templates from EUR relocations."""
from pathlib import Path
import hashlib,json,re,struct,sys
from overlay_data import backwards
from prepare import word
rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
start,_,base,size=struct.unpack_from('<4I',rom,32)
packed=rom[start:start+size]
arm=backwards(packed,size+word(packed,size-4))
relocs=set(Path('../config/eur/arm9/relocs.txt').read_text().splitlines())
def name(address):
    target=word(arm,address-base)
    if f'from:{address:#010x} kind:load to:{target:#010x} module:main' not in relocs:
        raise ValueError(hex(address))
    begin=target-base
    return arm[begin:arm.index(0,begin,begin+32)].decode('ascii')
formats=[name(0x020c3cc8+4*i) for i in range(2)]
if formats!=['/font/%s.bin','/LCFont/%s.LZbin']: raise ValueError(formats)
names=[name(0x020b46e0+4*i) for i in range(18)]
if not all(re.fullmatch(r'\w{1,12}',n) for n in names): raise ValueError(names)
src=Path('../src/main/Text_LoadFonts.c').read_text()
for a,b in [
    ('extern int data_02102d04[][2];',''),
    ('extern char *data_020c3cc8[];','static const char *const font_formats[]={' + ','.join(map(json.dumps,formats))+'};'),
    ('extern int data_020b46e0[][2];','static const char *const font_names[]={' + ','.join(map(json.dumps,names))+'};'),
    ('extern void Text_FreeFonts(void);',''),('extern int File_Load(char *buf, int a, int b);',''),
    ('int r;','void *r;'),('Text_FreeFonts();','func_02001ba4();'),
    ('data_020c3cc8[idx], data_020b46e0[i][j]','font_formats[idx], font_names[2*i+j]'),
    ('File_Load(buf, 4, 2)','font_read(buf)'),('data_02102d04[i][j]','data_02102c7c.widths[2*i+j]')]:
    if src.count(a)!=1: raise ValueError(a)
    src=src.replace(a,b)
header=Path('build/replay/native/build/font.inc').read_text()
if header.count('unsigned char *widths[9];')!=1: raise ValueError('font pointer count')
Path('build/font_table.inc').write_text(header.replace('unsigned char *widths[9];','unsigned char *widths[18];'))
Path('build/font_requests.inc').write_text(src)
