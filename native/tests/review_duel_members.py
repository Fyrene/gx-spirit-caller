"""Audit only. Typed substitutions for EUR board and movement records."""
from hashlib import sha256

EUR = {
    'Ov002_AiUsesBeastSoulSwap': 'd75f40f066f00a5d1c79e26c78552b07388739cdc0afe5cf370435c269d22c49',
    'Ov002_AiUsesSpiritualEarthArtKurogane': '609856b36a84cbbf8a8eca1f8b6ec325806791187676060cf0985edcfee6b651',
    'Ov002_MoveSlotsByEffect': '9f624b34b35038ad85b9370f1c00c415e17f8e2aeb8c4ade9812ec2254c8fd66',
    'Ov002_ResolveAncientGearFist': '3e485e5074790de91e590b60f330daf3630a2f5af5d01889af16aba501dbf247',
    'func_ov002_021b229c': '49ffdf4f15c9f3a464125f4645c0b875734edea1e5e48f1e4b0c8e25c134f7d2',
    'func_ov002_021b3e5c': '24129ef3a2413a5a29a23485e8a31184028819ff58cc4ea1779296db7dee3353',
    'func_ov002_021b3e94': '067009136e64f4ca4bd09c0f133bbe954a14374833e847ff4b57e442a6974665',
    'func_ov002_0228dda8': 'e975fe440a3157f7164e39fd2e193c7e7bcab2daac9e44c4220dabe66ff8868d',
    'func_ov002_022862cc': '527a1c9f6e1438f27fc756879aac384f7bd8bfc180da49ca8177f90cbb110025',
    'func_ov002_0228dde0': '10357c482f0309dd756a6615ab885545dfab2cd4cdde2ab83516550990d970d6',
    'func_ov002_021de940': '30a1498b11cef840adc2b47a2893fc65875ab7756ac05f62a520a9cb3ce6bbc9',
    'func_ov002_021dea48': 'c0630b3183d1edf7cd7483edc5e214d553b889fe7f7431283401e2fa2946d1cf',
    'func_ov002_021de5d4': '986df44f7debc621f7c543c319b63839deb65ef48ba1402830fbcc0adfa59b5b',
}

INT = 'int'
SLOT = 'data_ov002_022cf16c.players[player & 1].slots[slot]'
CHAIN = '*(u16 *)(data_ov002_022cf1a6 + (player & 1) * 0x868 + slot * 20)'
REQ = [('Req r = {0};','Card021c1e44 r = {0};',1),
       ('r.a = id;', 'r.f0 = id;',1), ('r.flag = ', 'r.flag0 = ',1),
       ('1 << (slot + player * 16)', '1u << (slot + player * 16)',1)]
RULES = {
    'Ov002_AiUsesBeastSoulSwap': ('side', ['PcAiCard *']*2, [('obj->player','obj->side',5)]),
    'Ov002_AiUsesSpiritualEarthArtKurogane': ('side', ['PcAiCard *']*2,
        [('((unsigned int)(*(unsigned short *)(player + 2) << 31)) >> 31','player->side',2)]),
    'Ov002_ResolveAncientGearFist': ('slot', ['struct Ov002Self *'],
        [('(unsigned int)(raw << 26) >> 27','(raw >> 1) & 31u',1)]),
    'Ov002_MoveSlotsByEffect': ('move', ['Card021c1e44 *','u32',INT,INT],
        [('Ov002_FilterMovableSlots((int)arg,','Ov002_FilterMovableSlots(arg,',1),
         ('arg->value','arg->f0',3), ('arg->side','arg->flag0',2), ('arg->flip','arg->flag14',1)]),
    '021b229c': ('copy', ['const Ov002CardWord *'],
        [('input->bit','input->player',2),
         ('who==((u32)n->value','(u32)who==((u32)n->value',1),
         ('current==((u32)n->value','(u32)current==((u32)n->value',1)]),
    '021b3e5c': ('chain', [INT]*4, [(CHAIN,SLOT+'.chain',1)]),
    '021b3e94': ('chain', [INT]*4, [(CHAIN,SLOT+'.chain',1)]),
    '021de940': ('request', [INT]*3+['u16'], REQ),
    '021dea48': ('request', [INT]*3+['u16'], REQ),
    '021de5d4': ('request', [INT]*3,
        [('struct Q q;', 'Card021c1e44 q = {0};',1),
         ('int mask = 1 <<', 'u32 mask = 1u <<',1),
         ('Q_init(&q, player);','q.flag0 = player;',1)]),
    '022862cc': ('stats', [INT]*4+['u16 *',INT],
        [('struct Buf62cc buf;', 'Ov002CardStats buf;',1),
         ('buf.x','buf.attack',2), ('buf.y','buf.defense',2)]),
    '0228dde0': ('stats', [INT]*2,
        [('int buf[11];','Ov002CardStats buf;',1), ('slot, buf);','slot, &buf);',1),
         ('buf[6]', 'buf.defense',1), ('buf[5]', 'buf.attack',1)]),
    '0228dda8': ('slot', [INT]*2,
        [('char *base = data_ov002_022cf16c + (player & 1) * 0x868;', '',1),
         ('struct Ov002Slot *s = (struct Ov002Slot *)(base + slot * 20 + 48);',
          'const Ov002Slot *s = &'+SLOT+';',1), ('s->id','s->card.id',1)]),
}


def candidate(name, body, params, legacy):
    if name not in EUR or sha256(legacy.encode()).hexdigest()!=EUR[name]:
        return body, 'original'
    family, types, edits = RULES[name.removeprefix('func_ov002_')]
    if [t for t,_ in params]!=types:
        return body, 'original'
    if any(body.count(old)!=n for old,_,n in edits):
        return body, 'original'
    for old,new,_ in edits:
        body=body.replace(old,new)
    return body,'duel-member-'+family


if __name__ == '__main__':
    from pathlib import Path
    assert len(EUR)==len(RULES)
    for name in EUR:
        source=Path('../src/overlay002',name+'.c').read_text()
        family,types,edits=RULES[name.removeprefix('func_ov002_')]
        body=' '.join((old+' ')*n for old,_,n in edits)
        params=[(t,'x') for t in types]
        assert candidate(name,body,params,source)[1]=='duel-member-'+family
        for bad in [body+body,body[1:]]:
            assert candidate(name,bad,params,source)[1]=='original'
        assert candidate(name,body,params[:-1],source)[1]=='original'
        assert candidate(name,body,params,source+' changed')[1]=='original'
    print(len(EUR),'duel member contracts,',4*len(EUR),'negative controls')
