"""EUR 021ae430: typed text, bounded decimal or a low dialog ID."""
from pathlib import Path
import re


def ids():
    source=Path('../src/overlay002/func_ov002_021f4260.c').read_text()
    results=re.findall(r'\breturn\s+([^;]+);',source)
    assert results and all(re.fullmatch('0x[0-9a-f]+',v) and 0<int(v,16)<0x20000 for v in results)
    cards=re.findall(r'case (0x\w+):',source)
    probe=Path('tests/review_providers.c').read_text().split('static const int cards[]={')[1].split('};')[0]
    assert len(cards)==36 and re.findall(r'0x\w+',probe)==cards
    assert max(map(int,re.findall(r'case (\d+):',source)))<=6


def rewrite(body,contract):
    if 'func_ov002_021ae430(' not in body:
        return body,'original'
    numeric='func_ov002_0229cf10(buf, (const char *)0x130, data_ov002_022d0e6c.value);'
    decimal=('char buf[0x100];' in body and numeric in body and
             body.split(numeric)[1].lstrip().startswith('func_ov002_021ae430(self->bit, buf);'))
    def lower(m):
        player,value=m.groups()
        value=re.sub(r'^\(const char \*\)','',value.strip())
        if re.fullmatch(r'func_ov002_021f4260\((?:b, c|p->value,\s*data_ov002_022cf16c\.replyValues\[0\]|'
                        r'p->value, \*\(u16 \*\)\(\(char \*\)data_ov002_022d0e6c \+ 0xb0\))\)',value):
            value='DialogText_Get('+value+')'
        elif value not in ('Card_GetName(c)','Card_GetName(data_ov002_022cf16c.replyValues[0])',
                            'Card_GetAttributeName(data_ov002_022cf16c.replyValues[1])'):
            if not (decimal and value=='buf' and player=='self->bit'):
                return m[0]
        return 'pc_request_name('+player+', '+value+');'
    new=re.sub(r'\bfunc_ov002_021ae430\((a|self->(?:side|bit|f2\.bit0)|p->player),([^;{}]+)\);',lower,body)
    if new==body or 'func_ov002_021ae430(' in new:
        return body,'original'
    if decimal:
        new=new.replace(numeric,'pc_request_number(buf, DialogText_Get(0x130), data_ov002_022d0e6c.value);')
    if len(re.findall(r'\bslot\b',new))==1:
        new=new.replace('struct Slot *slot;','')
    return new,'prompt-name-'+contract


if __name__=='__main__':
    ids()
    for expr in ('Card_GetName(c)','func_ov002_021f4260(b, c)'):
        body='func_ov002_021ae430(a, '+expr+');'
        assert rewrite(body,'original')[1]!='original'
        for bad in [body.replace('a,','i++,',1),body.replace('c)','c++)'),body.replace(expr,'buf'),
                    body.replace(expr,'0x20000'),body.replace(expr,'(int)'+expr)]:
            assert rewrite(bad,'original')[1]=='original'
    print('36 EUR cases and 10 negative controls')
