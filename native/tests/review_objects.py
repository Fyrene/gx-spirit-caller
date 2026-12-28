"""Offline EUR substitutions. No production files or game objects are written.
From native, with CC and WINCC set, run with an unused directory below build.
"""
import argparse
import review_signed
import review_unused
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
from hashlib import sha256
import os
from pathlib import Path
import re
import shlex
import subprocess as sp
import time

from review_inventory import definitions, token

def production_flags():
    plan = sp.check_output(['make','-Bn','-f','pc.mk','CC=review-host','WINCC=review-win64',
                            'build/direct/host/libgxpc.a','build/direct/win64/libgxpc.a'],text=True)
    by_unit = {}
    for line in plan.splitlines():
        if not line.startswith(('review-host ', 'review-win64 ')):
            continue
        argv = shlex.split(line)
        if '-c' not in argv:
            continue
        i = argv.index('-c')
        key = argv[0][7:], argv[i+1]
        flags = [f for f in argv[1:i] if f not in ('-MMD','-MP')]
        if key in by_unit and by_unit[key] != flags:
            raise ValueError(f'conflicting flags for {key}')
        by_unit[key] = flags
    return by_unit


TARGETS = ('host', 'win64')
EXCLUDED = {'board_navigation.c', 'func_ov002_021ee81c.c', 'func_ov002_021f82b8.c',
            'Ov002_ResolveBaitDoll.c', 'Ov002_ListCardsForOverDestiny.c',
            'Ov002_StartCocoonOfEvolution.c', 'func_ov002_02242570.c'}


def addresses():
    root = Path('../config/eur/arm9')
    result = defaultdict(list)
    for path in root.rglob('symbols.txt'):
        module = path.parent.name.replace('ov0', 'overlay0')
        if module in ('arm9', 'itcm', 'dtcm'):
            module = 'main'
        for name, addr in re.findall(r'^(\w+) kind:function.*?addr:(0x[0-9a-f]+)', path.read_text(), re.M):
            result[module, name].append(addr)
    return result


def span(text, locations):
    if len(locations) != 1:
        return None
    start, end = locations[0]
    lines = text.splitlines(keepends=True)
    lo = sum(map(len, lines[:start-1]))
    part = ''.join(lines[start-1:end])
    if re.search(r'^\s*#', part, re.M):
        return None
    depth = 0
    begin = None
    for m in token.finditer(part):
        if m[0] == '{':
            if not depth:
                if begin is not None:
                    return None
                begin = lo + m.start()
            depth += 1
        if m[0] == '}':
            depth -= 1
            if depth < 0:
                return None
            if not depth:
                stop = lo + m.end()
    if depth or begin is None:
        return None
    return begin, stop


def build(path, target, label, directory, source, include, flags):
    path.write_text(source)
    obj = directory / (target + '-' + label + '.o')
    cmd = shlex.split(os.environ.get('CC','cc') if target=='host' else os.environ['WINCC'])
    proc = sp.run(cmd + ['-iquote',str(include)] + flags + ['-g0',
                                 '-c',str(path),'-o',str(obj)], stdout=sp.PIPE, stderr=sp.STDOUT)
    if proc.returncode:
        obj.with_suffix('.log').write_bytes(proc.stdout)
        msg = proc.stdout.decode(errors='replace')
        return None, next((l.split('error:',1)[1].strip() for l in msg.splitlines() if 'error:' in l), 'compiler failure')
    return obj, ''


def compare(left, right):
    # Stronger than disassembly equality. Includes all section bytes, symbols,
    # section alignment, relocation indices/types and ELF RELA or COFF addends.
    def raw(path):
        data = path.read_bytes()
        if data[:2] == b'\x64\x86':
            return data[:4] + bytes(4) + data[8:]  # IMAGE_FILE_HEADER.TimeDateStamp
        if data[:6] != b'\x7fELF\x02\x01':
            raise ValueError(path)
        return data
    a, b = raw(left), raw(right)
    if a == b:
        return 'equal', sha256(a).hexdigest()
    def dump(path, option):
        return sp.check_output(['objdump',option,path]).split(b'\n',2)[-1].split(b'\n',1)[-1]
    # Classification only. Never accept a difference on the strength of a dump.
    for opt, category in [('-r','relocations'),('-d','instructions'),('-s','constants'),('-t','symbols')]:
        if dump(left,opt) != dump(right,opt):
            return category, ''
    return 'metadata', ''


def parameters(name, text, span):
    # Reject variadic arguments, function pointers and unnamed parameters.
    prefix = text[:span[0]].rstrip()
    match = re.search(r'\b'+name+r'\s*\(([^(){};]*)\)$', prefix)
    if not match:
        return None
    if match[1].strip() in ('','void'):
        return []
    result = []
    for field in match[1].split(','):
        decl = re.fullmatch(r'([\w\s*]+?[\s*])([a-zA-Z_]\w*)\s*', field)
        if not decl:
            return None
        result.append((' '.join(decl[1].split()),decl[2]))
    return result


