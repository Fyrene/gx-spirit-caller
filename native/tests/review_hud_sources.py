"""Verify checked-in EUR HUD test bodies. Never transform a production unit."""
from pathlib import Path
import re

def expected():
    bodies = []
    for suffix in ('3fbc','4588','4df0','303c','394c','36f0'):
        name='func_ov002_022b'+suffix
        text=Path('../src/overlay002',name+'.c').read_text()
        body=text[text.index('void '+name+'('):].strip()
        body=body.replace(name,'static_reference_'+suffix)
        if suffix=='303c':
            body=body.replace('gKeys + 0x52','(char *)&gKeys + 0x52')
            body=body.replace('gSharedState + 0xb9c','(char *)&gSharedState + 0xb9c')
            body=body.replace('(o,','((PcLifeHud *)o,').replace('31a4(o)','31a4((PcLifeHud *)o)')
        if suffix=='394c':
            body=body.replace('(struct FuncOv002022b36f0Self *)self','(PcLifeHud *)self')
            body=body.replace('(int)self','(PcLifeHud *)self').replace('32c8(self','32c8((PcLifeHud *)self')
            body=body.replace('3448(self','3448((PcLifeHud *)self').replace('gKeys[0x29]','((u16 *)&gKeys)[0x29]')
        if suffix=='36f0':
            body=body.replace('32c8(self','32c8((PcLifeHud *)self')
        body=body.replace('State *','State'+suffix+' *')
        body=re.sub(r'0x040000([0-9a-f]{2})',r'(host_io+0x\1)',body)
        body=re.sub(r'0x050003(f[ce])',r'(host_palette+0x3\1)',body)
        body=body.replace('int matrix[4];','struct Mtx22 matrix;')
        body=body.replace('(int)matrix,s,s','&matrix,s,s').replace('0f7c,matrix','0f7c,&matrix')
        body=body.replace('gSharedState+0xb88','(char *)&gSharedState+0xb88')
        body=body.replace('data_ov002_022d016c+0xcf0','(char *)&data_ov002_022cf16c+0x1000+0xcf0')
        body=body.replace("row, col, tile, x, y;", "row, col, tile, x;")
        body="\n".join(line.rstrip() for line in body.splitlines())
        bodies.append('static '+body)
    return '\n\n'.join(bodies)+'\n'

if __name__=='__main__':
    if expected()!=Path('tests/review_hud_eur.inc').read_text():
        raise ValueError('HUD reference drift')
