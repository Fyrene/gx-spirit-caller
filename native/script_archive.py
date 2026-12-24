"""Keep the reconstructed NARC walker, replacing the SDK archive registration
by a caller-owned read-only view. Only the flat effect archives are supported."""
from pathlib import Path

def generate(main,out,once):
    s=(main/'func_0207dd20.legacy_sp3.c').read_text()
    s=s[s.index('typedef struct { unsigned int magic; int size; } Block;'):]
    s=once(s,'char pad[0x5c]; Header *file; Block *fat; char *image;',
        'Header *file; Block *fat,*fnt; const char *image; unsigned bytes;')
    s=once(s,'Header *file)\n{','Header *file,size_t length)\n{')
    s=once(s,'    unsigned int image;', '    const char *image;')
    s=once(s,'    if (IsValidArchiveBinary', '''    if (!file || !self || !name || strcmp(name,"ARC") ||
        length<sizeof *file || length!=file->size || file->offset!=16 || file->count!=3) return 0;
    if (IsValidArchiveBinary''')
    s=once(s,'        switch (block->magic)', '''        size_t pos=(char *)block-(char *)file;
        if (length-pos<sizeof *block || block->size<8 || (block->size&3) ||
            (unsigned)block->size>length-pos) return 0;
        switch (block->magic)''')
    s=once(s,'    FS_InitArchive((struct V810 *)self);','''    if ((char *)block!=(char *)file+length || !fat || !img || !fnt ||
        fat->size<12 || fnt->size<16 || read32(fnt+1)!=8 ||
        read32((const char *)(fnt+1)+4)!=0x10000 ||
        read32(fat+1)!=(unsigned)(fat->size-12)/8 || (fat->size-12)%8) return 0;
    self->fnt=fnt;
    self->bytes=img->size-8;''')
    s=once(s,'(unsigned int)img + 8','(const char *)img + 8')
    s=s[:s.index('    if (FS_RegisterArchiveName')]+'''    return 1;
}
'''
    (out/'script-archive.c').write_text('''#include <stdint.h>
#include <string.h>
#include "../src/main/IsValidArchiveBinary.c"
static uint32_t read32(const void *p) { uint32_t v; memcpy(&v,p,4); return v; }
'''+s+'\n#include "../script_archive.inc"\n')
