"""Offline EUR pointer carriers. Reject source drift, other owners and extra matches."""
from hashlib import sha256
from pathlib import Path

# EUR digests pin the local use counts, loop bounds and exact argument flow.
EUR = {
    'DramaticRescue': '32a9ce1fc199065d246ad0488441788f2845bcb0539b6bdfaa716918ea813816',
    'BeastSoulSwap': '578b67f9513de11720a82248822af0d96b3f625e01491474d2c40c859062b2ea',
    'func_ov002_022338b0': '2a3529be34d99ed1eedb072b0c8bfac0e1bdf06f7227f50cc647c5e1ac0161a8',
    'SerialSpell': '19dc10a0df58edb269e84d865c32f7839db9306e574488f9612348bccf29ba63',
    'ReturnOfTheDoomed': '1ac909bfc58d57785ccabe9fc22eec7b926933bbc8caaf6001502dd2ed1f3fe2',
    'HumanWaveTactics': 'f981f551d00e619d3b14ababbcd5862dcb218fcdf67617c9eb7a18e264a7bb14',
    'AncientGearExplosive': 'bae847e0c07d8053c7f3a88217cfdf1b751b36a5e470b7cf428b527b58f7b71c',
    'ClayCharge': 'f82dc86d52e8d4c5d0465d24511e97fa60ddcefc3abd7452f5687a307be304b7',
    'Conscription': '145903972cd62d2c1baa455b2ea335e1537095051b2009f8b27c16764d0ab9a3',
    'ElementalHeroAquaNeos': '00328d63d7a41799aa2c16ca411699a3045b0b3b7abe069feff8946ead885a84',
    'Gilasaurus': 'd7507e37bfbbaf9cfcdaa86d4818a5171f3ed5a34d471cc05094a6a1952bbb86',
    'MajorRiot': '47510d9bb1d5bdd1c4f3dc5a6441cde9a07cc1da5df92dd8fa89a52b97afc454',
    'VanitysCall': '71f2e623cf516b569fdf793ad59f5ead377a4c387e4bcc47c343195490c06d25',
    'InstantFusion': '286cadf3e305980d17b5c53ae2e8fc5412c57fde213eacb3e3e03245ea58ece7',
}
BASE = 'data_ov002_022cf16c'
SELF = 'struct Ov002Self *'
SIDE = '(unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F'
ID = '*(unsigned short *)((char *)arg0 + 0)'
EVENTS = 'data_ov002_022ce288'
FILTER = 'func_ov002_022107b4'
PICK = ('func_ov002_022592ec((int)'+FILTER+')','func_ov002_022592ec(pc_request_reference('+FILTER+'))')
RULES = {
    'SerialSpell': ('copy', ('PcTrigger *','PcTrigger *'), [
        ('*dst = *src;', 'dst->id = src->id;'),
        ('func_ov002_02257cfc(dst, src)', 'pc_resolve_effect(dst, src)'),
        ('*dst = 0x183e;', 'dst->id = 0x183e;')]),
    'func_ov002_022338b0': ('grave-copy', ('Arg *','PcTrigger *'), [
        ('func_ov002_02257cfc((struct Self02257cfc *)self, arg1)', 'pc_resolve_effect((void *)self, arg1)')]),
    'BeastSoulSwap': ('swap', ('struct Node794 *','int'), [
        ('CE288->f_5a8',EVENTS+'.result'), ('CE288->f_5ac',EVENTS+'.target'),
        ('Ov002_GetTargetSlot((struct node *)self,', 'Ov002_GetTargetSlot(self,'),
        ('func_ov002_0225764c((int)self,', 'func_ov002_0225764c(self,'),
        ('Ov002_ReturnSlotToHand((int)self,', 'Ov002_ReturnSlotToHand(self,'),
        ('(void *)'+FILTER,FILTER), PICK]),
    'DramaticRescue': ('ring', ('struct Input *','struct node *'), [
        (EVENTS+'.state',EVENTS+'.result'),
        ('Ov002_ReturnSlotsToHand((int)self,','Ov002_ReturnSlotsToHand(self,'),
        ('data_ov002_022ce720[('+EVENTS+'.index&127)]=0;',
         'LegacyEvents *events = &'+EVENTS+'; unsigned head = events->list_start & 127; events->list_ring[head] = 0;'),
        (EVENTS+'.list[('+EVENTS+'.index+'+EVENTS+'.list[('+EVENTS+'.index&127)])&127]',
         'events->list_ring[(head + events->list_ring[head]) & 127]'),
        (EVENTS+'.list[('+EVENTS+'.index&127)]++','events->list_ring[head]++'),
        ('(S021ff3bc *)self,(int)node','(S021ff3bc *)self,node != 0'),
        ('Ov002_AiPickTarget(side,self->id,(int)'+FILTER,'Ov002_AiPickTarget(side,self->id,'+FILTER), PICK]),
    'HumanWaveTactics': ('reply', ('S021ff3bc *','int'), [
        ('n = (int)func_ov002_021b004c(', 'entry = func_ov002_021b004c('),
        ('func_ov002_0227adb8(p->bit0, (void *)n,', 'func_ov002_0227adb8(p->bit0, entry,')]),
    'ReturnOfTheDoomed': ('trigger', 'PcTrigger *', [
        ('*(int *)(data_ov002_022d016c + 0xCF8)',BASE+'.phase'),
        ('((unsigned int)(*(unsigned short *)((char *)arg0 + 4) << 0x1D) >> 0x1F) != 0','arg0->flag2'),
        ('*(int *)(data_ov002_022ce288 + 0x5A8)','data_ov002_022ce288.result'),
        (SIDE,'arg0->side'),(ID,'arg0->id')]),
    'AncientGearExplosive': ('base', 'Card *', [
        ('unsigned base;', 'char *base;'),
        ('func_ov002_0225764c((int)self,', 'func_ov002_0225764c(self,'),
        ('(unsigned)'+BASE+';', BASE+';')]),
    'ClayCharge': ('discard', 'Card *', [
        ('Ov002_DestroySlots((int)card,', 'Ov002_DestroySlots(card,'),
        ('result = Ov002_DealEffectDamage(card, 1 - card->side, 0x320);',
         'result = Ov002_DealEffectDamage(card, 1 - card->side, 0x320); (void)result;')]),
    'Conscription': ('deck', SELF, [
        ('((int (*)(int))Ov002_CanSpecialSummon)', 'Ov002_CanSpecialSummon'),
        ('(int)('+BASE+' +', '('+BASE+' +')]),
    'ElementalHeroAquaNeos': ('hand', 'struct S *', [
        ('*(int *)(data_ov002_022cf178 + (idx & 1) * 0x868)', BASE+'.players[idx & 1].handCount'),
        ('(int)('+BASE+' + (idx & 1) * 0x868 + 0x120 + data_ov002_022d0e6c[0xb0 / 2] * 4)',
         '&'+BASE+'.players[idx & 1].hand[data_ov002_022d0e6c[0xb0 / 2]]')]),
    'Gilasaurus': ('grave', 'S *', [
        ('idx = (int)&'+BASE, 'void *entry = &'+BASE),
        ('func_ov002_0227adb8(side, (void *)idx,', 'func_ov002_0227adb8(side, entry,')]),
    'MajorRiot': ('index', 'struct Self *', [
        ('int i, j, mask, id, offset;', 'int i, mask, id, offset; unsigned int j;'),
        ('Ov002_ReturnSlotsToHand((int)self,','Ov002_ReturnSlotsToHand(self,')]),
    'VanitysCall': ('last', 'struct Self0223aa68 *', [
        ('func_ov002_021de598((int)self,','func_ov002_021de598(self,'),
        ('s--;','if (i > 0) --s;')]),
    'InstantFusion': ('unused', SELF, [
        ('((unsigned)(flags << 17) >> 31)', '((flags >> 14) & 1)'),
        ('func_ov002_0223be40(self, arg1)', 'func_ov002_0223be40(self)')]),
}