def adapt(name,src,a,legacy,b,body,contract_pass=False):
    rules = []
    old, new = parameters(name,legacy,b),parameters(name,src,a)
    if old and new and len(old)==len(new):
        remap = {x:y for (_,x),(_,y) in zip(old,new) if x!=y}
        if remap and not any(re.search(r'\b'+y+r'\b',body) for y in remap.values()):
            if not any(re.search(r'(?:\.|->)\s*'+x+r'\b',body) for x in remap):
                body = token.sub(lambda m: remap.get(m[0],m[0]),body)
                rules.append('parameters')
    if new:
        for typ, param in new:
            if '*' in typ:
                # Only this provider has been checked here as void *, int, int.
                body,n = re.subn(r'(\bfunc_ov002_0225764c\(\s*)\(int\)\s*('+param+r'\s*,)',r'\1\2',body)
                if n:
                    rules.append('slot-pointer')
            if not re.search(r'\b'+param+r'\b',body) and re.search(r'\(void\)\s*'+param+r'\s*;',src[slice(*a)]):
                body = '{ (void)'+param+';'+body[1:]
                rules.append('unused')
    for symbol in ('022107b4','02213654','02216530','0222ca78'):
        fn = 'func_ov002_'+symbol
        if 'pc_request_reference('+fn+')' in src[slice(*a)]:
            body,n = re.subn(r'\(int\)\s*'+fn+r'\b','pc_request_reference('+fn+')',body)
            if n:
                rules.append('request-id')
    if not contract_pass:
        return body, '+'.join(rules) or 'original'

    # A legacy int carried this argument in r0. Only admit pointer
    # parameters and providers whose x64 declarations take a pointer here.
    providers = ('Ov002_DestroySlot', 'Ov002_DestroySlots', 'Ov002_ReturnSlotToHand',
                 'Ov002_ReturnSlotsToHand', 'Ov002_TributeSlot', 'Ov002_CountFittingSlotsOf',
                 'Ov002_EffectFitsSlot', 'func_ov002_021de598', 'Ov002_RemoveSlotsFromPlay',
                 'func_ov002_022101c4')
    contract = []
    for typ, param in new or ():
        if '*' not in typ:
            continue
        for fn in providers:
            if not re.search(r'\b'+fn+r'\(\s*'+param+r'\s*,',src[slice(*a)]):
                continue
            body,n = re.subn(r'(\b'+fn+r'\(\s*)\(int\)\s*('+param+r'\s*,)',r'\1\2',body)
            if n:
                contract.append('trigger-pointer')
    # The mailbox screen has a host-owned instance with native pointers.
    # Preserve the member names. Do not equate any differently named calls.
    if name.startswith('Ov015_') and 'pc_mail_list' in src[slice(*a)]:
        aliases = {'MailScreen':'PcMailList','gOv015_MailScreen':'pc_mail_list'}
        text = token.sub(lambda m: aliases.get(m[0],m[0]),body)
        if text != body:
            body = text
            contract.append('mail-owner')
    if not contract:
        return body, 'original'
    rules.extend(contract)
    return body, '+'.join(rules)



# Both bases are BSS symbols. 022d016c is 0x1000 into 022cf16c.
# Only full words through declared byte arrays. Keep read signedness.
DUEL_WORDS = {
    '0xcec': 'turnPlayer',
    '0xd00': 'winner',
    '0xd04': 'duelKind',
    '0xd08': 'lethalCard',
    '0xd0c': 'linked',
    '0xd10': 'linkEnded',
    '0xd14': 'idle',
    '0xd18': 'duelStep',
    '0xd1c': 'turnStep',
    '0xd34': 'endAfterBattle',
    '0xd38': 'lastTurnState',
    '0xd3c': 'recheckField',
    '0xd40': 'recheckCount',
    '0xd44': 'dialogResult',
    '0xd48': 'selectionKind',
    '0xd4c': 'selectionActive',
    '0xd50': 'selectionDone',
    '0xd54': 'actionRunning',
    '0xd58': 'selectionCard',
    '0xd5c': 'selectedId',
    '0xd60': 'selectedCopy',
    '0xd64': 'selectedAction',
    '0xd68': 'actionState',
    '0xd6c': 'selectionPlayer',
    '0xd70': 'selectedPlayer',
    '0xd74': 'selectedArea',
    '0xd78': 'selectedIndex',
    '0xd7c': 'actionSlot',
    '0xd90': 'requestActive',
    '0xd94': 'requestPlayer',
    '0xd98': 'requestKind',
    '0xd9c': 'requestState',
}


def layout_pass(legacy, body, src):
    words = {}
    for symbol, owner, fields in (
        ('data_ov002_022d016c', 'data_ov002_022cf16c', DUEL_WORDS),
        ('data_ov002_022ce288', 'data_ov002_022ce288', {'0x5a8':'result', '0x5ac':'target'})):
        if re.search(r'^extern (?:unsigned )?char '+owner+r'\[', src, re.M):
            continue
        if re.search(r'^extern (?:unsigned )?char '+symbol+r'\[\];', legacy, re.M):
            words[symbol] = owner, fields
    tokens = list(token.finditer(body))
    edits = []
    for i, t in enumerate(tokens):
        if t[0] not in words or i < 6 or i+3 >= len(tokens):
            continue
        owner, fields = words[t[0]]
        offset = tokens[i+2][0]
        if offset not in fields:
            continue
        first = i-6
        unsigned = first > 0 and tokens[first+1][0] == 'unsigned'
        if unsigned:
            first -= 1
        prefix = ['*','(']+(['unsigned'] if unsigned else [])+['int','*',')','(']
        if [m[0] for m in tokens[first:i+4]] != prefix+[t[0],'+',offset,')']:
            continue
        after = tokens[i+4][0] if i+4 < len(tokens) else ''
        if after in ('[','(','++','--','->','.'):
            continue
        expr = owner+'.'+fields[offset]
        if unsigned != (fields[offset]=='selectedArea'):
            if after not in ('+', '-', '&', '|', '<<', '>>', '==', '!=', ',', ')', ';'):
                continue
            expr = ('((unsigned int)' if unsigned else '((int)')+expr+')'
        edits.append((tokens[first].start(), tokens[i+3].end(), expr))
    for start, end, expr in reversed(edits):
        body = body[:start]+expr+body[end:]
    return body, len(edits)



