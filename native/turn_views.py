"""Offline turn prefix. Use the original gates and fail at unsupported
active branches. Do not add partial definitions to the raw provider index."""
import re

def generate(ov,out,once,steps):
    def source(code):
        name='func_ov002_'+code if code[0].isdigit() else code
        return (ov/(name+'.c')).read_text(encoding='utf-8-sig').replace('#include "ov002_core.h"','#include "../src/overlay002/ov002_core.h"')
    def write(code,s):
        (out/('turn-'+code+'.c')).write_text('#include <stdlib.h>\n#include <stdio.h>\n'+s)
    def stop(label):return f'{{ fputs("Unbound turn {label}\\n",stderr); abort(); }}'
    # Integer side was reconstructed as a pointer on two sides of the edge.
    for n in ('021b025c','021b0388'):
        s=source(n).replace('void *self','int self').replace('void *a, int b','int a, int b')
        write(n,s.replace('int player = (int)self;', 'int player = self;'))
    for n,reader in [('Ov002_SlotHasEffect','021b3c10'),('021b4054','021b3c5c')]:
        s=source(n)
        write(n,once(s,'extern int func_ov002_'+reader, 'extern void *func_ov002_'+reader))
    # Retain the original constant-argument busy checks. Inline them with
    # the same owner view used by Ov002_RunCommandQueue.
    s=(out/'queue-busy.c').read_text()
    s=once(s,'__attribute__((always_inline)) int','static inline __attribute__((always_inline)) int')
    busy=s
    for n in ('021ae7a8','021b1254','021d1250'):
        s+=source(n).replace('extern int Ov002_IsScreenCommandBusy(int arg);','')
    s=once(s,'func_ov002_0229ade0(3, 0, 0, 0);',stop('selection screen'))
    write('input',busy+source('021ca6f8').replace('extern int Ov002_IsScreenCommandBusy(int arg);',''))
    write('busy',s)
    s=once(source('022b394c'),'int unused0, int unused1','void *unused0, int unused1')
    s=once(s,'022b3434((int)self','022b3434(self')
    write('hud','#define Touch_IsHeld func_02006194\n'+s)
    s=once(source('021b141c'),'    func_ov002_021b12bc();', '    '+stop('action'))
    write('action',s)
    for n in ('0226a928',):
        s=source(n)
        mark='if (data_ov002_022d016c.active == 0) return 0;'
        if s.count(mark)!=1:raise ValueError(n)
        s=s[:s.index(mark)+len(mark)]+'\n    '+stop(n+' active request')+'\n}\n'
        if n=='0226a928':s=once(s,'void *side;', 'int side;')
        write(n,s)
    s=source('02279b84')
    for flag in ('flag0','flag6'):
        a=s.index(' if(data_ov002_022cd300.'+flag+') {')+1
        b=s.index(' {',a)
        c=s.index('\n }',b)
        s=s[:b]+' '+stop('selection '+flag)+s[c+3:]
    write('selection',s)
    s=source('021e73a4')
    for n in ('021e3dac','021e4ba8','021e71a4','022465d4'):
        s=once(s,'return func_ov002_'+n+'();',stop(n))
    write('effects',s)
    s=once(source('021b0930'),'func_ov002_02269b90();',stop('remote player'))
    write('turn',s)
    order=re.search(r'data_ov002_022ca998\[\]\)\(void\)=\{([^}]+)\}',steps)
    if not order or not order[1].startswith('func_ov002_02265bd8,func_ov002_02262994,'):raise ValueError('turn order')
    s=source('021b08a8')
    s=once(s,'extern Fn data_ov002_022ca998[];', 'extern int func_ov002_02265bd8(void),func_ov002_02262994(void);\nstatic Fn const data_ov002_022ca998[]={'+','.join(order[1].split(',')[:2])+'};')
    s=once(s,'if (func_ov002_022663cc() == 0) {\n            return 0;\n        }',stop('slot effect 151e'))
    s=once(s,'    fn = data_ov002_022ca998[','    if((unsigned)data_ov002_022cf16c.turnStep>=2) '+stop('after draw phase')+'\n    fn = data_ov002_022ca998[')
    write('dispatch',s)

    import hand_width
    for n in ('02262994','Ov002_DiscardHandCard','021b0bdc','021b0df8','Ov002_DestroyHandCard','02255e54','02255f6c'):
        p=ov/(('func_ov002_' if n.startswith('0') else '')+n+'.c')
        view=hand_width.adapt(p,source(n))
        if view==source(n):raise ValueError(n)
        write(n,view)
    write('mask',once(source('Ov002_GetSpellImmunityMask'),'slot + (unsigned int)p','p + slot'))
    # Dispatch tables contain ARM addresses. Stop at the first call needing
    # a relocated callback or a link packet, never return a default result.
    write('link',once(source('021b1570'),'func_ov002_0229cd1c(buf, i * 2);',stop('link send')))
    write('query',once(source('021b59b0'),'if (func_ov002_02257a44((int)self)) return 6;',stop('effect query')))
    s=source('021fd270')
    if s.count('result = Ov002_CanActivateEffect(self, other);')!=3:raise ValueError('activation')
    write('activate',s.replace('result = Ov002_CanActivateEffect(self, other);',stop('effect activation')))

    # The node from 022555a4 is an address all the way through filtering.
    # Only masks, slot indices and flags stay 32-bit.
    for n in ('Ov002_ComputeSlotLevel', 'Ov002_GetSlotAttributeWithPriority', '022555a4', '021ded54', 'Ov002_DestroySlot', 'Ov002_DestroySlots', 'Ov002_MoveSlotsByEffect', 'Ov002_FilterMovableSlots'):
        s=source(n)
        if n.startswith(('Ov002_Compute','Ov002_GetSlotAttribute')):
            s,count=re.subn(r'\((?:u32|unsigned int)\)data_ov002_022cf16c','data_ov002_022cf16c',s)
            if count!=1:raise ValueError(n)
        else:
            edge=r'(func_ov002_021ded54|Ov002_(?:DestroySlots?|MoveSlotsByEffect|FilterMovableSlots|CanMoveSlotByEffect))'
            s,count=re.subn(edge+r'\(int (a|arg0),',r'\1(void *\2,',s)
            if count!=(1 if n=='Ov002_MoveSlotsByEffect' else 2):raise ValueError((n,count))
            s=s.replace('(int)&n','&n').replace('(int)arg,','arg,')
        write(n,s)

    write('prompt',once(source('021ae400'),'func_ov002_0229ade0(0x31, 0, b, 0);',stop('local prompt')))
    import duel_display
    write('phase-tile',duel_display.adapt('022b005c',source('022b005c')))
    legacy=ov.parent.parent/'libs/nitro/func_ov002_022aacbc.legacy.c'
    write('phase-end',once(legacy.read_text(),'int unused0','void *unused0'))