# 0223be40 forwards arg1 only to 0223bdb8, whose definition takes
# exactly one argument. Pin both contracts, including the native wrapper.
CHAIN = {
    '../src/overlay002/func_ov002_0223bdb8.c': '8aa2b3664e72bb64e8d1ea300ef4fdc6bd450e242eef5d56ada3354325b1fd40',
    '../src/overlay002/func_ov002_0223be40.c': 'eed0f9ab32f2a4ee3a651a01d18f83a71c7976104a5f65a75af5bf9398580388',
    'pc/activate/func_ov002_0223bdb8.c': '06048090a5a8c6158ec69b7c2c774a7fe727c6bca4ff264c8ad3821fd7256177',
    'pc/resolve/func_ov002_0223be40.c': '792eaa5dd0a770175f37d21c74019a1d9c66841c18fea1c06bcbbb0b092229c6',
}

def check_chain():
    for path, digest in CHAIN.items():
        if sha256(Path(path).read_bytes()).hexdigest()!=digest:
            raise ValueError(path)

def candidate(name, body, params, legacy):
    key = name.removeprefix('Ov002_Resolve')
    if (name != 'func_ov002_022338b0' and not name.startswith('Ov002_Resolve')) or EUR.get(key) != sha256(legacy.encode()).hexdigest():
        return body, 'original'
    if key=='InstantFusion':
        check_chain()
    label, owner, edits = RULES[key]
    expected = owner if isinstance(owner,tuple) else (owner,)
    counts = {SIDE:5,ID:3} if key=='ReturnOfTheDoomed' else {}
    if key=='BeastSoulSwap': counts = {'CE288->f_5ac':3}
    if not params or tuple(t for t,_ in params)!=expected or any(
            body.count(old)!=counts.get(old,1) for old,_ in edits):
        return body, 'original'
    for old,new in edits:
        body = body.replace(old,new)
    return body,'resolver-view-'+label

if __name__ == '__main__':
    # Shift as a 32-bit unsigned word before indexing the selected side.
    for flags in range(65536):
        assert ((flags << 17) & 0xffffffff) >> 31 == (flags >> 14) & 1
    # In the descending loop the pointer is dead after visiting zero.
    for start in range(0, 257):
        index = start-1
        for i in reversed(range(start)):
            assert i == index
            if i>0:
                index-=1
        assert index==(0 if start else -1)
    assert RULES.keys()==EUR.keys()
    for key,(label, owner, edits) in RULES.items():
        name = key if key.startswith('func_') else 'Ov002_Resolve'+key
        source = Path('../src/overlay002', name+'.c').read_text()
        params = [(t,'x') for t in (owner if isinstance(owner,tuple) else (owner,))]
        body = ' '.join([old for old,_ in edits]+([SIDE]*4+[ID]*2 if key=='ReturnOfTheDoomed' else []))
        if key=='BeastSoulSwap': body += ' CE288->f_5ac CE288->f_5ac'
        assert candidate(name,body,params,source)[1]=='resolver-view-'+label
        for bad in [body+body,body[1:]]:
            assert candidate(name,bad,params,source)[1]=='original'
        assert candidate(name,body,[('int','x')],source)[1]=='original'
        assert candidate(name,body,params,source+' changed')[1]=='original'
    print(len(EUR),'resolver views,',4*len(EUR),'negative controls')