def bindings(name, body, native):
    # The installed filters use the EUR address as a serializable ID.
    # Require the declared slot kind and a matching target, never a new call.
    rules = []
    for kind, setter, targets in (
            (7, '022592ec', ('021f9624','02229dcc','02270ba0','02270ca8')),
            (9, '02259324', ('022476e8','022477a0'))):
        fn = 'func_ov002_'+setter
        for symbol in targets:
            target = 'func_ov002_'+symbol
            ref = 'pc_request_reference('+target+')'
            if fn+'('+ref+')' not in native:
                continue
            before = fn+'((int)'+target+')'
            if before in body:
                body = body.replace(before,fn+'('+ref+')')
                rules.append('filter'+str(kind))
    if name in ('func_ov002_0228c584','func_ov002_0228c700','func_ov002_0228d0ac'):
        if body.count('int info[11];')!=1 or 'Ov002CardStats info;' not in native:
            return body,'original'
        text = body.replace('int info[11];','Ov002CardStats info;')
        text,n = re.subn(r'(\bfunc_ov002_0227b090\(player,\s*(?:slot|result),\s*)\(int\)info\)',
                         r'\1&info)',text)
        if n!=1:
            return body,'original'
        text = text.replace('info[5]','info.attack').replace('info[6]','info.defense')
        if re.search(r'\binfo\b',re.sub(r'Ov002CardStats info;|&info\)|info\.(?:attack|defense)\b','',text)):
            return body,'original'
        body = text
        rules.append('stat-output')
    return body,'+'.join(rules) or 'original'


def duel_fields(name, body, legacy):
    # The subview's pointer at d10 is an ARM word. Never overlay its host
    # struct on the backing storage or infer an offset from host sizeof.
    if '#include "ov002_core.h"' not in legacy or '#define D016C' in legacy:
        return body, 'original'
    fields = {'e0':'over', 'cec':'turnPlayer', 'd0c':'linked', 'd14':'idle',
              'd44':'dialogResult', 'd94':'requestPlayer'}
    if name in ('func_ov002_022647c8','func_ov002_022648c8'):
        # Both loops guard the scan index with an unsigned comparison to 2.
        if not re.search(r'\(unsigned(?: int)?\)(?:i|D016C->f_d28) >= 2', body):
            return body, 'original'
        fields['d28']='scanIndex'
    if name=='Ov002_QueueSetDuelFlag' and '(unsigned)D016C->f_d0 ' in body:
        fields['d0']='flags'
    keys=set(re.findall(r'\bD016C->f_([a-f0-9]+)\b',body))
    if not keys or not keys <= fields.keys():
        return body, 'original'
    checks=''
    text=body
    for key in sorted(keys):
        field=fields[key]
        offset=0x022d016c-0x022cf16c+int(key,16)
        ref='data_ov002_022cf16c.'+field
        checks+=f'_Static_assert(__builtin_offsetof(Ov002Duel,{field})=={offset} && sizeof({ref})==4,"{field}");'
        text=re.sub(r'\bD016C->f_'+key+r'\b',ref,text)
    if 'D016C' in text or '022d016c' in text:
        return body, 'original'
    if name=='func_ov002_022647c8':
        shift='(xorVal << 31)'
        if text.count(shift)!=1:
            return body,'original'
        text=text.replace(shift,'((unsigned)xorVal << 31)')
    return '{'+checks+text[1:], 'duel-subview'


def duel_words(name, body, legacy):
    text,kind=duel_fields(name,body,legacy)
    if kind=='original':
        return body, kind
    if name=='Ov002_QueueSetDuelFlag':
        # The unsigned RHS already converts val to unsigned int.
        expr='val == (((unsigned)data_ov002_022cf16c.flags >> bit) & 1)'
        if text.count(expr)==1 and 'Ov002_QueueSetDuelFlag(int bit, int val)' in legacy:
            return text.replace(expr,'(unsigned)'+expr), 'duel-flag'
        return body,'original'
    prefix='((struct Ov002Slot *)((char *)data_ov002_022cf16c + '
    check='sizeof(Ov002Player)==0x868 && sizeof(Ov002CardWord)==4'
    if name=='func_ov002_0226baf8':
        expr=prefix+'(arg0 & 1) * 0x868 + idx * 4 + 288))->id'
        ref='data_ov002_022cf16c.players[arg0 & 1].hand[idx].id'
        check+=' && __builtin_offsetof(Ov002Player,hand)==288'
    elif name=='func_ov002_0226c884':
        expr=prefix+'(player & 1) * 0x868 + a1 * 20 + 48))->id'
        ref='data_ov002_022cf16c.players[player & 1].slots[a1].card.id'
        check+=' && sizeof(Ov002Slot)==20 && __builtin_offsetof(Ov002Player,slots)==48'
        check+=' && __builtin_offsetof(Ov002Duel,requestValues[1])==0x1da2'
        packed='*(u16 *)(data_ov002_022d0e6c + 0xa2)'
        if text.count(packed)!=1:
            return body,'original'
        text=text.replace(packed,'data_ov002_022cf16c.requestValues[1]')
    else:
        return body,'original'
    if text.count(expr)!=1:
        return body,'original'
    return '{_Static_assert('+check+',"card word");'+text[1:].replace(expr,ref),'duel-words'


