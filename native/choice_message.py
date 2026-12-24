"""Keep the original choice command, token expansion and pack lookups on x64."""
from pathlib import Path
main=Path("../src/main")
ov=Path("../src/overlay000")

def body(base,name,signature):
    text=(base/(name+".c")).read_text()
    return text[text.index(signature+"("):]

# p1 in the DS context follows a 32-bit pointer. Keep this view outside
# GameText, where the native pointer at offset 0 uses all eight bytes.
out=r'''#include "card.h"
#include "card_context.h"
#include "game/newgame.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static struct { int *table; char *base; void *third; } pack;
extern const char *const data_020be77c[8];
extern void Task_InvokeLocked(void *);
'''
clear=body(main,"func_0202c3c8","void func_0202c3c8")
for old,new in [("s0","table"),("s4","base"),("s8","third")]:
    clear=clear.replace("data_0219a93c.p1->"+old,"pack."+new)
out+=clear
load=body(main,"func_0202c334","void func_0202c334")
load=load.replace("int v =","if (a0!=3) abort();\n    const char *v =").replace("OS_SPrintf","sprintf")
load=load.replace("data_020c6b1c",'"bin/PACK_Indx%s.bin"').replace("data_020c6b30",'"bin/PACK_Name%s.bin"')
load=load.replace("int h1","int *h1").replace("int h2","char *h2")
out+=load.replace("data_0219a93c.p1->s0","pack.table").replace("data_0219a93c.p1->s4","pack.base")
get=body(main,"func_0202c44c","char *func_0202c44c")
out+=get.replace("card_inner3_t *p = data_0219a93c.p1;",'''size_t bytes=card_length(pack.base);
    if ((unsigned)idx>=27 || card_length(pack.table)!=216 ||
        (unsigned)pack.table[2*idx]>=bytes ||
        !memchr(pack.base+pack.table[2*idx],0,bytes-pack.table[2*idx])) abort();''').replace("p->","pack.")
text=(ov/"func_ov000_021b1e40.c").read_text()
out+=text[text.index("typedef struct"):text.index("typedef struct",text.index("} State;"))]
out+=r'''
extern char *func_02018b94(void);
extern int func_ov000_021b1af8(const char *);
extern char *func_0202c0c0(int);
extern void func_0202ae1c(int),func_0202af40(void);
_Static_assert(offsetof(Save,name)==0xa3d,"player name offset");
'''
text=text[text.index("char *func_ov000_021b1e40("):]
text=text.replace("char *dst = (char *)Task_PostLocked((void *)(func_ov000_021b1af8(src) + 0x80), -4, 0);",'''size_t cap=func_ov000_021b1af8(src)+0x80;
    char *dst=malloc(cap);
    if (!dst) abort();''')
text=text.replace("char *text;","const char *text;").replace("data_02105989","data_02104f4c.name")
text=text.replace("data_02104f4c.local == data_02104f4c.language","(data_02104f4c.nameLanguage&7) == (data_02104f4c.language&7)")
text=text.replace("(unsigned char *)&src","&src").replace("(char *)func_0202b100","func_0202b100")
text=text.replace("data_02104f4c.language);","data_02104f4c.language&7);")
for offset,token in zip(("9c","ac","b8","c4"),("PLAYER_NAME()","OWNCARD()","YOURCARD()","YOURPACK()")):
    text=text.replace("data_ov000_021ba0"+offset,'"'+token+'"')
text=text.replace("strcpy(dst + j, text);","if (!text || strlen(text)+j+strlen(src+i)>=cap) abort();\n                strcpy(dst + j, text);")
assert text.count(">=cap")==4 and "Task_PostLocked" not in text
out+=text
cmd=(ov/"func_ov000_021b21b8.c").read_text()
cmd=cmd.replace("struct State","struct CommandMode").replace("extern struct CommandMode data_ov000_021c8c8c;",'''extern unsigned char vm_ram[];
#define data_ov000_021c8c8c (*(struct CommandMode *)(vm_ram+0x104c))''')
cmd=cmd.replace("int a, int b,","char *a, char *b,").replace("(int)a, (int)b,","a, b,")
out+=cmd.replace("    char *a =",'''    if (args->index>=3 || args->first<1 || args->first>3611 ||
        args->second<1 || args->second>3611) abort();
    char *a =''')
out+=body(ov,"func_ov000_021b2198","void func_ov000_021b2198")
out+='''
extern char *choice_text[2];
void choice_release(void) {
    for (int i=0;i<2;i++) {
        free(choice_text[i]);
        choice_text[i]=NULL;
    }
}
'''
Path("build/choice_message.c").write_text(out)
