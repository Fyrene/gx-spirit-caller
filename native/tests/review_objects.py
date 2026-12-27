"""Offline EUR substitutions. No production files or game objects are written.
From native, with CC and WINCC set, run with an unused directory below build.
"""
import argparse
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('out', type=Path)
    parser.add_argument('-j', type=int, default=3, choices=range(1,5))
    parser.add_argument('--contracts',action='store_true')
    parser.add_argument('--adapt',action='store_true')
    parser.add_argument('--limit',type=int)
    args = parser.parse_args()
    args.out.resolve().relative_to(Path('build').resolve())
    args.out.mkdir()
    start = time.monotonic()
    addr = addresses()
    flags = production_flags()
    with open('../docs/batches/eur-review.tsv') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    jobs = defaultdict(list)
    for row in rows:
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
            if args.adapt or args.contracts:
                body, variant = adapt(name,src,a,legacy,b,body,args.contracts)
                if variant == 'original':
                    row.extend(['no-rule']*2)
                    continue
            candidate = src[:a[0]]+body+src[a[1]:]
            folder = args.out / (module+'-'+name)
            folder.mkdir()
            path = folder / context.name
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
    print(sum(counts.values()),'functions',round(time.monotonic()-start,1),'s',counts)


if __name__ == '__main__':
    main()
