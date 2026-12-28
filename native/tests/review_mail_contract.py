"""Audit-only checks for overlay 15. Never emit production sources."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file, unpack

def update(path):
    s=Path(path).read_text()
    start=s.index('int Ov015_UpdateMail(void) {')
    return s[start:s.index('\n}',start)+2]

def check():
    s=update('../src/overlay015/ov015_mail.cpp')
    for old,new,count in [
        ('gOv015_MailScreen','pc_mail_list',s.count('gOv015_MailScreen')),
        ('MailScreen *screen','PcMailList *screen',1),
        ('Mail *mail','PcMailEntry *mail',1),
        ('mail->opened = 1;\n            mail->listed = 1;','mail->flags |= MAIL_READ | MAIL_LISTED;',1),
        ('''    if (screen->file != 0) {
        NNS_G2dTickCellAnimation(&screen->newIcon, ONE_FRAME);
        screen->iconCells[ICON_NEW] = screen->newIcon.cell;
    }''','    pc_tick_mail_icon();',1)]:
        assert count and s.count(old)==count
        s=s.replace(old,new)
    assert s==update('pc/list/scene.c')
    assert '''void pc_tick_mail_icon(void) {
    if (!pc_mail_list.file) return;
    NNS_G2dTickCellAnimation(pc_mail_list.newIcon, ONE_FRAME);
    set_icon(ICON_NEW, pc_mail_list.newIcon->cell);
}''' in Path('pc/list/mail.c').read_text()
    for word in range(65536):
        assert word|6 == (word&0xfff9)+2+4

def extract(rom,out):
    base,data=overlay(rom,15)
    with out.open('wb') as stream:
        for i,a in enumerate(struct.unpack_from('<4I',data,0x21b5ba0-base)):
            path=data[a-base:data.index(0,a-base)].decode()
            assert path.startswith('/DataRoom/parts.')
            blob=unpack(read_file(rom,path[1:],ignore_case=True))
            if i<2:
                at=(40,32)[i]
                n,offset=struct.unpack_from('<II',blob,at)
                assert n==(0x6700,512)[i] and 24+offset+n<=len(blob)
                blob=blob[24+offset:24+offset+n]
            stream.write(struct.pack('<I',len(blob)))
            stream.write(blob)

if __name__=='__main__':
    check()
    extract(Path(sys.argv[1]).read_bytes(),Path(sys.argv[2]))
