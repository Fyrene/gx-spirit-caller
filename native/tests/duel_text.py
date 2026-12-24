from pathlib import Path
import sys
import struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file

rom=Path(sys.argv[1]).read_bytes()
if rom[12:16]!=b'AYXP': raise ValueError("EUR required")
with Path('build/duel-text.bin').open('wb') as out:
    for base in ('DLG_Indx_F','DLG_Text_F','CARD_Indx_F','CARD_Name_F','CARD_IntID'):
        data=read_file(rom,'bin/'+base+'.bin')
        out.write(struct.pack('<I',len(data)))
        out.write(data)
