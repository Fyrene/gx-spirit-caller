"""Widen the allocation sites of four original readers, not the disk structs."""
import re

def generate(main,out,once):
    for suffix,kind,allocs in (
        ('59c','pose',['Dst13']),
        ('614','texture',['Result','Entry *','Entry','Item *','Item']),
        ('7fc','material',['List','Entry *','Entry','Item *','Item']),
        ('a00','color',['List','Entry *','Entry'])):
        src=(main/f'func_0200b{suffix}.c').read_text()
        s=src.replace('extern int Task_PostLocked(void *arg0,','extern void *Task_PostLocked(int arg0,')
        expected={
            'pose': [24], 'texture':[8,0,12,20,16],
            'material':[8,0,16,52,8], 'color':[8,0,20]}[kind]
        sizes=iter(zip(allocs,expected))
        def alloc(m):
            t,n=next(sizes)
            old=m[1].replace('(void *)','')
            if n==0:
                if old!='(count * 4)':raise ValueError(old)
                mult='count*'
            else:
                if int(old,0)!=n:raise ValueError(old)
                mult=str(n//4)+'*' if t=='Item *' else ''
            return f'Task_PostLocked({mult}sizeof({t}), _Alignof({t}), 0)'
        s,n=re.subn(r'Task_PostLocked\(([^,]+), 4, 0\)',alloc,s)
        if n!=len(allocs):raise ValueError(kind)
        if kind=='pose':
            s=once(s,'Fill32(0, d, 0x18);','Fill32(0, d, sizeof *d);')
        else:
            s=once(s,'Fill32(0, out, 8);','Fill32(0, out, sizeof *out);')
        if kind=='color':
            s=once(s,'Fill32(0, out->items[i], 0x14);','Fill32(0, out->items[i], sizeof(Entry));')
            if s.count('(unsigned int)base')!=3:raise ValueError('color axes')
            s=s.replace('(unsigned int)base','(char *)base')
        (out/f'script-{kind}.c').write_text(s+f'\n#define ANIM_{kind} 1\n#include "../script_animation.inc"\n')
