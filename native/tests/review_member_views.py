"""Audit only. Map reviewed EUR members to typed views, never source game code."""
from hashlib import sha256

# Refuse changed declarations, bit widths or bodies until reviewed again.
EUR = {
    '021afb64': 'f5247827e87a90df0c4b54b65862484caf4404bfdd64272a82164c4ff16386a1',
    '02293418': '64843756518667d27edff02f5f05da6237f0818fce4e418231589ea1019685d7',
    '0229f354': '330ae85a79714146d22b357460a26c9875310af1b2a5e4758a2091f5fb118c11',
    '022a8668': 'd2e37a8e3d00b92dac5e053f931437fb25927454bed1db2e6c7896f54b736d6f',
    '022b3434': 'bc4810d84576c307deafcb967c9ffbe0c30dbd25aba59437e81b5d8692c9d295',
    '022b52c4': '69870da5b7650134a1b824458e6733cd8fa28b5c7e60be067df24a60ed737080',
    '022b8424': '51f868cf313bc511305c224404cf1f7fd7cb6e1de2da019e9dce27c1b55e7795',
    '02291810': '5ecf7d8230e5d3da68add55e4daa2084b6258840a74bb84aabe50c470aef6008',
}

# Preconditions refer to the current EUR module, declaration and parameter names
# after review_objects.adapt. See review_member_views.c for native layout checks.
RULES = {
    '021afb64': ('list', [('int', 'index')],
                 [('*(void **)(data_ov002_022cdc78 + 0x8) = index;',
                   'data_ov002_022cdc78.index = index;')]),
    '02293418': ('list', [('struct Ov002Self *', 'self')],
                 [('*(int *)((char *)data_ov002_022cdc78 + 8)', 'data_ov002_022cdc78.index')]),
    '02291810': ('trigger', [('PcAiCard *', 'self'), ('PcAiCard *', 'other')],
                 [('self->f2.bit0', 'self->side')]),
    '0229f354': ('center', [('PcMenuPoint *', 'out'), ('PcMenuButton *', 'self')],
                 [('struct Pair0229f354 tmp;', 'PcMenuPoint tmp;'),
                  ('self->f_c ', 'self->x '), ('self->f_10 ', 'self->y ')]),
    '022a8668': ('field', [('PcFieldMenu *', 'menu'), ('int', 'a'), ('int', 'b')],
                 [('menu->state = 4;', 'menu->phase = 4;')]),
    '022b3434': ('hud', [('PcLifeHud *', 'hud'), ('int', 'unused')],
                 [('hud->unk4 ', 'hud->visible '), ('hud->unkc ', 'hud->first ')]),
    '022b52c4': ('focus', [('PcCardFocus *', 'focus')],
                 [('*focus = 0;', 'focus->script = NULL;')]),
    '022b8424': ('message', [('BoardMessage *', 'owner'), ('int', 'id')],
                 [('*(int *)(owner + 0xc5c) = id;', 'owner->card_id = id;')]),
}


def candidate(name, body, params, legacy):
    if EUR.get(name[-8:]) != sha256(legacy.encode()).hexdigest():
        return body, 'original'
    return rewrite(name, body, params)


def rewrite(name, body, params):
    address = name.removeprefix('func_ov002_')
    if name != 'func_ov002_' + address or address not in RULES:
        return body, 'original'
    family, expected, edits = RULES[address]
    if params != expected or any(body.count(old) != 1 for old, _ in edits):
        return body, 'original'
    for old, new in edits:
        body = body.replace(old, new)
    return body, 'member-view-' + family


if __name__ == '__main__':
    for address, (_, params, edits) in RULES.items():
        name = 'func_ov002_' + address
        example = ' '.join(x for x, _ in edits)
        assert candidate(name, example, params, 'changed')[1] == 'original'
        assert rewrite(name, example, params)[0] == ' '.join(y for _, y in edits)
        assert rewrite(name, example, params[:-1])[1] == 'original'
        assert rewrite(name, example + example, params)[1] == 'original'
        assert rewrite(name, example[1:], params)[1] == 'original'
        assert rewrite('other_' + address, example, params)[1] == 'original'
    print(len(RULES), 'member contracts and 40 rejection controls')
