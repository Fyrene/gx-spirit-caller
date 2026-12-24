"""Keep the original page selection, scroll offsets and middle patch.
Pass temporary tile maps as bounded native buffers, never 32-bit addresses."""
def generate(ov,out,once,regs):
    for name in ('aa7b8','aab4c'):
        s=(ov/f'func_ov002_022{name}.c').read_text()
        s=once(s,'extern int data_ov002_022cc154[];', 'extern char *data_ov002_022cc154[];')
        s=once(s,'int f4; void *src;', 'int f4; int map;')
        s=once(s,'extern int GraphicsLoad_Run(Desc *);','''extern int GraphicsLoad_Run(Desc *);
extern int GraphicsLoad_Map(Desc *,unsigned short *,size_t);''')
        s=s.replace(' signed char ', ' char ')
        s=s.replace('OS_SPrintf(', 'field_format(')
        if name=='aa7b8':
            s=once(s,'int value;', 'const char *value;')
            s=regs(s,[0x1014]+[0x100a]*4+[0x1010]+[0x1008]*4+[0x1000]*3)
            fields={'a':'pixels','b':'pixels'}
        else:
            fields={'d':'buf'}
        for obj,dest in fields.items():
            s=once(s,f' {obj}.src={dest};','')
            s=once(s,f'GraphicsLoad_Run(&{obj});',f'if (!GraphicsLoad_Map(&{obj},(unsigned short *){dest},32*24)) abort();')
        s=once(s,'} Desc;', '''} Desc;
_Static_assert(sizeof(Desc)==48 && offsetof(Desc,flags)==24 && offsetof(Desc,dst)==16,"native map request");''')
        (out/f'field-{name}.c').write_text('''#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define field_format(dst,fmt,arg) do { if ((unsigned)snprintf(dst,sizeof(dst),fmt,arg)>=sizeof(dst)) abort(); } while(0)
'''+s)

    # Specialize the original state switch at the available offline entries.
    # The ordinary mode recurses once from 1 to 2. Keep that call in C.
    s=(ov/'func_ov002_022a57b8.c').read_text()
    s=once(s,'void func_ov002_022a57b8(int *p,','static inline __attribute__((always_inline)) void enter(int *p,')
    (out/'field-enter.c').write_text('#include <stdlib.h>\n'+s+'''
void func_ov002_022a57b8(int *p,unsigned state,int index) {
    if (state==3 && (unsigned)index<6) { enter(p,3,index); return; }
    if (index!=0) abort();
    if (state==1) enter(p,1,index);
    else if (state==2) enter(p,2,index);
    else abort();
}
''')
    s=(ov/'func_ov002_022a392c.c').read_text()
    # Neither special-mode branch runs offline. Keep the original condition
    # and reject unsupported resources before the first call in each.
    s=s.replace(' signed char ', ' char ')
    for label in ['data_ov002_022cbe74','data_ov002_022cbea4']:
        line='        t1 = File_Load('+label+', 4, 0);'
        s=once(s,line,'        abort(); /* special mode */\n'+line)
    import affine_abi
    s=affine_abi.adapt(s)
    (out/'field-mode.c').write_text('#include <stdlib.h>\n'+s)
    s=(ov/'func_ov002_022a3f44.c').read_text()
    s=regs(s,[0]*3+[12]*3+[14]*3+[0x50]+[0x100c]*3+[0x100e]*3+[0x1050])
    s=once(s,'func_0208e2f4(u16 *','func_0208e2f4(volatile u16 *')
    s=once(s,'u32 a : 8, b : 8;', 'u32 a : 8, b : 8; u32 :16;')
    (out/'field-start.c').write_text(s+'\n_Static_assert(sizeof(Obj)==48,"start descriptor");\n')
    # The display owner has two widened leading pointers. Mode 26 only
    # touches integer fields after the asserted c34 member.
    s=(ov/'func_ov002_022b809c.c').read_text()
    s=once(s,'int func_ov002_022b809c(char *p,','static inline __attribute__((always_inline)) int display(char *p,')
    s=once(s,'Script_Close(((void **)(p+0xd50))[C(0xc6a).side]);',
           'fprintf(stderr,"Unbound active message Script_Close\\n"); abort();')
    (out/'field-display.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n'+s+'''
int func_ov002_022b809c(void *p,int mode,int value) {
    if (mode==12 && value==0) return display((char *)p+2*(sizeof(void *)-4),12,0);
    if (mode!=26 || value!=0) abort();
    return display((char *)p+2*(sizeof(void *)-4),26,0);
}
''')

    # Same native destination for all four BG shadow matrices. VBlank
    # transfers the values to hardware, never an address into the DS image.
    for suffix,addresses in [('a3b84',[0]*6+[0x50]*4),
                             ('a4250',[0]*4+[14]*4+[0x50]*5+[0x1000]*4+[0x100c]*4+[0x1050]*5)]:
        s=regs((ov/f'func_ov002_022{suffix}.c').read_text(),addresses)
        s=affine_abi.adapt(s)
        if suffix=='a4250':
            s=once(s,'void *p0; int f4;', 'int active; int f4;')
            s=once(s,'struct F022b3020 *,void *','struct F022b3020 *,int')
            s=once(s,'(void *)1','1')
        (out/f'field-{suffix}.c').write_text(s)
    # 022b2fbc sets words +0 and +4 independently, 022b303c tests word +0
    # as a flag. No pointer is stored here despite the recovered prototype.
    s=(ov/'func_ov002_022b3020.c').read_text()
    s=once(s,'void *p0;', 'int p0;')
    s=once(s,'void *arg1','int arg1')
    s=once(s,'func_ov002_022b303c(struct F022b3020 *self','func_ov002_022b303c(char *self')
    s=once(s,'func_ov002_022b303c(self, self->f4);','func_ov002_022b303c((char *)self, self->f4);')
    (out/'field-toggle.c').write_text(s+'\n_Static_assert(sizeof(struct F022b3020)==8,"two HUD flags");\n')

    # Phase banners use a second affine destination and the same native
    # 48-byte graphics request as the start banner (map is zero).
    s=(ov/'func_ov002_022a4874.c').read_text()
    s=once(s,'G2x_SetBGyAffine_(0x04001030,','G2x_SetBGyAffine_((uintptr_t)0x04001030,')
    s=regs(s,[0x100e]*3+[0x1030,0x1050]+[0x1000]*3)
    s=once(s,'u32 a:8, b:8;', 'u32 a:8, b:8; u32 :16;')
    s=once(s,'OS_SPrintf(buf, data_ov002_022cbf50, data_ov002_022cbe10[p[1]]);',
        'if ((unsigned)p[1]>=6 || (unsigned)snprintf(buf,sizeof buf,data_ov002_022cbf50,data_ov002_022cbe10[p[1]])>=sizeof buf) abort();')
    (out/'phase-open.c').write_text('#include <stdio.h>\n#include <stdlib.h>\n'+affine_abi.adapt(s)+'\n_Static_assert(sizeof(Obj)==48,"phase descriptor");\n')
    s=(ov/'func_ov002_022a4a30.c').read_text()
    s=regs(s,[0x1000]*6+[0x1050]*5+[0x100e])
    s=once(s,'func_0208e2f4(u16 *','func_0208e2f4(volatile u16 *')
    (out/'phase-update.c').write_text(affine_abi.adapt(s))

    s=(ov/'func_ov002_022a5984.c').read_text()
    for fn in ('022a4ed8','022a51e0'):
        s=once(s,'func_ov002_'+fn+'(p);','abort(); /* unbound '+fn+' */')
    (out/'phase-tick.c').write_text('#include <stdlib.h>\n'+s)
