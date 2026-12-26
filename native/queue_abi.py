"""Native copy boundary shared by offline, link and battle-slot code."""
import re

def copy_view(s):
    fn='func_ov002_0229cd70'
    if fn+'(' not in s:return s
    if 'void '+fn+'(int a, int b, int c)\n{' in s:
        s=s.replace('func_02094688(int src, int dst, int size)','func_02094688(const void *src, void *dst, unsigned size)')
        s=s.replace(fn+'(int a, int b, int c)',fn+'(void *a, const void *b, int c)')
        if 'func_02094688(b, a, c);' not in s:raise ValueError('copy order')
        return s
    s,n=re.subn(r'extern void '+fn+r'\([^;]+\);','extern void '+fn+'(void *,const void *,int);',s)
    if n!=1:raise ValueError('copy declaration')
    return ''.join(line.replace('(int)','') if fn+'(' in line else line for line in s.splitlines(True))