def single_record_providers(flags):
    # The second word in a legacy declaration can be live through a
    # forwarding chain. Only accept a direct leaf, never trust its name.
    from review_inventory import exports
    links={'021f49d0':'trigger_actions','0220e75c':'destroy','02212c64':'send_top'}
    ids='0220e77c 0221074c 022117e0 02216180 02216424 02219734 0221b5ac 0221d288 02220038 02223d48 022287c4 02233f78 02237d60'
    files={}
    for key in [*links,*ids.split()]:
        name='func_ov002_'+key
        unit='pc/links/'+links[key]+'.c' if key in links else 'pc/resolve/'+name+'.c'
        if not all((target,unit) in flags for target in TARGETS):
            raise ValueError(unit)
        eur='../src/overlay002/'+name+'.c'
        if key=='02223d48':
            if Path(unit).read_text().splitlines()[0]!='#include "../../'+eur+'"':
                raise ValueError(unit)
            unit=eur
        files[name]=(eur,unit)
    loc=definitions({p for pair in files.values() for p in pair},set(files))
    libs=[exports(Path('build/direct',target,'libgxpc.a')) for target in TARGETS]
    for name,pair in files.items():
        if not all(lib[name]==1 for lib in libs):
            raise ValueError(name)
        for side,path in enumerate(pair):
            text=Path(path).read_text()
            bounds=span(text,loc[path,name])
            args=parameters(name,text,bounds) if bounds else None
            if not args or '*' not in args[0][0]:
                raise ValueError((path,args))
            if len(args)==1:
                continue
            if side or len(args)!=2 or args[1][0]!='int' or re.search(
                    r'\b'+args[1][1]+r'\b',text[slice(*bounds)]):
                raise ValueError((path,args))
    return frozenset(files)


def single_record(old,new,body,native,providers):
    if (not old or len(old)!=2 or new!=old[:1] or '*' not in old[0][0]
            or old[1][0]!='int'):
        return body,'original'
    first,second=old[0][1],old[1][1]
    result=body
    for target in sorted(providers):
        call=r'\b'+target+r'\s*\(\s*'+first+r'\s*'
        if not re.search(call+r'\)',native):
            continue
        result=re.sub('('+call+r'),\s*'+second+r'\s*\)',r'\1)',result)
    if body==result or re.search(r'\b'+second+r'\b',result):
        return body,'original'
    return result,'unused-forward'


def forward_pointer(name,body,native):
    # Compose with the already checked single-record contract. Keep both
    # calls to DealEffectDamage. Only the unused store disappears.
    rules={
        'Ov002_ResolveChthonianBlast':('Ov002_DestroySlots','card'),
        'Ov002_ResolveAWingbeatOfGiantDragon':('Ov002_ReturnSlotToHand','self'),
        'func_ov002_0222e5e4':('Ov002_RemoveSlotsFromPlay','self'),
    }
    if name not in rules:
        return body,'original'
    fn,first=rules[name]
    cast=fn+'((int)'+first+','
    typed=fn+'('+first+','
    if body.count(cast)!=1 or typed not in native:
        return body,'original'
    text=body.replace(cast,typed)
    if first=='card':
        rhs='Ov002_DealEffectDamage(card, card->side, (unsigned)card->pad[1] >> 1);'
        if (text.count('int result;')!=1 or text.count('result = '+rhs)!=1
                or len(re.findall(r'\bresult\b',text))!=2 or rhs not in native):
            return body,'original'
        text=text.replace('int result;','').replace('result = '+rhs,rhs)
    elif fn=='Ov002_ReturnSlotToHand':
        call='Ov002_StartSlotSelection(self->bit, self->id, (int)func_ov002_0225764c);'
        direct=call.replace('(int)','')
        if text.count(call)!=1 or direct not in native:
            return body,'original'
        text=text.replace(call,direct)
    return text,'unused-forward+pointer'


