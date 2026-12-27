"""Compose approved provider contracts with bounded EUR counts (audit only)."""
import re
import review_dispatch
import review_providers

def bounded(body,guarded):
    if 'char buf[256];' not in body or body.count('func_ov002_0229cf10(')!=1:
        return body
    state='data_ov002_022ce288.remaining'
    check='if ('+state+' <= 0) return 0;'
    empty='if (Ov002_CountFittingSlots(self) == 0) return 0;'
    line='func_ov002_0229cf10(buf, (const char *)0x119, '+state+');'
    if (check+'\n  '+empty+'\n  '+line) in body:
        return body.replace(line,'pc_request_number(buf,DialogText_Get(0x119),'+state+');')
    marker='func_ov002_0229cf10(buf,(const char *)fmt,phase-6);'
    if guarded and marker in body and 'int fmt = 0x37;' in body:
        writes=re.findall(r'\bfmt\s*=\s*(0x[0-9a-f]+);',body)
        phases=re.findall(r'\bphase\s*=\s*([^;]+);',body)
        values={'0x2a','8','9','0xb','(value>=32 ? 32 : value)+0x27',
                '(self->amount>=32 ? 32 : self->amount)+6'}
        if (len(writes)+1==len(re.findall(r'\bfmt\b',body)) and
                {int(x,16) for x in writes}=={0x37,0x11d,0x5a,0x4e,0x4c,0x116}
                and set(phases)==values and 'value=Ov002_CountFreeMonsterZones(self->player)>4 ? 4 : Ov002_CountFreeMonsterZones(self->player);' in body):
            return body.replace(marker,'pc_request_number(buf,DialogText_Get(fmt),phase-6);')
    return body

def rewrite(name,body,legacy,src,domains,contracts,pointer):
    body,guard=review_dispatch.rewrite(name,body,legacy,src,domains,contracts)
    new=bounded(body,guard.startswith('dispatch-choose') and 'unsigned amount:2;' in legacy)
    new,provider=review_providers.rewrite(new,*contracts)
    if new!=body and ('func_ov002_0229cf10(' in body and 'pc_request_number(' in new):
        return new,'combined-count+'+'+'.join(r for r in (pointer,guard,provider) if r!='original')
    if pointer!='original' and provider!='original' and guard=='original':
        return new,'combined-pointer+'+pointer+'+'+provider
    return body,'original'

if __name__=='__main__':
    from pathlib import Path
    def read(fn):
        source=Path('../src/overlay002/func_ov002_'+fn+'.c').read_text()
        return source[source.index('{', source.index('\nint func_ov002_'+fn+'(')):]
    remaining=read('0221e2a4')
    phase=read('022414ec')
    for s,guard in [(remaining,False),(phase,True)]:
        assert 'pc_request_number(' in bounded(s,guard)
        for bad in [s.replace('buf[256]','buf[128]'),s.replace('func_ov002_0229cf10','another')]:
            assert bounded(bad,guard)==bad
    assert bounded(phase,False)==phase
    for bad in [phase.replace('0x11d','0x20000'),phase.replace('phase=8','phase=1'),
                phase.replace('phase-6);','phase-8);'),remaining.replace('<= 0','< 0')]:
        assert bounded(bad,True)==bad
    print('two guarded counts and nine rejected input variants')
