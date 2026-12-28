"""Read the EUR sequence counts independently from the C cell loader."""
from pathlib import Path
import struct
import sys
import re
from review_sprites import nitro, banks


def inventory(rom):
    banks(rom)
    cells={name[:-4].lower():name for name,_ in nitro(rom,b'ncer')}
    result={}
    for name,data in nitro(rom,b'nanr'):
        assert data[:4]==b'RNAN' and data[16:20]==b'KNBA'
        n=struct.unpack_from('<H',data,24)[0]
        cell=cells.pop(name[:-4].lower())
        assert name not in result and 0<n<=29
        result[name]=(n,cell)
    assert not cells and len(result)==164
    return result



# Slot name, file expression, NitroFS stem and full native array extent.
TABLES = {
    8: [(0x21b23c0,'set->sprites','&buttonFiles','Getpack/pack_bottan',12),
        (0x21b23d0,'set->sprites','&rarityFiles','Getpack/rare',12)],
    11: [(0x21d30f8,'gOv011_PersonSprites','&files.files[FILES_PERSON]','map/HitoObj',4),
         (0x21d3108,'gOv011_ButtonSprites','&files.files[FILES_BUTTON]','map/SitaMapButton',8),
         (0x21d3118,'gOv011_RadarSprites','&files.files[FILES_RADAR]','map/Radar_Obj',5),
         (0x21d3128,'gOv011_EventSprites','&files.files[FILES_EVENT]','map/EventKun',1),
         (0x21d2fd4,'gOv011_WeekdaySprites','&weekday','map/Youbi_#',7)],
    12: [(0x21cc180,'gOv012_Room.sprites','&files.files[0]','MyRoom/Room_Obj',10),
         (0x21cc190,'gOv012_Room.personSprites','&files.files[1]','map/HitoObj',4),
         (0x21cc1a0,'gOv012_Room.mapButtonSprites','&files.files[2]','map/SitaMapButton',8),
         (0x21cc0b0,'gOv012_Room.weekdaySprites','&weekdayFiles','map/Youbi_#',7)],
    17: [(0x21b7e7c,'menu->sprites.sprites','&files','/MyRoom/PDA/PDA_Obj',29)],
    19: [(0x21b5a18,'list->sprites.sprites','&files','/MyRoom/PDA/PDA_Obj',29)]
}


def capacities(rom):
    sizes={name.decode().lower():n for name,(n,_) in inventory(rom).items()}
    from overlay_data import overlay
    result={}
    for i,rows in TABLES.items():
        base,data=overlay(rom,i)
        for addr,dest,files,stem,width in rows:
            pointers=struct.unpack_from('<4I',data,addr-base)
            for ptr,ext in zip(pointers,['NCER','NANR','NCGR','NCLR']):
                filename=stem+'.LZ'+(ext.lower() if i in (17,19) else ext)
                assert data.startswith(filename.encode()+b'\0',ptr-base)
                if i in (17,19):
                    assert '"'+filename+'"' in Path('pc/pda/storage.c').read_text()
            for lang in 'efgijs':
                key=stem.replace('#',lang).lstrip('/').lower()+'.lznanr'
                assert 0<sizes[key]<=width
            result['overlay%03d'%i,dest,files]=width
    assert max(n for k,n in sizes.items() if k.startswith(('bustup/','charamake/')))==18
    result['overlay003','janken->figures[side].sprites[part]','files']=18
    return result


def rewrite(module,body,sizes):
    def call(m):
        args=[x.strip() for x in m[1].split(',')]
        if len(args)!=10 or args[5] not in ('ENGINE_MAIN','ENGINE_SUB','engine'):
            return m[0]
        dest=args[2]
        width=sizes.get((module,dest,args[6]))
        if not width:
            return m[0]
        # Require a full array in this caller. A pointer-to-first is not sufficient.
        guard=('_Static_assert(__builtin_types_compatible_p(__typeof__('+dest+'),'
               'CellAnimation *['+str(width)+']),"sprite capacity"); ')
        args.insert(3,'sizeof ('+dest+') / sizeof ('+dest+')[0]')
        return guard+'pc_load_cell_set('+', '.join(args)+');'
    new=re.sub(r'\bSpriteSet_Load\(([^;{}]+)\);',call,body)
    if new==body or 'SpriteSet_Load(' in new:
        return body,'original'
    if module in ('overlay017','overlay019'):
        new=new.replace('files = gOv'+module[-3:]+'_PdaSpriteFiles;', 'files = pc_pda_sprite_files;')
    if module=='overlay011':
        # The 15-word EUR owner becomes a typed, pointer-width-aware table.
        # The loop starts at zero, increments once and only indexes five buttons.
        old='CardData_SetWork(data_ov011_021d4000.gameText);'
        loop='for (i = 0; i < (u32)BUTTONS; i++) {'
        if new.count(old)!=1 or new.count(loop)!=1:
            return body,'original'
        operations=new.split(loop)[1].split('}')[0]
        if re.search(r'\bi\s*[-+*/=]|&i\b',operations) or operations.count('[i]')!=8:
            return body,'original'
        new=new.replace(old,'pc_bind_card_tables(&data_ov011_021d4000.gameText);')
        new=new.replace(loop,'_Static_assert(BUTTONS==5,"map buttons"); '+loop.replace('(u32)',''))
    return new,'capacity-'+module


if __name__=='__main__':
    rom=Path(sys.argv[1]).read_bytes()
    sizes=capacities(rom)
    for mod,dest,files in sizes:
        sample='SpriteSet_Load(&a, &b, '+dest+', 0, 0, ENGINE_MAIN, '+files+', 0, 0, loaded);'
        for bad in [sample.replace(dest,dest+'+1'),sample.replace('ENGINE_MAIN','0'),
                    sample.replace(', '+files+',',', other,'),sample.replace(', loaded','')]:
            assert rewrite(mod,bad,sizes)[1]=='original'
    for name,(n,cell) in inventory(rom).items():
        print(n,cell.decode('ascii'),name.decode('ascii'))
