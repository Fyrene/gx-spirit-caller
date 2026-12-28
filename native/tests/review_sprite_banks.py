"""From native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, struct, subprocess as sp, sys, tempfile
sys.path.insert(0,str(Path('tests').resolve()))
from review_texts import listing
from prepare import read_file, unpack

rom=Path(sys.argv[1]).resolve()
raw=rom.read_bytes()
with tempfile.TemporaryDirectory() as tmp:
    corpus=Path(tmp)/'colors.bin'
    with corpus.open('wb') as out:
        for path in listing(raw):
            if path.startswith((b'WiFi/',b'FriendMenu/',b'CharaMake/')) or not path.lower().endswith(b'nclr'):
                continue
            data=read_file(raw,path.decode('ascii'))
            if data[0]==16:
                data=unpack(data)
            offset,blocks=struct.unpack_from('<HH',data,12)
            for i in range(blocks):
                tag,length=struct.unpack_from('<4sI',data,offset)
                if tag==b'TTLP':
                    break
                offset+=length
            size,rel=struct.unpack_from('<II',data,offset+16)
            start=offset+8+rel
            if tag!=b'TTLP' or size!=512 or start!=40 or start+size>offset+length or len(path)>=96:
                raise ValueError(path)
            out.write(path.ljust(96,b'\0')+data[start:start+size])
    for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['cell_player','sprite_palette']:
            sp.run(cc+['-c','pc/'+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[Path(__file__).with_suffix('.c'),f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        prefix='Z:' if target=='win64' else ''
        sp.run((['wine'] if prefix else [])+[exe,prefix+str(rom),prefix+str(corpus)],cwd='build/solo',check=True)
