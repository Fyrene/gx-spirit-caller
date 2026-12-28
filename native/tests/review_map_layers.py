"""Generate private test reference, keeping the EUR split copies and explicit padding."""
import struct,re,json
def reference(image,base):
    def label(addr):
        pos=addr-base
        assert 0<=pos<len(image)
        return json.dumps(image[pos:image.index(0,pos)].decode('ascii'))
    fields=struct.unpack_from('<49I',image,0x22cc154-base)
    text='''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <nitro/g2.h>
#include "display_regs.h"
extern unsigned char data_ov002_022d016c[];
#define func_02094688(src,dst,size) memcpy(dst,src,size)
#undef OS_SPrintf
#define OS_SPrintf(buf,...) do { if ((unsigned)snprintf(buf,sizeof buf,__VA_ARGS__)>=sizeof buf) abort(); } while(0)
'''
    text+='static const char *fields[]={'+','.join(map(label,fields))+'};\n'
    for key in ('022aab4c','022aa7b8'):
        from pathlib import Path
        s=Path('../src/overlay002/func_ov002_'+key+'.c').read_text()
        s=s[s.index('void func_ov002_'+key):].replace('func_ov002_','eur_')
        for src,dst in [('int value; unsigned','const char *value; unsigned'),('unsigned short buf[24]', '(void)self; unsigned short buf[24]'),
                        ('Desc ', 'BackgroundLoad '),('signed char name','char name'),('(Obj *)&','&'),
                        ('*(unsigned int *)(gSharedState+0xb84)','gSharedState.unkb84'),
                        ('data_ov002_022cc154','fields'),('gSave.page','(int)pc_field_layout()'),
                        ('.task','.file'),('.dst','.tileOffset'),('.size','.paletteOffset'),
                        ('*(volatile unsigned int *)0x04001014','REG_DB_BG1OFS'),
                        ('*(volatile unsigned int *)0x04001010','REG_DB_BG0OFS'),
                        ('*(volatile unsigned int *)0x04001000','REG_DB_DISPCNT'),
                        ('*(volatile unsigned short *)0x04001008','REG_DB_BG0CNT'),
                        ('*(volatile unsigned short *)0x0400100a','REG_DB_BG1CNT')]:
            s=s.replace(src,dst)
        s=re.sub(r'data_ov002_(022cc3[0-9a-f]{2})',lambda m:label(int(m[1],16)),s)
        s=re.sub(r'([abcd])\.flags=\(\1.flags & ~15\)\|([569]);',r'\1.layer=\2;',s)
        s=s.replace('.flags|=0x10;', '.useExtendedPalette=1;')
        s=s.replace('.mode &= ~0x1c000;', '.extendedSlot=0;')
        s=s.replace('a.mode=(a.mode & ~0x1c000)|0x4000;', 'a.extendedSlot=1;')
        for d,ptr in [('a','pixels'),('b','pixels'),('d','buf')]:
            if d+'.src='+ptr+';' in s:
                s=s.replace(d+'.src='+ptr+';','').replace('GraphicsLoad_Run(&'+d+');',
                    'if(!upload_text_map(&'+d+',(u16 *)'+ptr+',768)){abort();}')
        assert '0x0400' not in s and '.src=' not in s
        text+=s+'\n'
    return text