def typed_owner(old,new,body,native,legacy,src):
    """Restore a private record view behind the native void * entry."""
    if not old or not new or old[1:]!=new[1:] or new[0][0]!='void *':
        return body,'original'
    kind,var=old[0]
    param=new[0][1]
    if re.search(r'\b'+param+r'\b',body):
        return body,'original'
    tag=kind[:-2]
    if re.fullmatch(r'struct \w+ \*',kind):
        definitions=r'\b'+tag+r'\s*\{[^{}#]*\}\s*;'
    elif re.fullmatch(r'\w+ \*',kind):
        definitions=r'\btypedef\s+struct\s*\{[^{}#]*\}\s*'+tag+r'\s*;'
    else:
        return body,'original'
    views=re.findall(definitions,legacy)
    if len(views)!=1 or views!=re.findall(definitions,src):
        return body,'original'
    # Accept a direct assignment only. No casts or adjusted addresses.
    decl=kind+var+' = '+param+';'
    if not native[1:].lstrip().startswith(decl):
        return body,'original'
    prefix=[decl]
    for _,arg in old[1:]:
        discard='(void)'+arg+';'
        if not re.search(r'\b'+arg+r'\b',body) and discard in native:
            prefix.append(discard)
    return '{\n    '+'\n    '.join(prefix)+body[1:],'private-view'


