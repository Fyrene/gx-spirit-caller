"""Offline EUR pointer carriers. Reject source drift, other owners and extra matches."""
from hashlib import sha256
from pathlib import Path

# EUR digests pin the local use counts, loop bounds and exact argument flow.
EUR = {
    'func_ov002_02247b6c': 'e525c2f039ce94f1089e184f56a8933eb828c5486ce94053c3454ea15dac7fef',
    'func_ov002_0226c708': 'b3b67f55298c72b5ebf78859f5f4a313738b739ce97136e46c3607c3b89f68a9',
    'func_ov002_0226c368': '1c2083b4cde03669be03ee89b2d28904ff2a6fefd4f742630a4066f6dfb9487f',
    'func_ov002_02275c28': 'a1636662c5367a6761c7282b024bfbc126f4a94b1f5d11bef084d069007984d0',
    'func_ov002_0226bfa8': '8cc25196cbe13f46b378f77c513bdf15a1fe862b7b7d6770a65cabc764606546',
    'func_ov002_02288aa0': '672163ee6dba8a6c2b2a8e5f3b9dda27411552359a57344f909b4584336c0ff5',
    'func_ov002_0226bbb8': '4bbaf662725d509aae5dc6f82ef5888e8586dd97894945a1bc031c224c6be1fc',
    'func_ov002_0226b73c': '8c8682035e0c16ca779f0bc88304e59032f6c7d650ac557a70fe892fc90a2cf8',
    'func_ov002_021f781c': '2e970fce5747303fa97c8126badf6c6ecb5787e53ffad5c94c187042dbd0b4f5',
    'func_ov002_0223e21c': '87834165254c6ada964dbffdb9dc4ba5c7a00853f5be2a85f72c2568e76d03e2',
    'func_ov002_022651c4': '2912fbda87ffd2543813fd91c6489ae9c9281ff9dc931c81c1bf00a0ddd3c3bd',
    'func_ov002_021efd38': 'd97bfaeb061b0d27ab2f25d63940009fc02ac9d70ba8b39084599189fbcf7a4d',
    'func_ov002_02270184': '5e418e7eaa178344040a8fb6004d68ba5fb7b285c213c1c68d1562d60926689f',
    'Ov002_AiPickTarget': 'e0060004fff3ed8d5a78fd3376b92692dc8b39b58dd3a6ecffe423767e0d0cc2',
    'Ov002_ChooseAttackTarget': '93f7d3692cfaac4d801ef24cc2e038f139ffe8ea81c4f544368b95f2544a1ba8',
    'Ov002_PayMonsterAttackCost': 'b054fc3321ba11c514bbd92add3d6946c08314d7e892cf71d3c6dc71e0a834ac',
    'Ov002_CommandCardActivation': 'c2f4018ba17cb5dd986301a7084575ab03f7f6acd862ea9bd5b06c734ac83968',
    'Ov002_OpenCardList': '2872cc8d7ae7a70ad623b71716daf51071c8153f0a991a06068e9e10e9efc3b4',
    'func_ov002_0228c9bc': '95aaa7867bbc4d2c8825418783c712f0420718ead9b4597b64229d9e7db40bc0',
    'func_ov002_022561e0':'355955a5269f67f982eaeba9048b615a0f1c2994905dd4385d3599ab94ffb1a1',
    'func_ov002_0223bcb4':'b2ed435d76fbe6ea643bea6949b698a7b438bdf858969b8075faa58938d73d22',
    'func_ov002_0223fdb4':'43648a1ce618e57111be8001310e52379e494ba1a75024bc27bb897f0487ea6f',
    'func_ov002_0224215c':'c7035ed49daec25c583eed53d78c802c1b2fd2c4b8abce7b675c2b14920e42a5',
    'func_ov002_021bd45c':'804830f735b80faad1afca9ab405a0b36eed8bacc4d5bec08160e2f512ec00f4',
    'func_ov002_0227b9b8':'22e953bd83effa75ba695d637bc51d5266a4d5d8ed0d80b27cae7ce8c334be2e',
    'func_ov002_0228c460':'4f512175fea18cf1c3051ada31e0611a66a88255058b3a4e19c1d2615f8f60df',
    'func_ov002_022864d0':'966ebc5a1becafcaf0901a49b11cb26208f4ae3faec26e841dd69029f7b081e3',
    'func_ov002_02286110':'00fd2e2cbade20c28044aca94b135b11560a37da65bd28773c4b6169568c85c7',
    'func_ov002_02216004':'7f419b245efa14684897b7b4606452cfb87797e3ddafee1f3fd6aac075b2c6a8',
    'func_ov002_02285e28':'f55dc6732b7617dff3ca6a6bb265df57712e7a7671f2b46062fbb9bbaa0964c2',
    'func_ov002_022115cc':'63e50c3a0ca77f053c7b3d1112f4b597752f7e4e60d49e96498678b58242a0d7',
    'func_ov002_0221365c':'5dea13c2b0426d1b90b566aaec28c5966639690b7c647a941b2ecc90397d44e2',
    'func_ov002_0221eda8':'837391e7cce1a16b3acd081365c7156020d6b82071c9fe25c8624f6045b157ab',
    'func_ov002_02222cac':'06371fb3506c9671cf8a56d9946062e84217dba544236ee35d003309580c730b',
    'func_ov002_0223f684':'ef52f4b3366a85eaf90a19b93c69ef55ccde490ebe9b8b1e370dafa81c9bb2a2',
    'func_ov002_022321e0':'27003a37b8ad2b97f1025d9a2813d9f979014d5175db65446988555ac1502447',
    'func_ov002_0223be40':'eed0f9ab32f2a4ee3a651a01d18f83a71c7976104a5f65a75af5bf9398580388',
    'func_ov002_0223cb40':'44b05dbdc516a9d13318327fcefec54217bc838fa94b1530d74c4d12f6404c25',
    'func_ov002_0223d1ec':'bddb5271732c7c275917cf770c612c2f1992bdd9b5d5674a91d97b4b792cda97',
    'func_ov002_022427ec':'af181c87b7d542288dcaf37c73640d4c83eb4ba8cffee8037c26d40b04507677',
    'func_ov002_0226d00c':'f24bb7876292214162ef8adedb7f0c30821018acd3f537fd19fccd75e4e900d2',
    'Ov002_AiUsesObeliskTheTormentor':'8bc5604827612bd1ff15be1ec09a5bb360d60e410621e1be291a6bd26e03497b',
    'Ov002_AiUsesShiftingShadows':'aff2d061c8dfb762873df0a2a7e6926d917b09f040a72e4d52fbc70b10a70038',
    'func_ov002_02281760':'3747e0c25b67ee99d2cf2cca2556aa02fdad198a2cc317d2e4b29763d6acbe94',
    'func_ov002_0228c3d4':'0a09ddbcc7843edf52c00d569ad3a1d0ffd12e6738b0f8323784594501579659',
    'func_ov002_022796ec': 'bcf009f214692236363757bb7bd9017c71bb310fd82c15723ba2742e135da360',
    'func_ov002_0223f5b4': 'd28314bf234a725b525e6e4c121c212e8b2e21ea879ef67649fae1e971ba3925',
    'func_ov002_02221ab8': '7e27060f2c8821039d0b5184ddaa00f89362a2eebd3c5efafa71d554e973387c',
    'func_ov002_021cfda8': 'd398d715e0a5d3cfa33ea6e172e2046c0a9a96c4e2e7fdd9d31d5e925ee4d415',
    'func_ov002_021c3d84': '32b2deb240a71079c72aaa7b4ae0b2d57e973b3308597db726b81e04f44d11cb',
    'func_ov002_02273d74': '50533373889a286b4a86fec9b611828c4414f85fcda5900abd5ba4f04e5a530c',
    'func_ov002_02273ca4': '95b4358db893c2183ff1d3b6b31475912872ec1e74d34ec0d1254679eedc9d9f',
    'func_ov002_022737dc': 'a60387c6c4f37a9491cdc3c1c201b83236b88c7d6850c3b356dad69004d232fe',
    'func_ov002_0227309c': '1e879d275db9874b49d5cf386a4339a148fd779bbe2bdff683a11763510cc4d8',
    'func_ov002_02272e84': '03c53f3198053bd8e15e9c27beff23bcab5ac697fcd0ace67ff7410753806574',
    'func_ov002_0227548c': 'ddbe6826d51decd6a2ae365beff94606213e6673dd0a03976225e228f5f56c61',
    'func_ov002_0226d9e4': '1af6251e9f1bdb9cd714197d8f9715806dcfbab2e9de12fc030cd1637cf17b61',
    'func_ov002_022663cc': '21c5f48d25b2b0b74ea6473def52b512ad6961a3c3ed7fbdb889aa6a38db63bf',
    'func_ov002_021f2ca8': '154362295d7747b39a15ee8fc8616f9df77a9122aeb380094edfa3c8dfc99be0',
    'Ov002_CommandShowSummon': '0d5dbd5b01cf37fcf23110cdcec1b59df6f4507c0d2d6577507244e4e8b0e460',
    'Ov002_AiRepliesWithTheFluteOfSummoningKuriboh': '758a2e8d3fa0a2453cdca9dd0fb8f558ec56559486e227b1c8d086d94e036c9d',
    'Ov002_AiChooseAttackTarget': '75ee3a5996423ec1a74034586313faa9d14ff002f8deb4b03e48bfb09fd40bc2',
    'func_ov002_022930ec': '796f45b59a46ff73195c16a831998b3b23bf6e0b8be670bca134abc7d42dff01',
    'func_ov002_02281a74': '2c975a3ca7f6f26bdb900b1d257fbccd7724ada1ce29fda300bc0d47ec7d13cf',
    'func_ov002_0226a488': '8c2b2342da17f2b4452422052889410cbfdb8b4528fabc97b6b67f41dda7d2b2',
    'func_ov002_02256150': 'b608e88adb0a6e5f9ae15231d81b12abadf45ede7946cbddff224d639adf84ce',
    'func_ov002_0220e254': 'c634ddcf597a9a41370912fadebf674f4931618dd14a130ff2815c2e5a192243',
    'func_ov002_0220472c': '14bed259a3d75dae005a614aa31aea3d09f922302a60317059a146accd537ed3',
    'func_ov002_021fbf30': '13756a146439705b6dee64f3ec7b522d219096afe60bb3c1f67036f7a664bfe7',
    'Ov002_ChooseAttacker': 'f55116f85f452f9cb26b9732f1e5616a7b7d86b6ef44c5f49b097fa6cd8f114d',
    'Ov002_CanActivateToonDefense': '5cc3a22f24c1dff449be293437d0feb7a1eeb013d8fc0dc66844be1067a47848',
    'Ov002_AiUsesMonsterReborn': '059d3c6f9ebc6096c198c815876109828f141be417a87bf0c9a3c0a70783b279',
    'Ov002_AiUsesCostDown': '52067177439721904972eee90d202184d9d6b7ae39cd5d5b6168d810967d23d2',
    'Ov002_StartPhantasmalMartyrs': '80b4be5ff5b613243769fd5cd55b4ca53678a51149bb0ec661b95b84c88be59e',
    'func_ov002_021f1e94': '799b6242a95cc07f53cca7fa32a955603d4defa9047d0b2ba58a757443603797',
    'func_ov002_021ea2b4': '90ad4c58be9d5ce2f625b2169c8adb71bd643b9939c0e6991c2563afbe894dd7',
    'func_ov002_021d8010': 'f04c67a9cf17ba6d678625603975bad31e69a81fc1280ecff42df0fe5ea05f18',
    'func_ov002_02234650': '92cfb7d2611becf7196a537ee50a92b4019546769d90b568e3a8408fb63134e3',
    'func_ov002_021f96d8': '3d42ef052e1871134ce9ac2f416ec42c2990e4c3d86c60bdb468d723091cd37a',
    'func_ov002_02244064': 'd5a1b0442b30ae0767d393331d10a3b6997991e100d9ec71a4caaf670087c0df',
    'func_ov002_0222d230': '79242ef90bfef14b75e32650428558325899a2695a06a2c97bd53ab0f2f07d7f',
    'func_ov002_0220e77c': 'b9d46933f0a335d3d8382ee5532d12d3cf9d6d235632e34be4db98627d002138',
    'func_ov002_02230ff4': '5655ca2282ea797433da6b8b48bb4d190a5fb3f9ba40680aa370c4de9f993df4',
    'func_ov002_0220b7ac': 'f076c1df85e42fb735048a829defeab6d1d8e5e8e706a1d7cb4d0e3cb399c8ce',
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
def reference(fn):
    return '(int)'+fn, 'pc_request_reference('+fn+')'

def prompt(buf):
    player='data_ov002_022cd300.player,'
    return 'func_ov002_021ae400('+player+'(int)'+buf+')', 'pc_request_text('+player+buf+')'

QUEUE = 'data_ov002_022ce950.'
LIFE='*(int *)(data_ov002_022cf16c + (player & 1) * 0x868)'
COUNTER='*(int *)(data_ov002_022cf1a8 + (a & 1) * 0x868 + slot * 0x14)'
COUNTS = {
    'func_ov002_0226c368': {'STATE':7,'H(a6)':3,'H(b2)':2,'H(b4)':2},
    'func_ov002_0226b73c': {'(unsigned int)side':4},
    'func_ov002_021f781c': {'COUNT(data_ov002_022cf16c,self->side)':4,
        'COUNT(data_ov002_022cf17c,1-self->side)':4, 'COUNT(data_ov002_022cf17c,self->side)':2,
        'Ov002_CountFittingSlotsOf((int)self,':4},
    'func_ov002_0223e21c': {'message = (int)buf;\n        break;':9},
    'Ov002_ChooseAttackTarget':{'(int)Ov002_FilterAttackTarget':2},
    'Ov002_CommandCardActivation':{'.f810':4,'index != data_ov002_022cf16c':2},
    'func_ov002_0224215c':{'(int)self,':4,'(int)func_ov002_022420ec':2},
    'func_ov002_0223fdb4':{'(int)func_ov002_0223fd74':2},
    'func_ov002_0223bcb4':{'arg0':3,'*(int *)(data_ov002_022ce288 + 0x69C)':2,
        '*(int *)(data_ov002_022ce288 + 0x6A4)':3,'*(int *)(data_ov002_022ce288 + 0x6A8)':2},
    'func_ov002_0227b9b8':{LIFE:3},
    'func_ov002_02286110':{COUNTER:3,'out[6]':2},
    'func_ov002_022864d0':{'stats[5]':4,'stats[6]':4},
    'func_ov002_022115cc':{'func_ov002_0225764c((int)self,':2},
    'func_ov002_0221365c':{'func_ov002_021e8b34':3},
    'ReturnOfTheDoomed': {SIDE:5,ID:3},
    'BeastSoulSwap': {'CE288->f_5ac':3},
    'func_ov002_022737dc': {'(int)func_ov002_022713a8':2},
    'func_ov002_02273d74': {'func_ov002_0229cf10(out,tmp,amount)':2},
    'func_ov002_021c3d84': {'(int *)pick':2,'(int *)last':2},
    'func_ov002_021cfda8': {QUEUE+'f80c':3,QUEUE+'f810':2},
    'func_ov002_0223f5b4': {EVENTS+'.step':3},
    'func_ov002_022796ec': {'data_ov002_022cd318.phase':2},
}
def number_prompt(buf, key, value, side, gap=' '):
    return [(f'func_ov002_0229cf10({buf},{gap}(const char *){key},{gap}{value})',
             f'pc_request_number({buf}, DialogText_Get({key}), {value})'),
            (f'func_ov002_021ae400({side},{gap}(int){buf})',
             'pc_request_text(self->f2 & 1u, buf)' if side=='(unsigned)(self->f2 << 31) >> 31'
             else f'pc_request_text({side}, {buf})')]

RULES = {
    'func_ov002_02247b6c': ('ritual-trigger', 'struct PcTrigger *', [
        ('Card *slots;', 'Request *self = (void *)trigger; Card *slots;'),
        reference('func_ov002_022476e8'), reference('func_ov002_022477a0'),
        ('func_ov002_021dec10((int)self, bits)', 'func_ov002_021dec10(trigger, bits)')]),
    'func_ov002_0226c708': ('hand-slot-filter', ('int','int','int'), [
        ('data_ov002_022d016c.cur', BASE+'.requestPlayer'),
        ('side = (a & 1) * 0x868;', 'side = a & 1;'),
        ('int off;', ''), ('off = idx * 0x14;', ''),
        ('char *row;', 'const Ov002Player *row;'),
        ('row = data_ov002_022cf16c + side;', 'row = &'+BASE+'.players[side];'),
        ('((Slot *)(row + 0x30 + off))->id', 'row->slots[idx].card.id'),
        ('*(u16 *)(data_ov002_022cf1a4 + side + off)', 'row->slots[idx].active')]),
    'func_ov002_0226c368': ('tribute-request', ('int','int','int'), [
        ('c=(u8)c;', '(void)b; c=(u8)c;'),
        ('STATE',BASE+'.requestState'), ('H(a6)',BASE+'.requestValues[3]'),
        ('H(b0)',BASE+'.replyValues[0]'), ('H(b2)',BASE+'.replyValues[1]'),
        ('H(b4)',BASE+'.replyValues[2]'), ('data_ov002_022d0f1c[x+1]',BASE+'.replyValues[x+1]'),
        reference('func_ov002_0226c2b8'), ('int x=A;', 'int x='+BASE+'.selectedPlayer;'),
        ('int y=B+C;', 'int y='+BASE+'.selectedArea+'+BASE+'.selectedIndex;'),
        ('data_ov002_022d016c.a',BASE+'.selectedPlayer'),
        ('data_ov002_022d016c.b',BASE+'.selectedArea'),
        ('data_ov002_022d016c.c',BASE+'.selectedIndex'),
        ('struct Slot *s=(struct Slot *)(data_ov002_022cf16c+(x&1)*0x868+0x30+y*20)',
         'const Ov002CardWord *s=&'+BASE+'.players[x&1].slots[y].card'),
        ('s->flag+(s->value<<1)','s->player+(s->index<<1)')]),
    'func_ov002_0226bfa8': ('hand-name', ('int','int'), [
        ('Ov002_FormatText(buffer, 0x60,','pc_expand_text(buffer, DialogText_Get(0x60), "%s",'),
        ('func_ov002_021ae400(side, (int)buffer)','pc_request_text(side, buffer)'),
        ('Ov002_AiPickTarget(side, id, (int)func_ov002_0226be44)','Ov002_AiPickTarget(side, id, func_ov002_0226be44)'),
        ('func_ov002_022592ec((int)func_ov002_0226be44)','func_ov002_022592ec(pc_request_reference(func_ov002_0226be44))')]),
    'func_ov002_02275c28': ('multi-slot', (), [
        reference('func_ov002_02275ab4'), ('case 2:', '/* fall through */\n case 2:'),
        ('struct Card card','Card021c1e44 card'), ('card.player','card.flag0'),
        ('int mask = 0','u32 mask = 0'), ('mask |= 1 <<','mask |= 1u <<'),
        ('Ov002_SendSlotsToGrave((int)&card, mask)','Ov002_MoveSlotsByEffect(&card, mask, 14, 0)')]),
    'func_ov002_02288aa0': ('reply-hand', ('struct Self *','struct Self *'), [
        ('for(i=0;i<data_ov002_022cf178','for(unsigned i=0;i<data_ov002_022cf178'),
        ('.deck[i].id','.hand[i].id'),
        *((f'case 0x{n}:',f'/* fall through */\n case 0x{n}:') for n in ('1907','12c4','1103','1636')),
        ('Ov002_EffectFitsSlot((int)self','Ov002_EffectFitsSlot(self'),
        ('Ov002_CountFittingSlotsOf((int)self','Ov002_CountFittingSlotsOf(self')]),
    'func_ov002_0226b73c': ('hand-player', ('int','int','int','int'), [
        ('(unsigned int)side','side'), ('(int)side','side'), ('(void *)(flag != 0)','flag != 0')]),
    'func_ov002_0226bbb8': ('hand-filter', ('int','int','int'), [
        ('int callback = (int)func_ov002_0226bad0','TargetFilter callback = func_ov002_0226bad0'),
        ('(int)func_ov002_0226baf8','func_ov002_0226baf8'),
        ('(int)func_ov002_0226bb58','func_ov002_0226bb58'),
        ('func_ov002_022592ec(callback)','func_ov002_022592ec(pc_request_reference(callback))')]),
    'func_ov002_021f781c': ('effect-rows', ('Self *','int'), [
        ('int flags;', '(void)unused1; int flags;'),
        ('COUNT(data_ov002_022cf16c,self->side)','data_ov002_022cf16c.players[self->side].lifePoints'),
        ('COUNT(data_ov002_022cf178,1-self->side)','data_ov002_022cf16c.players[1-self->side].handCount'),
        ('COUNT(data_ov002_022cf17c,1-self->side)','data_ov002_022cf16c.players[1-self->side].deckCount'),
        ('COUNT(data_ov002_022cf17c,self->side)','data_ov002_022cf16c.players[self->side].deckCount'),
        ('Ov002_CountFittingSlotsOf((int)self,','Ov002_CountFittingSlotsOf(self,')]),
    'func_ov002_022651c4': ('end-card', (), [
        ('char buf[256];',''),
        ('{ Ov002_FormatText(buf,(const char *)0xee,(const char *)Card_GetName(id)); Ov002_AskYesNo((int)buf); }',
         'pc_end_phase_question(id);'),
        *((f'case {n}:',f'/* fall through */\n case {n}:') for n in (3,4,6,7,10,11))]),
    'func_ov002_0223e21c': ('effect-prompt', ('PcTrigger *','PcTrigger *'), [
        ('char buf[256];','(void)unused1; int player=self->side ^ self->flag14; char buf[256];'),
        ('self->mode == 2','self->target_slots[2] == 2'),
        ('self->side ^ self->other, message','player, message'),
        ('message = (int)buf;\n        break;', 'pc_request_text(player, buf); return;'),
        *((f'Ov002_FormatText({dst}, (const char *){fmt}, (const char *)Card_GetName({key}))',
           f'pc_expand_text({dst}, DialogText_Get({fmt}), "%s", Card_GetName({key}))')
          for dst,fmt,key in (('buf','0x45','0x13ea'),('tmp','0x97','0xfbc'),
                              ('buf','0x99','0x13c7'),('buf','0x99','0x1439'),
                              ('buf','0x127','0x1414'),('buf','0x127','0xff8'))),
        *((f'Ov002_FormatText(buf, (const char *)0x98, Card_GetTypeName({k}))',
           f'pc_expand_text(buf, DialogText_Get(0x98), "%s", Card_GetTypeName({k}))') for k in (7,3,1)),
        ('Ov002_FormatText(buf, tmp, Card_GetTypeName(0x13))',
         'pc_expand_text(buf, tmp, "%s", Card_GetTypeName(0x13))')]),
    # EUR ARM: BL followed by POP {r3, pc} on each exit (review_domains.py).
    'func_ov002_021efd38': ('fit-return', ('struct self_t021efd38 *','int','int'), [
        (f'func_ov002_{a}(self, player, idx);\n        return;',
         f'return func_ov002_{a}(self, player, idx);')
        for a in ('021e99a4','021eb964','021ea390')]),
    'func_ov002_02270184': ('tribute-row', ('int',)*3, [
        ('int pos;', ''),
        ('count=5,pos=100;count<10;count++,pos+=20','count=5;count<10;count++'),
        ('char *row;', ''),
        ('row=(char *)&data_ov002_022cf16c.players[side&1];',
         'const Ov002Slot *item = &data_ov002_022cf16c.players[side&1].slots[count];'),
        ('((Slot *)(row+pos+0x30))->id','item->card.id'),
        ('*(u16 *)(pos+(row+0x38))!=0','item->active'),
        ('if(v!=Card_GetType(id))','if((unsigned)v!=Card_GetType(id))')]),
    'Ov002_AiPickTarget': ('target-score', ('int','int','TargetFilter'), [
        ('u32 offset=(player&1)*0x868;', ''),
        ('*(u32 *)(data_ov002_022cf178+offset)', 'data_ov002_022cf16c.players[player&1].handCount'),
        ('union { void (*effect)(void *, int); int (*score)(int,int); } cb; cb.effect=func_ov002_0228de34;', ''),
        ('cb.score','func_ov002_0228de34'),
        ('((Ov002Player *)state)->handCount','state->handCount')]),
    'Ov002_ChooseAttackTarget': ('attack-filter', 'int', [
        ('(int)Ov002_FilterAttackTarget','PC_ATTACK_TARGET'),
        ('S.state=st+1;\n    case 1:', 'S.state=st+1; /* fall through */\n    case 1:'),
        ('S.state=st+1;\n    case 3:', 'S.state=st+1; /* fall through */\n    case 3:')]),
    'Ov002_PayMonsterAttackCost': ('tribute-filter', 'int', [
        ('v, flag6, flag12, hp','v, hp'),
        ('(int)Ov002_FilterAttackTribute','PC_ATTACK_TRIBUTE'),
        ('*(unsigned short *)(data_ov002_022d0e6c+0xb2)','func_ov002_0226b3f0()'),
        ('*(int *)(data_ov002_022cf16c+(a&1)*0x868)','data_ov002_022cf16c.players[a&1].lifePoints')]),
    'Ov002_CommandCardActivation': ('activation-queue', (), [
        ('.f0','.current.number'),('.f6','.current.flags'),('.f2','.current.kind'),
        ('.f4','.current.id'),('.f810','.next'),('.f80c','.active'),
        ('index != data_ov002_022cf16c','(u32)index != data_ov002_022cf16c')]),
    'Ov002_OpenCardList': ('list-index', ('int',)*4, [
        ('data_ov002_022cdc78.result','data_ov002_022cdc78.index')]),
    'func_ov002_0228c9bc': ('hand-score', ('int','TargetFilter','int','int'), [
        ('unsigned int offset = (a & 1) * 0x868;', 'const Ov002Player *player = &data_ov002_022cf16c.players[a & 1];'),
        ('struct CardEntry *entry;', 'const Ov002CardWord *entry;'), ('char *base;', ''),
        ('*(unsigned int *)(data_ov002_022cf178 + offset)','player->handCount'),
        ('base = data_ov002_022cf16c + offset;', ''),
        ('(struct CardEntry *)(base + 0x120)','player->hand'),
        ('*(unsigned int *)(base + 0xc)','player->handCount')]),
    'func_ov002_022561e0':('battle-walk',(),[
        ('int player, j, i;', 'int player, j, i; Ov002Duel *d=&data_ov002_022cf16c;'),
        ('char *base, *p;', ''),
        ('*(u32 *)(data_ov002_022d016c + 0xd0)','d->flags'),
        ('*(u32 *)(data_ov002_022d016c + 0xd2c)','d->battleStep'),
        ('*(int *)(data_ov002_022d016c + 0xcec)','d->turnPlayer'),
        ('base = data_ov002_022cf16c + (player & 1) * 0x868;', ''),
        ('p = base;', ''),('j++, p += 0x14','j++'),
        ('*(u32 *)(p + 0x40)','d->players[player&1].slots[j].flags'),
        ('*(u16 *)(p + 0x38)','d->players[player&1].slots[j].active'),
        ('(int (*)(Node *, u32))func_ov002_02256150','func_ov002_02256150')]),
    'func_ov002_0223bcb4':('material-records',('int','int','int *'),[
        ('arg0','id'),('arg1','count'),
        *[(f'*(int *)(data_ov002_022ce288 + 0x{off})','pc_fusion_work.'+field)
          for off,field in [('69C','id'),('6A4','count'),('6A8','value'),('6B0','forbid_substitute')]],
        ('*(int *)(data_ov002_022ce288 + 0x6B4)','data_ov002_022ce93c[0]'),
        ('int val;', 'Ov002CardWord card;'),
        ('int *p;', ''),('p = arg2;', ''), ('p += 1;', ''),
        ('val = *p;', 'memcpy(&card,&entries[i],sizeof card);'),
        ('(unsigned int)(*(unsigned short *)(data_ov002_022d0250 +\n'
         '                    ((((unsigned int)(val * 4) >> 0x18) * 2) + ((unsigned int)(val << 0x12) >> 0x1F)) * 4) << 0x13) >> 0x13',
         'data_ov002_022cf16c.records[card.index*2+card.player].id')]),
    'func_ov002_0224215c':('pair-keys',('struct Self *','void *'),[
        ('second = 0x7c; break;\n    }','second = 0x7c; break;\n    default: pc_bad_effect_id(__func__, self->id);\n    }'),
        ('(struct F02203330_Self *)self, other)', '(struct F02203330_Self *)self, other != 0)'),
        ('(int)self,','self,'),('(int)func_ov002_022420ec','func_ov002_022420ec')]),
    'func_ov002_0223fdb4':('count-keys','struct Self *',[
        *[(f'func_ov002_0229cd88(buf,{key});',f'pc_request_text(self->side, DialogText_Get({key}));')
          for key in ('0x69','0x119')],
        *[(f'func_ov002_0229cf10(buf,(const char *){key},count);',
           f'pc_request_number(buf, DialogText_Get({key}), count); pc_request_text(self->side,buf);')
          for key in ('0x71','0x116','0x6d')],
        ('}\n        func_ov002_021ae400(self->side,(int)buf);',
         'default: pc_bad_effect_id(__func__, self->id); }'),
        ('(int)func_ov002_0223fd74','func_ov002_0223fd74')]),
    'func_ov002_021bd45c':('ai-grave-icon',('int','int'),[
        ('int off = (player & 1) * 0x868;','const Ov002Player *p = &data_ov002_022cf16c.players[player & 1];'),
        ('unsigned int precheck = *(unsigned int *)(data_ov002_022cf180 + off);',''),
        ('i < precheck; i++, precheck = *(unsigned int *)(data_ov002_022cf16c + off + 0x14)',
         'i < p->graveCount; i++'),
        ('struct Ov002Slot *arr = (struct Ov002Slot *)(data_ov002_022cf16c + off + 0x418);',''),
        ('unsigned int count = 0;', 'int count = 0;'),
        ('unsigned int id = arr[i].id;', 'int id = p->grave[i].id;'),('== arg1','== (unsigned)icon')]),
    'func_ov002_0227b9b8':('ai-life',('int',)*4,[
        ('return 0; if (Ov002_CountActiveCardsOf(player, 0x1357,',
         'return 0;\n        if (Ov002_CountActiveCardsOf(player, 0x1357,'),
        ('*(int *)(data_ov002_022d016c + 0xcf8)','data_ov002_022cf16c.phase'),
        (LIFE,'data_ov002_022cf16c.players[player & 1].lifePoints')]),
    'func_ov002_0228c460':('ai-rows','int',[
        ('char *row;', 'const Ov002Player *own=&data_ov002_022cf16c.players[player&1];'),
        ('char *p;', 'const Ov002Player *other=&data_ov002_022cf16c.players[(1-player)&1];'),
        ('char *p2;', ''),('char *q;', ''),
        ('p = data_ov002_022cf16c + (player & 1) * 0x868 + 0x30;', ''),
        ('((struct Slot *)p)->id','own->slots[i].card.id'),('p += 0x14;',''),
        ('q = data_ov002_022cf16c + ((1 - player) & 1) * 0x868;', ''),
        ('p2 = q + 0x30;', ''),('((struct Slot *)p2)->id','other->slots[i].card.id'),
        ('*(unsigned short *)(q + 0x36)','other->slots[i].value'),
        (LIFE,'own->lifePoints'),('p2 += 0x14;', ''),('q += 0x14;', '')]),
    'func_ov002_022864d0':('ai-tributes',('int','int *'),[
        ('int stats[11];','Ov002CardStats stats;'),('u16 list[3];','u16 list[4];'),
        ('count,list,stats);','count,list,&stats);'),
        ('stats[5]','stats.attack'),('stats[6]','stats.defense')]),
    'func_ov002_02286110':('ai-stats',('int','int','int','u16 *','Ov002CardStats *'),[
        (COUNTER,'data_ov002_022cf16c.players[a&1].slots[slot].counter'),
        ('*(int *)(data_ov002_022ce288 + 0x6a8)','pc_fusion_work.value'),
        ('*(int *)(data_ov002_022ce288 + 0x6a4)','pc_fusion_work.count'),
        ('*(unsigned short *)(data_ov002_022cf1a2 + (a & 1) * 0x868 + slot * 0x14)',
         'data_ov002_022cf16c.players[a&1].slots[slot].value'),
        *[(f'out[{i}]','out->'+field) for i,field in enumerate(
            ('id','kind','unk08',None,'unk10','attack','defense')) if field]]),
    'func_ov002_02216004':('ai-source',('struct Ov002Self *','unsigned short *'),[
        ('func_ov002_0225764c((int)p,','func_ov002_0225764c(p,'),
        ('switch (*p)', 'switch (p->f0)')]),
    'func_ov002_02285e28':('ai-no-slot',('int','int'),[
        ('int i;', 'u32 i;'),
        ('used = data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 22 & 1;',
         'used = slot >= 0 && (data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 22 & 1);')]),
    'func_ov002_022115cc':('slot-address','struct Ov002Self *',[
        ('(int)(data_ov002_022cf16c + sideoff)','(data_ov002_022cf16c + sideoff)'),
        ('func_ov002_0225764c((int)self,','func_ov002_0225764c(self,')]),
    'func_ov002_0221365c':('hand-filter','Card021c1e44 *',[
        ('func_ov002_021e8b34','fit_func_ov002_021e8b34'),
        ('Ov002_DestroySlots((int)self,','Ov002_DestroySlots(self,'),
        ('(int (*)(void *,int,int))func_ov002_021f1e94','func_ov002_021f1e94'),
        ('(int)&data_ov002_022cf16c.players','&data_ov002_022cf16c.players'),
        ('(int)func_ov002_02213654','pc_request_reference(func_ov002_02213654)')]),
    'func_ov002_0221eda8':('previous-link',('struct Self0221eda8 *','void *'),[
        ('(void *)param2','param2'),
        ('func_ov002_02210104(self, param2)','func_ov002_02210104(self, param2 != 0)')]),
    'func_ov002_02222cac':('event-tail',('struct Event *','int'),[
        ('Ov002_ReturnSlotToHand((int)self,','Ov002_ReturnSlotToHand(self,'),
        *[(f'func_ov002_{a}({cast}self, arg)',f'func_ov002_{a}({cast}self)')
          for a,cast in [('0221a798','(struct Arg *)'),('0221074c','(struct Obj1074c *)'),
                         ('0220e75c',''),('02221fc0','(struct Self02221fc0 *)')]]]),
    'func_ov002_0223f684':('choice-link',('PcTrigger *','PcTrigger *'),[
        ('self->bit0 ^ self->bit14','self->side ^ self->flag14'),
        ('func_ov002_0228df3c(self, arg1, self->f0)','func_ov002_0228df3c((void *)self, (void *)previous, self->id)'),
        ('func_ov002_0223f5b4(self, arg1)','func_ov002_0223f5b4(self, previous)')]),
    'func_ov002_0226d00c':('selection-word',('int','int'),[
        ('u32 *p;', 'Ov002CardWord *p;'),
        ('int *q;', 'Ov002CardWord chosen;'),
        ('((struct Record *)func_ov002_021b004c(i+1))->value','p->index'),
        ('((struct Record *)p)->flag','p->player'),
        ('data_ov002_022cf16c.replyValues[0] = ((struct Record *)Ov002_GetChosenListCard())->id;',
         'memcpy(&chosen, Ov002_GetChosenListCard(), sizeof chosen); data_ov002_022cf16c.replyValues[0] = chosen.id;'),
        ('q = Ov002_GetChosenListCard();',''),
        ('((struct Record *)Ov002_GetChosenListCard())->value','chosen.index'),
        ('((struct Record *)q)->flag','chosen.player')]),
    'func_ov002_022321e0':('hero-prompt','struct Self *',[
        ('int index, offset;', ''),('int side;', ''),('side = self->side;', ''),
        ('offset = 0x868 * (side & 1);',''),('index = self->index * 20;', ''),
        ('(int (*)(int))Card_IsElementalOrDestinyHero','Card_IsElementalOrDestinyHero'),
        *number_prompt('buffer','0x71','data_ov002_022ce288.remaining','self->side'),
        ('(int)func_ov002_021e7584','func_ov002_021e7584'),
        ('Ov002_DestroySlots((int)self,','Ov002_DestroySlots(self,')]),
    'func_ov002_0223be40':('materials-prompt','struct Arg *',[
        ('func_ov002_0223bdb8((struct Ov002Self *)arg, arg1)','func_ov002_0223bdb8((struct Ov002Self *)arg)'),
        *number_prompt('buf','12','data_ov002_022ce288.max','side'),
        ('(int)func_ov002_0223ba28','pc_request_reference(func_ov002_0223ba28)'),
        ('Ov002_RemoveSlotsFromPlay((int)arg,','Ov002_RemoveSlotsFromPlay(arg,')]),
    'func_ov002_0223cb40':('materials-delegate',('Self *','void *'),[
        *number_prompt('buf','12','data_ov002_022ce288.max','side',''),
        ('n == Ov002_CountListableCards','n == (u32)Ov002_CountListableCards'),
        ('func_ov002_0223be40(self, other)','func_ov002_0223be40(self)')]),
    'func_ov002_0223d1ec':('materials-left',('struct Self *','int'),[
        ('case 0x79:', '/* fall through */\n case 0x79:'),
        *number_prompt('text','0xc','data_ov002_022ce288.total','player',''),
        ('left==Ov002_CountListableCards','left==(u32)Ov002_CountListableCards')]),
    'func_ov002_022427ec':('pair-prompt','Self *',[
        ('case 2:', '/* fall through */\n    case 2:'),
        *number_prompt('buf','0xa1','2','(unsigned)(self->f2 << 31) >> 31'),
        ('(unsigned)(self->f2 << 31) >> 31, self->f0, (int)func_ov002_0223fd74',
         'self->f2 & 1u, self->f0, func_ov002_0223fd74')]),
    'Ov002_AiUsesObeliskTheTormentor':('negated-count','Obj *',[
        ('if ((!Ov002_CountMonsters(self->side)) < 3)',
         'int empty = !Ov002_CountMonsters(self->side); if (empty < 3)'),
        ('(int)self, 1 - self->side','self, 1 - self->side')]),
    'Ov002_AiUsesShiftingShadows':('ai-active',('PcAiCard *','int'),[
        ('struct Entry *cards;', 'const Ov002Slot *cards;'),
        ('unsigned offset;', ''),('unsigned int player;', ''),
        ('self, unused1','self, arg'),
        ('player = (unsigned int)&((struct Player *)data_ov002_022cf16c)[side & 1];',''),
        ('cards = ((struct Player *)player)->cards;', 'cards = data_ov002_022cf16c.players[side].slots;'),
        ('i=0, offset=0; i<5; i++, cards++, offset+=0x14','i=0; i<5; i++'),
        ('cards->card.id','cards[i].card.id'),
        ('char *p;', ''),('p = (char *)(player + offset);',''),
        ('*(unsigned short *)(p+0x38)','cards[i].active'),
        ('*(unsigned *)(p+0x40)','cards[i].flags')]),
    'func_ov002_02281760':('ai-fit',('void *','int','int'),[
        ('int result = 0;', '(void)mode; int result = 0;'),
        ('char *row = data_ov002_022cf16c + (player & 1) * 0x868;',
         'const Ov002Slot *slots = data_ov002_022cf16c.players[player & 1].slots;'),
        ('char *id_ptr = row + 0x30;', ''),
        ('i++, row += 0x14, id_ptr += 0x14', 'i++'),
        ('*(unsigned int *)(row + 0x40)','slots[i].flags'),
        ('Ov002_EffectFitsSlot(a0,', 'Ov002_EffectFitsSlot(card,'),
        ('((struct Slot *)id_ptr)->id','slots[i].card.id')]),
    'func_ov002_0228c3d4':('ai-trap',('int','int'),[
        ('char *row = data_ov002_022cf16c + (player & 1) * 0x868;',
         'const Ov002Slot *slots = data_ov002_022cf16c.players[player & 1].slots;'),
        ('char *id_ptr = row + 0x94;', ''),
        ('((struct Ov002Slot *)id_ptr)->id','slots[i].card.id'),
        ('player, player, i, 0','player, player, i, NULL'),
        ('id_ptr += 0x14;', '')]),
    'func_ov002_021c3d84': ('shuffle-word','int', [
        ('int temp;', 'Ov002CardWord temp;'),('int off;', ''),('int index;', ''),
        ('(int *)pick','pick'), ('(int *)last','last')]),
    'func_ov002_021cfda8': ('queue-word',(), [
        *[(QUEUE+old,QUEUE+new) for old,new in [
            ('f0','current.number'),('f2','current.kind'),('f4','current.id'),
            ('f80c','active'),('f810','next')]],
        ('unsigned int *p = (unsigned int *)Ov002_GetCardWordByCopy(f4);',
         'Ov002CardWord *p = Ov002_GetCardWordByCopy(f4);'),
        ('*p &= ~0x20000;', 'p->unk17 = 0;')]),
    'func_ov002_02221ab8': ('gain-node',('Ov002Node *','void *'), [
        ('if (self->f0 == 0x14c0)', 'const PcTrigger *self = context; if (node->pair == 0x14c0)'),
        ('self->b4_7 == 0', 'node->unk2 == 0'),
        ('arg1->bit0, (unsigned int)self->f4 >> 1', 'self->side, (unsigned int)node->value >> 1')]),
    'func_ov002_0223f5b4': ('pick-ack',('PcTrigger *','PcTrigger *'), [
        (EVENTS+'.step',EVENTS+'.second_result'), ('(int)Ov002_EffectFitsSlot','Ov002_EffectFitsSlot')]),
    'func_ov002_022796ec': ('posture-list',(), [
        ('(int)s->list','s->list'), ('data_ov002_022cd318.phase','data_ov002_022cd300.phase')]),
    'func_ov002_02272e84': ('choice-filter', (), [reference('callback')]),
    'func_ov002_0227309c': ('choice-hand', (), [
        reference('func_ov002_02270ca8'),
        ('data_ov002_022d016c.a',BASE+'.selectedPlayer'),
        ('data_ov002_022d016c.b',BASE+'.selectedArea'),
        ('data_ov002_022d016c.c',BASE+'.selectedIndex'),
        (BASE+'+(data_ov002_022cd300.player & 1)*0x868+0x120+index*4',
         '&'+BASE+'.players[data_ov002_022cd300.player & 1].hand[index]')]),
    'func_ov002_02273ca4': ('choice-copy', (), [
        ('int off = (player & 1) * 0x868;', 'Ov002Player *p = &'+BASE+'.players[player & 1];'),
        ('*(u32 *)(data_ov002_022cf178 + off)', 'p->handCount'),
        ('u32 v = *(u32 *)('+BASE+' + off + 0x120);', ''),
        ('u32 lvl = (u32)(v << 2) >> 24;', ''), ('u32 flag = (u32)(v << 18) >> 31;', ''),
        ('flag + (lvl << 1)', 'p->hand[0].player + 2 * p->hand[0].index')]),
    'func_ov002_022737dc': ('choice-pair', (), [
        ('u32 v;', ''), reference('func_ov002_022713a8'), prompt('text2'),
        ('Ov002_FormatText(text,0xda,', 'pc_expand_text(text,DialogText_Get(0xda),"%s",'),
        ('Ov002_FormatText(text2,(int)text,', 'pc_expand_text(text2,text,"%s",')]),
    'func_ov002_02273d74': ('choice-amount', (), [
        ('case 4:', '/* fall through */\n case 4:'),
        reference('func_ov002_02271278'), prompt('out'),
        ('func_ov002_0229cf10(out,tmp,amount)', 'pc_request_number(out,tmp,amount)'),
        *[('Ov002_FormatText('+buf+','+key+',text)',
           'pc_expand_text('+buf+',DialogText_Get('+key+'),"%s",text)')
          for buf,key in [('tmp','0xd6'),('tmp','0xd7'),('out','0xd8'),('out','0xd9')]]]),
    'Ov002_AiChooseAttackTarget': ('attack-choice', ('int',)*4, [
        ('func_ov002_0228387c(a)', 'func_ov002_0228387c(player)'),
        ('func_ov002_022848e0(a, b, c, data_ov002_022cd71c, d)',
         'func_ov002_022848e0(player, slot, mode, &data_ov002_022cd71c, flag)')]),
    'Ov002_AiRepliesWithTheFluteOfSummoningKuriboh': ('reply-unused', ('struct Func0228b894Self *','void *'), [
        ('func_ov002_02291214(self, arg1)', 'func_ov002_02291214(self, 0)')]),
    'Ov002_CommandShowSummon': ('summon-screen', (), [
        ('case 1:', '/* fall through */\n    case 1:'),
        ('int slotOffset = slot * 0x14;', ''), ('int playerOffset = (flag & 1) * 0x868;', '')]),
    'func_ov002_021f2ca8': ('unused-index', ('Card021c1e44 *','int','int'), [
        ('int side;', ''), ('int off;', ''), ('side = (player & 1) * 0x868;', ''), ('off = slot * 0x14;', '')]),
    'func_ov002_022663cc': ('turn-owner', (), [
        ('void *self = *(void * *)&'+BASE+'.turnPlayer;', ''),
        ('int player = (int)self;', 'int player = '+BASE+'.turnPlayer;'),
        ('Ov002_CountListableCards(self, 0x151e, 0)', 'Ov002_CountListableCards(player, 0x151e, 0)')]),
    'func_ov002_0226d9e4': ('three-materials', ('int','int'), [
        ('count = 2;\n        break;', 'count = 2;\n        break;\n    default: abort();')]),
    'func_ov002_0227548c': ('four-materials', ('int',)*3, [
        ('case 0x196e: wanted = 0x18c2; break;',
         'case 0x196e: wanted = 0x18c2; break;\n        default: abort();')]),
    'Ov002_AiUsesCostDown': ('ai-discard', 'Self *', [
        ('self->side, func_ov002_02292da4,', 'self->side, allow_discard,'),
        ('if (i < '+BASE,'if ((unsigned)i < '+BASE),
        ('while (i < '+BASE,'while ((unsigned)i < '+BASE)]),
    'Ov002_AiUsesMonsterReborn': ('ai-revive', 'struct Self *', [
        ('int max;', ''), ('if (Card_GetAttack(id) > 0x6a4 &&','if ((Card_GetAttack(id) > 0x6a4 &&'),
        ('> (a > b ? a : b) ||','> (a > b ? a : b)) ||'),
        ('Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0)',
         '(Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0))')]),
    'Ov002_CanActivateToonDefense': ('dead-row', ('Obj *','Obj *'), [
        ('char *entry;', ''), ('entry = (char *)'+BASE+' + sideOffset;', ''), ('entry += slotOffset;', '')]),
    'Ov002_ChooseAttacker': ('attack-counter', 'int', [
        ('char *p;', ''), ('p='+BASE+'+(player&1)*0x868;', ''),
        ('i++,p+=0x14','i++'), ('*(int *)(p+0x3c)!=0',BASE+'.players[player&1].slots[i].counter!=0')]),
    'func_ov002_021fbf30': ('copy-index','int', [
        ('int i = 0;', ''), ('char *p = '+EVENTS+';', 'const LegacyEvents *events = &'+EVENTS+';'),
        ('unsigned int count = *(unsigned int *)(p + 0x490);', ''),
        ('for (; i < count; i++)','for (u32 i = 0; i < events->primary_count; ++i)'),
        ('unsigned short h = *(unsigned short *)(p + 4);', ''),
        ('(int)(((unsigned)h << 17) >> 23)', 'events->entries[i].copy'), ('p += 0x18;', '')]),
    'func_ov002_0220472c': ('bit21', ('void *','int'), [
        ('struct S0220472c *s =','(void)unused1; struct S0220472c *s ='),
        ('(unsigned)(*(int *)((char *)self + 0x14) << 10) >> 31',
         '(*(unsigned int *)((char *)self + 0x14) >> 21) & 1u')]),
    'func_ov002_0220e254': ('summon-fit', ('struct Ov002PackedSelf2 *','int'), [
        ('((int (*)(void *, int))func_ov002_021ff3bc)(self,', 'func_ov002_021ff3bc((void *)self,')]),
    'func_ov002_02256150': ('node-tags', ('Ov002Node *','void *'), [
        ('switch (e->type)', '(void)context; switch (e->kind)'),
        ('e->id ==', 'e->pair =='), ('e->sub &', 'e->unk2 &')]),
    'func_ov002_0226a488': ('descending', ('int','int'), [
        ('int i = arg1 - 1;', '(void)unused0; int i = arg1 - 1;'),
        ('struct Ce588Entry *e = &data_ov002_022ce588[i];',''),
        ('do {','do { struct Ce588Entry *e = &data_ov002_022ce588[i];'), ('e--;','')]),
    'func_ov002_02281a74': ('ai-any', 'int', [
        ('(void *)func_ov002_02281a20', 'accept_card')]),
    'func_ov002_022930ec': ('ai-minimum', ('Card021c1e44 *','int'), [
        ('int excluded2, excluded1, minimum;', '(void)unused1; int minimum;'),
        ('excluded2 = 0x1596;', ''), ('excluded1 = 0x13c3;', ''),
        ('Ov002_EffectFitsSlot((int)self,', 'Ov002_EffectFitsSlot(self,')]),
    'func_ov002_0220b7ac': ('summon', SELF, [
        ('((Fn1)Ov002_CanSpecialSummon)', 'Ov002_CanSpecialSummon')]),
    'func_ov002_02230ff4': ('summon-word', SELF, [
        ('((int (*)(int, int))Ov002_CanSpecialSummon)(self->b0, *(unsigned short *)((char *)self + 2))',
         'Ov002_CanSpecialSummon(self->b0)')]),
    'func_ov002_0220e77c': ('row-base', 'struct Card *', [
        ('unsigned base;', 'char *base;'), ('struct Row *rows;', ''),
        ('base = (unsigned)'+BASE,'base = (char *)'+BASE)]),
    'func_ov002_0222d230': ('hand-side', 'struct Self0222d230 *', [
        ('unsigned int w = *(u32 *)&'+BASE+'.players[p].hand[idx];', ''),
        ('int bit = (w << 18) >> 31;', 'int bit = '+BASE+'.players[p].hand[idx].player;')]),
    'func_ov002_02244064': ('copy-second', ('PcTrigger *','PcTrigger *'), [
        ('*dst = *src;', 'dst->id = src->id;'),
        ('func_ov002_02257ca8(dst, src)', 'pc_chain_dispatch(dst, src, 1)'),
        ('*dst = 0x183e;', 'dst->id = 0x183e;')]),
    'func_ov002_021f96d8': ('pick-hand', 'struct St *', [
        ('func_ov002_022592ec((int)func_ov002_021f9624)',
         'func_ov002_022592ec(pc_request_reference(func_ov002_021f9624))'),
        ('func_ov002_021d7c40((void *)player, idx)', 'func_ov002_021d7c40(player, idx)')]),
    'func_ov002_02234650': ('summon-reply', ('void *','int'), [
        ('CE288->f_5a8',EVENTS+'.result'),
        ('func_ov002_021ff3bc((struct Ov002Self *)self,', 'func_ov002_021ff3bc(self,'),
        ('func_ov002_022287c4(self, arg1)', 'func_ov002_022287c4(self)')]),
    'func_ov002_021d8010': ('grave-word', ('struct State *','u32','struct SlotId *'), [
        ('struct PlayerData *entry;', ''),
        ('Ov002_GetGravePositionByWord(player, (int)slot)', 'Ov002_GetGravePositionByWord(player, slot)')]),
    'func_ov002_021ea2b4': ('fit-context', ('void *','int','int'), [
        ('char *base;', 'Card *card = context;')]),
    'func_ov002_021f1e94': ('fit-row', ('void *','int','int'), [
        ('int player_off;', 'struct Ov002Self *self = context; int player_off;')]),
    'Ov002_StartPhantasmalMartyrs': ('hand-first', 'struct F021fae7c_Self *', [
        ('unsigned int off;', ''), ('off = (idx & 1) * 0x868;', ''),
        ('*(int *)(data_ov002_022cf178 + off)', BASE+'.players[idx & 1].handCount'),
        (BASE+' + off + 0x120', BASE+'.players[idx & 1].hand')]),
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

SCORE = {
    'pc/pick/scores.c': '1c38c9d399f319fda1ea34f021b6cb7cbadd6f5484bd244772f76158b75b293d',
    'pc/pick/target.h': 'cfc3a5a4aaf5127147f86e9e25bdc05b331641ab314a131de0aa57d51378eb13',
    '../src/overlay002/func_ov002_0228c864.c': 'a010f804ee3c2152b486ce185ced58293182d7cfd9d25cabea2bf42f520dc2f2',
}
# 0223be40 forwards arg1 only to 0223bdb8, whose definition takes
# exactly one argument. Pin both contracts, including the native wrapper.
CHAIN = {
    '../src/overlay002/func_ov002_02275670.c': '28213c221222f63b2ab0f0cf8ca849c87a9a6861564764c5e45fe106cf9c3845',
    '../src/overlay002/func_ov002_0226df10.c': '0b8b8cfc0495b4c7e814412b67d87a2e178e9ea9df67c69f8df3344c639d9281',
    '../src/overlay002/func_ov002_02275ebc.c': '96bd3c55dfe7df373a92f5864b847e56a1a138477ebb8d675fe18bdbf3033b2c',
    '../src/overlay002/func_ov002_0226f4dc.c': '4006f7ffab5a6287a9b994165e310e10e1d654abed2d068d6e64b1e52336c9af',
    '../src/overlay002/func_ov002_02291214.c': '5bf3155918c2ef0f8d2a5333ce4a935accff8a9b3bf9453d911bd111612e09c4',
    '../src/overlay002/ov002_02292da4.c': '9cde713c01cf38993a1a9da93440846854d8fdbafa259153c08973f8112ff4e7',
    '../src/overlay002/ov002_02281a20.c': '7bb258680b5854223e4839a934023367528f9beef0c182f4b31d6ef2ed252035',
    '../src/overlay002/func_ov002_021ff46c.c': '9d7908ad50f163f4f267cb1dd49d7732c7b2faa038dc414e2fc649118b15d197',
    '../src/overlay002/func_ov002_021ff3bc.c': '3057d2558a8bef97fe236aa2bdff2feb02c67c87af11611396e2daeda8cf3237',
    'pc/resolve/func_ov002_022287c4.c': 'd4ca54dfcb8ab939fb41476394fee3fe4bd978eb60d46b808d0772216ff71ee9',
    '../src/overlay002/func_ov002_022287c4.c': 'c87de777b5ce444d9426017261f160250a49d52a6669b1f37e1e29b04dd6e11b',
    '../src/overlay002/Ov002_CanSpecialSummon.c': '73a29c9dbaba54823b0c0aa8d2794a26ae5b84d3c3a411b851828b5e2fcdb2c3',
    '../src/overlay002/func_ov002_0223bdb8.c': '8aa2b3664e72bb64e8d1ea300ef4fdc6bd450e242eef5d56ada3354325b1fd40',
    '../src/overlay002/func_ov002_0223be40.c': 'eed0f9ab32f2a4ee3a651a01d18f83a71c7976104a5f65a75af5bf9398580388',
    'pc/activate/func_ov002_0223bdb8.c': '06048090a5a8c6158ec69b7c2c774a7fe727c6bca4ff264c8ad3821fd7256177',
    'pc/resolve/func_ov002_0223be40.c': '792eaa5dd0a770175f37d21c74019a1d9c66841c18fea1c06bcbbb0b092229c6',
}

def check_chain():
    for path, digest in CHAIN.items():
        if sha256(Path(path).read_bytes()).hexdigest()!=digest:
            raise ValueError(path)

def full_name(key):
    return key if key.startswith(('func_ov002_', 'Ov002_')) else 'Ov002_Resolve'+key

def candidate(name, body, params, legacy):
    key = name.removeprefix('Ov002_Resolve')
    if name != full_name(key) or EUR.get(key) != sha256(legacy.encode()).hexdigest():
        return body, 'original'
    if key in ('func_ov002_0223be40','func_ov002_0223cb40','Ov002_AiRepliesWithTheFluteOfSummoningKuriboh','func_ov002_0226d9e4',
               'func_ov002_0227548c','Ov002_AiUsesCostDown','func_ov002_02281a74','func_ov002_0220e254',
               'InstantFusion','DramaticRescue','BeastSoulSwap','func_ov002_02234650',
               'func_ov002_0220b7ac','func_ov002_02230ff4'):
        check_chain()
    if key in ('func_ov002_0221eda8','func_ov002_02222cac'):
        for addr in ('02210104','0221a798','0221074c','0220e75c','02221fc0'):
            origin=Path('../src/overlay002/func_ov002_'+addr+'.c').read_text()
            assert origin.count('unused1')==1 and 'int unused1)' in origin
    if key=='Ov002_AiPickTarget':
        # The score contract was verified against the ARM return at 0228de50.
        for path, digest in SCORE.items():
            if sha256(Path(path).read_bytes()).hexdigest()!=digest:
                raise ValueError(path)
    label, owner, edits = RULES[key]
    expected = owner if isinstance(owner,tuple) else (owner,)
    counts = COUNTS.get(key,{})
    if params is None or tuple(t for t,_ in params)!=expected or any(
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
        name = full_name(key)
        unit = 'func_ov002_02246e5c' if name=='func_ov002_02247b6c' else name
        source = Path('../src/overlay002', unit+'.c').read_text()
        params = [(t,'x') for t in (owner if isinstance(owner,tuple) else (owner,))]
        counts = COUNTS.get(key,{})
        assert counts.keys() <= {old for old,_ in edits}
        body = ' '.join(old for old,_ in edits for _ in range(counts.get(old,1)))
        assert candidate(name,body,params,source)[1]=='resolver-view-'+label
        for bad in [body+body,body[1:]]:
            assert candidate(name,bad,params,source)[1]=='original'
        assert candidate(name,body,[('double','x')],source)[1]=='original'
        assert candidate(name,body,params,source+' changed')[1]=='original'
    print(len(EUR),'resolver views,',4*len(EUR),'negative controls')
