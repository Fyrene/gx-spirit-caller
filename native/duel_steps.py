"""Bind a zero-terminated EUR scene table to verified native C entry points."""
from pathlib import Path
import re,sys
from overlay_paths import OverlayPaths,word

def step_table(rom,bank,symbol):
    module=f'ov{bank:03}'
    overlay=OverlayPaths(rom,bank)
    start=overlay.names[symbol]
    end=min(x for x in overlay.names.values() if x>start)
    symbols=Path(f'../config/eur/arm9/overlays/{module}/symbols.txt').read_text()
    calls=[]
    for pos in range(start,end,4):
        target=word(overlay.data,pos-overlay.base)
        if pos==end-4:
            if target or pos in overlay.refs: raise ValueError('missing sentinel')
            break
        if overlay.refs.get(pos)!=target: raise ValueError(hex(pos))
        name,=re.findall(r'^(\w+) kind:function\(arm,size=\w+\) addr:'+f'0x{target:08x}'+r'$',symbols,re.M)
        source=Path(f'../src/overlay{bank:03}/{name}.c').read_text()
        if not re.search(r'^int '+name+r'\(void\) \{',source,re.M): raise ValueError(name)
        calls.append(name)
    if not calls or (end-start)%4:raise ValueError(symbol)
    return ''.join(f'extern int {name}(void);\n' for name in calls)+f'int (*{symbol}[])(void)={{'+','.join(calls)+',0};\n'

if __name__=='__main__':
    import hashlib
    rom=Path(sys.argv[1]).read_bytes()
    if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
        raise ValueError('EUR dump mismatch')
    Path('build/duel-steps.c').write_text(step_table(rom,2,'data_ov002_022cba04'))