class Batch:
    """Share one definition index and compilation plan between independent contracts.

    Every rule starts at the EUR body. A second applicable rule is a conflict,
    never a reason to take the result nearest to the port.
    """
    prefixes = {'owners':'owner-alias', 'project':'project-', 'started':'started-',
                'capacities':'capacity-', 'names':'prompt-name-', 'sprites':'sprite-owner',
                'relays':'relay-', 'returns':'r0-', 'tables':'tables-',
                'members':'member-view-', 'duel_members':'duel-member-',
                'resolver_views':'resolver-view-', 'counter_views':'counter-view-', 'deck_views':'deck-view-'}

    def __init__(self,args,addr):
        self.active={k for k in self.prefixes if args.batch or getattr(args,k)}
        if not self.active:
            return
        with open('../docs/batches/eur-machine.tsv') as stream:
            prefixes=tuple(self.prefixes[k] for k in self.active)
            self.prior={(r['module'],r['name']) for r in csv.DictReader(stream,delimiter='\t')
                        if r['rule'].startswith(prefixes)}
        path=args.batch or args.returns or args.capacities or args.sprites or args.owners
        rom=path.read_bytes() if path else None
        if 'relays' in self.active:
            import review_relays
            self.relays=review_relays.Relays(addr,EXCLUDED)
        if 'returns' in self.active:
            import review_returns
            review_returns.prove(rom,addr)
        if 'tables' in self.active:
            import review_tables
            review_tables.check()
        if 'owners' in self.active:
            import review_owners
            review_owners.check(rom)
        if 'project' in self.active:
            import review_providers
            self.filters=review_providers.registry(addr,EXCLUDED)
        if 'started' in self.active:
            import review_started
            self.roots=review_started.registry()
        if 'capacities' in self.active:
            import review_capacities
            self.sizes=review_capacities.capacities(rom)
        elif 'sprites' in self.active:
            import review_sprites
            review_sprites.banks(rom)

        if 'names' in self.active:
            import review_names
            review_names.ids()

    def accepts(self,row):
        if not self.active:
            return True
        if row['module']!='overlay002' and self.active <= {'project','names'}:
            return False
        return row['evidence']=='pending' or (row['module'],row['name']) in self.prior

    def retained(self,report):
        # A missing pass must not be hidden by an earlier cumulative report.
        expected = {}
        with open('../docs/batches/eur-machine.tsv') as stream:
            for r in csv.DictReader(stream,delimiter='\t'):
                if (r['module'],r['name']) in self.prior and r['comparison']=='equal/equal':
                    expected[r['module'],r['address'],r['name']]=r['rule']
        found = {}
        for r in report:
            if r['host']==r['win64']=='equal':
                key=r['module'],r['address'],r['name']
                if key in found:
                    raise ValueError(('duplicate',key))
                found[key]=r['variant']
        lost={k:v for k,v in expected.items() if found.get(k)!=v}
        if lost:
            raise ValueError(('missing or changed prior comparisons',lost))
        print(len(expected),'retained,',len(found)-len(expected),'new pairs before archive checks')

    def candidates(self,module,name,src,a,legacy,b,body):
        if module in ("overlay008","overlay009","overlay020","overlay021") and "counter_views" in self.active:
            import review_counter_views
            result,key=review_counter_views.candidate(name,body,parameters(name,src,a),legacy)
            if key!='original':
                yield result,key
        if module=="overlay006" and "deck_views" in self.active:
            import review_deck_views
            result,key=review_deck_views.candidate(name,body,parameters(name,src,a),legacy)
            if key!='original':
                yield result,key
        if module=="overlay002" and "resolver_views" in self.active:
            import review_resolver_views
            result,key=review_resolver_views.candidate(name,body,parameters(name,src,a),legacy)
            if key!='original':
                yield result,key
        if module=="overlay002" and "duel_members" in self.active:
            import review_duel_members
            adapted,_=adapt(name,src,a,legacy,b,body,True)
            result,key=review_duel_members.candidate(name,adapted,parameters(name,src,a),legacy)
            if key!='original':
                yield result,key
        if module=="overlay002" and "members" in self.active:
            import review_member_views
            adapted,_=adapt(name,src,a,legacy,b,body,True)
            result,key=review_member_views.candidate(name,adapted,parameters(name,src,a),legacy)
            if key!='original':
                yield result,key
        if module=="overlay002" and "relays" in self.active:
            adapted,rule=adapt(name,src,a,legacy,b,body,True)
            result,key=self.relays.rewrite(name,adapted,parameters(name,src,a),src[:a[0]])
            if key!='original':
                yield result,key+('+'+rule if rule!='original' else '')
        if module=="overlay002" and "returns" in self.active:
            import review_returns
            yield review_returns.rewrite(name,body,legacy,src)
        if 'tables' in self.active:
            import review_tables
            yield review_tables.rewrite(module,name,body,src)
        if module=='overlay002':
            if 'names' in self.active:
                import review_names
                yield review_names.rewrite(*adapt(name,src,a,legacy,b,body,True))
            if 'project' in self.active:
                import review_project
                yield review_project.rewrite(name,body,legacy,src,self.filters,layout_pass)
        if 'capacities' in self.active:
            import review_capacities
            yield review_capacities.rewrite(module,body,self.sizes)
        if 'started' in self.active:
            import review_started
            yield review_started.rewrite(module,body,self.roots)
        if 'owners' in self.active:
            import review_owners
            yield review_owners.rewrite(body,module)
        if 'sprites' in self.active:
            import review_sprites
            yield review_sprites.rewrite(body,module)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('out', type=Path)
    parser.add_argument('-j', type=int, default=3, choices=range(1,5))
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--duel-fields',action='store_true')
    mode.add_argument('--duel-words',action='store_true')
    mode.add_argument('--scene-ports',action='store_true')
    mode.add_argument('--script-ports',action='store_true')
    mode.add_argument('--spare',action='store_true')
    mode.add_argument('--combined',type=Path)
    mode.add_argument('--dispatch',type=Path)
    mode.add_argument('--refresh-original', nargs='+', help='rebuild named original-body proofs after a neighbouring function changed')
    mode.add_argument('--counter-views',action='store_true')
    mode.add_argument('--deck-views',action='store_true')
    mode.add_argument('--resolver-views',action='store_true')
    mode.add_argument('--duel-members',action='store_true')
    mode.add_argument('--members',action='store_true')
    mode.add_argument('--relays',action='store_true')
    mode.add_argument('--returns',type=Path)
    mode.add_argument('--tables',action='store_true')
    mode.add_argument('--batch',type=Path,help='shared audit of sprite, owner, menu, script and prompt contracts')
    mode.add_argument('--sprites',type=Path)
    mode.add_argument('--owners',type=Path)
    mode.add_argument('--project',action='store_true')
    mode.add_argument('--started',action='store_true')
    mode.add_argument('--capacities',type=Path)
    mode.add_argument('--names',action='store_true')
    mode.add_argument('--ui',action='store_true')
    mode.add_argument('--lesson-ui',type=Path)
    mode.add_argument('--arena',action='store_true')
    mode.add_argument('--providers',action='store_true')
    mode.add_argument('--selection',action='store_true')
    mode.add_argument('--row-addresses',action='store_true')
    mode.add_argument('--reuse',action='store_true')
    mode.add_argument('--typed-owner',action='store_true')
    mode.add_argument('--forward-pointer',action='store_true')
    mode.add_argument('--single-record',action='store_true')
    mode.add_argument('--bindings',action='store_true')
    mode.add_argument('--locals',type=Path,nargs='+',help='earlier audit directories')
    mode.add_argument('--signed', type=Path, help='raw audit report with sign diagnostics')
    mode.add_argument('--layouts',action='store_true')
    mode.add_argument('--contracts',action='store_true')
    mode.add_argument('--refresh-mail', action='store_true',
                      help='refresh only existing mail-owner proofs in the shared scene unit')
    mode.add_argument('--adapt',action='store_true')
    parser.add_argument('--limit',type=int)
    args = parser.parse_args()
    args.out.resolve().relative_to(Path('build').resolve())
    args.out.mkdir()
    start = time.monotonic()
    addr = addresses()
    flags = production_flags()
    if args.scene_ports:
        import review_scene_ports
        review_scene_ports.check()
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_ports={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                         if r['rule'].startswith('scene-')}
    if args.script_ports:
        import review_script_ports
        labels=review_script_ports.registry()
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_script_ports={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                         if r['rule'].startswith('script-')}
    if args.spare:
        import review_spare
        spares=review_spare.registry(flags,TARGETS,span,parameters)
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_spare={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                         if r['rule'].startswith('spare-register')}
    if args.dispatch or args.combined:
        import review_dispatch, review_providers, review_combined
        dispatch_contracts=review_providers.registry(addr,EXCLUDED)
        domains=review_dispatch.registry(args.dispatch or args.combined,addr)
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_dispatch={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                         if r['rule'].startswith('combined-' if args.combined else 'dispatch-')}
    batch_rules=Batch(args,addr)
    if args.lesson_ui:
        import review_lesson_ui
        shared=review_lesson_ui.approved(flags,TARGETS,args.lesson_ui)
    if args.ui:
        import review_shared_ui
        shared=review_shared_ui.approved(flags,TARGETS)
        print(len(shared),'shared overlay providers')
    if args.arena:
        import review_arena
        arena=review_arena.aliases()
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_arena={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                         if r['rule'].split('+')[0] in ('eur-arena','slot-byte-cursor')}
    if args.providers:
        import review_providers
        contracts=review_providers.registry(addr,EXCLUDED)
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior_providers={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                             if set(r['rule'].split('+')) & review_providers.RULES}
    if args.reuse or args.selection or args.row_addresses:
        import review_reuse
        leaves=review_reuse.providers(flags,TARGETS,span,parameters)
    if args.single_record or args.forward_pointer:
        providers = single_record_providers(flags)
    with open('../docs/batches/eur-review.tsv') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    if args.signed:
        with args.signed.open() as stream:
            sign_cases = {r['name'] for r in csv.DictReader(stream,delimiter='\t')
                          if 'sign-compare' in (r['win64_detail'] or '') and r['variant']=='original'}
        rows = [r for r in rows if r['name'] in sign_cases]
    if args.locals:
        dead = {}
        for folder in args.locals:
            with (folder/'report.tsv').open() as stream:
                for prior in csv.DictReader(stream,delimiter='\t'):
                    if 'unused-variable' in (prior['win64_detail'] or ''):
                        dead[prior['name']] = folder, prior['variant']
        rows = [r for r in rows if r['name'] in dead]
    jobs = defaultdict(list)
    if args.lesson_ui:
        rows=[r for r in rows if r['module']=='overlay010' and r['name'] in review_lesson_ui.NAMES]
    if args.refresh_mail:
        with open('../docs/batches/eur-machine.tsv') as stream:
            prior={r['name'] for r in csv.DictReader(stream,delimiter='\t')
                   if r['module']=='overlay015' and r['comparison']=='equal/equal'
                   and r['rule'] in ('mail-owner','unused+mail-owner')}
        rows=[r for r in rows if r['name'] in prior and r['evidence']=='machine'
              and r['native']=='native/pc/list/scene.c' and r['module']=='overlay015']
        if not rows:
            raise ValueError('no existing mail-owner proofs')
        args.contracts=True
    if args.refresh_original:
        with open('../docs/batches/eur-machine.tsv') as stream:
            permitted = {r['name'] for r in csv.DictReader(stream, delimiter='\t')
                         if r['rule']=='original' and r['comparison']=='equal/equal'}
        if set(args.refresh_original)-permitted:
            raise ValueError('refresh requires an existing original-body proof')
        rows=[r for r in rows if r['name'] in args.refresh_original and r['evidence']=='machine']
    for row in rows:
        if args.scene_ports and row['evidence']!='pending' and row['name'] not in prior_ports:
            continue
        if args.script_ports and row['evidence']!='pending' and row['name'] not in prior_script_ports:
            continue
        if args.spare and (row['module']!='overlay002' or (row['evidence']!='pending' and row['name'] not in prior_spare)):
            continue
        if (args.dispatch or args.combined) and (row['module']!='overlay002' or (row['evidence']!='pending' and row['name'] not in prior_dispatch)):
            continue
        if not batch_rules.accepts(row):
            continue
        if args.ui and row['module'] not in ('overlay010','overlay015'):
            continue
        if args.arena and (row['module']!='overlay002' or
                           (row['evidence']!='pending' and row['name'] not in prior_arena)):
            continue
        if args.providers and (row['module']!='overlay002' or
                               (row['evidence']!='pending' and row['name'] not in prior_providers)):
            continue
        if row['evidence'] not in ('pending','machine') or Path(row['native']).name in EXCLUDED:
            continue
        jobs[row['native']].append(row)
    paths = {'../'+row[key] for group in jobs.values() for row in group for key in ('eur','native')}
    loc = definitions(paths, {r['name'] for r in rows})
    def work(pair):
        unit, group = pair
        results = []
        context = Path('..',unit)
        src = context.read_text()
        baseline = {}
        for r in group:
            name, module = r['name'], r['module']
            address = addr[module,name]
            row = [module, ','.join(address),name,unit]
            results.append(row)
            if len(address)!=1 or context.suffix!='.c':
                row.extend(['scope']*2)
                continue
            legacy = Path('..',r['eur']).read_text()
            a = span(src,loc['../'+unit,name])
            b = span(legacy,loc['../'+r['eur'],name])
            if not a or not b:
                row.extend(['ambiguous']*2)
                continue
            unitpath = str(context.relative_to('../native'))
            if any((target,unitpath) not in flags for target in TARGETS):
                row.extend(['no-plan']*2)
                continue
            body = legacy[slice(*b)]
            if body == src[slice(*a)]:
                row.extend(['unchanged']*2)
                continue
            variant = 'original'
            if batch_rules.active:
                hits=[(candidate,rule) for candidate,rule in
                      batch_rules.candidates(module,name,src,a,legacy,b,body) if rule!='original']
                if len(hits)!=1:
                    row.extend(['conflict' if hits else 'no-rule']*2)
                    continue
                [(body,variant)]=hits
            elif args.combined:
                body,pointer=adapt(name,src,a,legacy,b,body,True)
                body,variant=review_combined.rewrite(name,body,legacy,src,domains,dispatch_contracts,pointer)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.dispatch:
                body,variant=review_dispatch.rewrite(name,body,legacy,src,domains,dispatch_contracts)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.spare:
                body,variant=review_spare.rewrite(body,parameters(name,legacy,b),parameters(name,src,a),spares)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.script_ports:
                body,variant=review_script_ports.rewrite(module,body,labels)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.scene_ports:
                body,variant=review_scene_ports.rewrite(module,body,name)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.lesson_ui:
                body,variant=review_lesson_ui.rewrite(name,body,shared)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.ui:
                if module=='overlay010':
                    body,variant=review_shared_ui.rewrite(body,shared)
                elif name in ('Ov015_AddButtonSprite','Ov015_AddScrollBarSprite'):
                    body,variant=review_shared_ui.sprite(body)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.arena:
                body,_=adapt(name,src,a,legacy,b,body)
                body,variant=review_arena.rewrite(body,legacy,arena,src)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.providers:
                body,variant=review_providers.rewrite(body,*contracts,native=src[slice(*a)])
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.reuse or args.selection or args.row_addresses:
                if module!='overlay002':
                    row.extend(['no-rule']*2)
                    continue
                rule=review_reuse.selection if args.selection else review_reuse.derive
                if args.row_addresses:
                    rule=review_reuse.row_addresses
                body,variant=rule(name,parameters(name,legacy,b),parameters(name,src,a),body,leaves)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.typed_owner:
                body,variant=typed_owner(parameters(name,legacy,b),parameters(name,src,a),
                                         body,src[slice(*a)],legacy,src)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.single_record or args.forward_pointer:
                body, variant = single_record(parameters(name,legacy,b),parameters(name,src,a),
                                              body,src[slice(*a)],providers)
                if args.forward_pointer and variant!='original':
                    body,variant=forward_pointer(name,body,src[slice(*a)])
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.duel_words:
                body, variant = duel_words(name,body,legacy)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
                body, extra = adapt(name,src,a,legacy,b,body)
                if extra!='original':
                    variant+='+'+extra
            elif args.duel_fields:
                body, variant = duel_fields(name,body,legacy)
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.bindings:
                body, variant = bindings(name,body,src[slice(*a)])
                if variant=='original':
                    row.extend(['no-rule']*2)
                    continue
            elif args.locals:
                root, previous = dead[name]
                if previous!='original':
                    body, variant = adapt(name,src,a,legacy,b,body,'trigger-pointer' in previous)
                prior = root/(module+'-'+name)
                if variant!=previous or (prior/context.name).read_text()!=src[:a[0]]+body+src[a[1]:]:
                    raise ValueError(name)
                body = review_unused.remove(body,review_unused.unused(prior))
                if not body:
                    row.extend(['no-rule']*2)
                    continue
                variant = 'dead-local' if variant=='original' else variant+'+dead-local'
            elif args.layouts:
                if module != 'overlay002':
                    row.extend(['no-rule']*2)
                    continue
                body, variant = adapt(name,src,a,legacy,b,body,True)
                body, count = layout_pass(legacy,body,src)
                if not count:
                    row.extend(['no-rule']*2)
                    continue
                variant = 'duel-word' if variant=='original' else variant+'+duel-word'
            elif args.adapt or args.contracts:
                body, variant = adapt(name,src,a,legacy,b,body,args.contracts)
                if variant == 'original':
                    row.extend(['no-rule']*2)
                    continue
            candidate = src[:a[0]]+body+src[a[1]:]
            folder = args.out / (module+'-'+name)
            folder.mkdir()
            path = folder / context.name
            if args.arena and variant=='eur-arena' and 'unsigned int' in body:
                start=len(src[:a[0]].encode())
                fixed=review_signed.rewrite(name,path,candidate,context.parent,
                    flags['win64',unitpath],start,start+len(body.encode()))
                if fixed and fixed!=candidate:
                    candidate=fixed
                    variant+='+implicit-unsigned'
            if args.signed:
                start = len(src[:a[0]].encode())
                candidate = review_signed.rewrite(name,path,candidate,context.parent,
                    flags['win64',unitpath],start,start+len(body.encode()))
                if not candidate:
                    row.extend(['no-rule']*2)
                    continue
                variant = 'implicit-unsigned'
            statuses, details = [], []
            for target in TARGETS:
                if target not in baseline:
                    baseline[target] = build(path,target,'native',folder,src,context.parent,flags[target,unitpath])
                base, err = baseline[target]
                if not base:
                    statuses.append('baseline')
                    details.append(err)
                    continue
                new, err = build(path,target,'eur',folder,candidate,context.parent,flags[target,unitpath])
                if new:
                    status, detail = compare(base,new)
                else:
                    status, detail = 'compile',err
                statuses.append(status)
                details.append(detail)
            row.extend(statuses+details+[variant])
        return results

    counts = Counter()
    with (args.out/'report.tsv').open('w') as stream, ThreadPoolExecutor(args.j) as pool:
        out = csv.writer(stream,delimiter='\t',lineterminator='\n')
        out.writerow('module address name unit host win64 host_detail win64_detail variant'.split())
        for batch in pool.map(work,list(jobs.items())[:args.limit]):
            for row in batch:
                out.writerow(row)
                counts[tuple(row[4:6])]+=1
            stream.flush()
    if args.batch and not args.limit:
        with (args.out/'report.tsv').open() as stream:
            batch_rules.retained(csv.DictReader(stream,delimiter='\t'))
    print(sum(counts.values()),'functions',round(time.monotonic()-start,1),'s',counts)


if __name__ == '__main__':
    main()
