"""Offline ABI check for the versioned resolver registry. No C generation."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import re
import subprocess
import tempfile
from closure import read_objects


def source(obj):
    return Path(Path(obj).with_suffix('.d').read_text().replace('\\\n', ' ').split()[1])


def signatures(path, target):
    cc = [os.environ['ZIG'], 'cc']
    if target == 'win64':
        cc += ['-target', 'x86_64-windows-gnu']
    args = ['-S', '-emit-llvm', '-O0', '-std=c11', '-DGX_DIRECT', '-I.', '-Ipc',
            '-I../include', '-I../libs/nitro/include', str(path)]
    with tempfile.TemporaryDirectory(dir='build') as folder:
        out = Path(folder) / 'unit.ll'
        subprocess.run(cc + args + ['-o', out], check=True)
        text = out.read_text()
    functions = {}
    for line in text.splitlines():
        # The target predicate table is data. Check both the array type
        # and the full set of 189 non-null native function references.
        if line.startswith('@pc_slot_tests = '):
            if 'constant [190 x ptr]' not in line:
                raise ValueError((path, 'unexpected target table type'))
            if 'external ' in line:
                functions['pc_slot_tests'] = ('declare', 'PcFit[190]')
            else:
                refs = re.findall(r'ptr @(\w+)', line)
                if len(refs) != 189 or len(set(refs)) != 189 or line.count('ptr null') != 1:
                    raise ValueError((path, 'invalid target predicates'))
                functions['pc_slot_tests'] = ('define', 'PcFit[190]')
            continue
        m = re.match(r'^(define|declare) (.*?)@(\w+)\(([^)]*)\)', line)
        if not m:
            continue
        kind, result, name, params = m.groups()
        values = tuple(p.strip().split()[0] for p in params.split(',') if p.strip())
        functions[name] = (kind, result.split()[-1], *values)
    return functions


def archive_objects(target, base):
    # GNU ar loses the directory prefix. Multiple legitimate units have
    # identical basenames, and incremental builds may leave stale copies.
    # Ask Make for complete paths in link order, then check every byte.
    rule = 'audit-paths:\n\t@$(info $(objects_' + target + ')):\n'
    paths = subprocess.check_output(
        ['make', '-s', '--no-print-directory', '-f', 'pc.mk', '-f', '-', 'audit-paths'],
        input=rule, text=True).split()
    objects = list(dict.fromkeys(paths))  # Make's $^ discards repeated paths.
    archive = base/'libgxpc.a'
    members = subprocess.check_output(['ar', 'tO', archive], text=True).splitlines()
    with archive.open('rb') as stream:
        for obj, line in zip(objects, members, strict=True):
            name, offset = line.rsplit(None, 1)
            stream.seek(int(offset, 16) - 12)
            size = int(stream.read(10))
            if (Path(obj).name != name or stream.read(2) != b'`\n' or
                    stream.read(size) != Path(obj).read_bytes()):
                raise ValueError((archive, obj, 'rebuild archive before audit'))
    return objects


def audit(target, names, chain):
    base = Path('build/direct') / target
    objects = archive_objects(target, base)
    providers, uses = read_objects(objects)
    selected = {str(base/'resolve'/(name+'.o')) for name in names}
    support = """
    links/destroy
    links/func_ov002_021d7c88 links/func_ov002_021df2c4 links/func_ov002_021f6940
    links/func_ov002_0220b7ac func_ov002_0220bcdc
    links/func_ov002_021f82b8 links/func_ov002_022423dc links/func_ov002_022410f0
    links/func_ov002_02240ee4 func_ov002_02240efc func_ov002_02240f44
    links/func_ov002_02240a10 links/func_ov002_022420ec links/func_ov002_02243508
    links/func_ov002_021f8a14 links/func_ov002_021f9624
    links/func_ov002_02243d28
    func_ov002_0223fd74 func_ov002_02244e24 func_ov002_021fa0ec func_ov002_0220cdd4
    links/func_ov002_0223e1b4 links/func_ov002_02244cd8 links/func_ov002_0220898c
    func_ov002_0226ae30 func_ov002_0226ae50 func_ov002_021ae70c func_ov002_0226aea8
    Ov002_RemoveDeckTopFromPlay Ov002_SendSlotsWithoutSourceId
    func_ov002_0226b158 func_ov002_021d8770 links/func_ov002_02244b08
    links/func_ov002_0228df3c links/func_ov002_0228c700 links/func_ov002_0228c81c
    links/func_ov002_0228d9ec links/func_ov002_0228da54 func_ov002_0228db98 func_ov002_0228d898
    func_ov002_0223de04
    links/func_ov002_0223e21c links/func_ov002_0223f5b4
    links/target_write Ov002_AddTarget func_ov002_021d86fc
    Ov002_FlipCardByEffect Ov002_QueueFlipCardDisplay Ov002_QueueFlipDeckTopDisplay
    func_ov002_021ae78c activate/func_ov002_02247ad8
    func_ov002_02210bf0
    Ov002_QueueMoveCopyRemovedToDeck links/Ov002_DestroyDeckCard links/Ov002_DestroyExtraDeckCard
    links/Ov002_PlaceDeckCardById Ov002_QueueMoveCardFromSlotToDeckInBattle Ov002_QueueRemoveFromPlayByGraveCopyWithFlags
    links/func_ov002_021ae6a4 links/func_ov002_021afffc links/func_ov002_021d7ee4
    links/func_ov002_021d8010 links/func_ov002_021ea2b4 links/func_ov002_021f1e94
    links/func_ov002_02221ab8 func_ov002_0225792c func_ov002_0226af58
    func_ov002_0226b174 links/effect_filters
    links/Ov002_ChangeEquipTarget
    func_ov002_021d873c func_ov002_021e7584 func_ov002_0226ad24
    func_ov002_0226afd0 func_ov002_0226b1b4 func_ov002_0226b298
    Ov002_QueueMoveCopyToSlotWithEffects func_ov002_021afba0
    func_ov002_0226b274 func_ov002_0226ada4 func_ov002_0226b13c
    Ov002_QueueSwapDecksAndGraves func_ov002_0227b960 func_ov002_02290c9c
    func_ov002_021ba654 func_ov002_02281c90
    Ov002_QueueRemoveSlotEffectForCopy
    Ov002_QueueAddSlotEffectForCopy Ov002_QueueMoveCopyRemovedToGrave Ov002_QueueReorderDeckCardFromList
    Ov002_RemoveSlotAndKeepEffects func_ov002_021c9dac func_ov002_021d6c98
    func_ov002_0220e594 func_ov002_0226af78
    links/destroy_slot Ov002_TryDestroySlot func_ov002_0220e518
    links/slot_selection links/func_ov002_0228fa1c func_ov002_0228de58
    Ov002_CountMonstersInDeck Ov002_CountOwnedOnFieldAndInGrave Ov002_QueueRemoveFromPlayByDeckId
    Ov002_QueueRemoveFromPlayInBattleBuffer Ov002_QueueRemoveFromPlayOrSendToGrave
    links/Ov002_QueueMoveCopyDeckToGrave links/Ov002_QueueMoveCopyDeckToHand
    func_ov002_021ba748 func_ov002_021e16a4 links/transfer
    Ov002_QueueMoveCopyHandToDeck func_ov002_0220e650 func_ov002_0226aef0 func_ov002_0226afb4
    links/Ov002_GetGravePositionByWord links/func_ov002_021d7d0c links/func_ov002_021d5d48 links/return_slots
    Ov002_QueueMoveCopyGraveToDeck Ov002_QueueRemoveFromPlayByDeckCopy
    Ov002_QueueShowTargetAtDeckTop Ov002_QueueSwapSlots
    func_ov002_021ae680 func_ov002_021d8840 func_ov002_0226af94 func_ov002_0226aff0
    func_ov002_0226b0b0 func_ov002_0226b0f0 func_ov002_0226b11c
    func_ov002_0226b194 func_ov002_0226b204
    func_ov002_0226b0d0 life_effect
    """.split()
    helpers = {str(base/(name+'.o')) for name in support}
    if not helpers.issubset(objects):
        raise ValueError('resolver helper not built in ' + target)
    if not selected.issubset(objects):
        raise ValueError('registry not built in ' + target)
    symbols = subprocess.check_output(['nm', '-g', '-P', base/'duel_storage.o'], text=True)
    bss = {s[0]: int(s[2], 16) for s in map(str.split, symbols.splitlines()) if s[1] == 'B'}
    duel = bss['data_ov002_022cf16c']
    aliases = {'data_ov002_022cd744': bss['data_ov002_022cd73c'] + 8,
               'data_ov002_022cd73c': bss['data_ov002_022cd744'] - 8,
               'data_ov002_022cd524': bss['gOv002_Battle'] + 0x130,
               'data_ov002_022cf1ac': duel + 0x40,
               'data_ov002_022ce884': bss['data_ov002_022ce288'] + 0x5fc,
               'gOv002_Battle': bss['data_ov002_022cd524'] - 0x130,
               'data_ov002_022cdc78': bss['data_ov002_022ce288'] - 0x610,
               'data_ov002_022cdc88': bss['data_ov002_022ce288'] - 0x600,
               'data_ov002_022cf26c': duel + 0x100, 'data_ov002_022cf288': duel + 0x11c,
               'data_ov002_022d0e6c': duel + 0x1d00,
               'data_ov002_022d0250': duel + 0x10e4,
               'gOv002_SavedBattleSlots': bss['gOv002_Battle'] + 0xc4,
               'data_ov002_022cd42c': bss['gOv002_Battle'] + 56,
               'data_ov002_022cd424': bss['gOv002_Battle'] + 48,
               'gOv002_BattleSides': bss['gOv002_Battle'] + 44,
               'gOv002_Battle': bss['gOv002_BattleSides'] - 44,
               'data_ov002_022ce288': bss['data_ov002_022ce720'] - 0x498,
               'data_ov002_022ce720': bss['data_ov002_022ce288'] + 0x498,
               'data_ov002_022d0f0c': duel + 0x1da0,
               'data_ov002_022ce588': bss['data_ov002_022ce288'] + 32 * 24,
               'data_ov002_022ce088': bss['data_ov002_022cdc78'] + 0x410,
               'data_ov002_022cd300': bss['data_ov002_022cd31c'] - 0x1c,
               'data_ov002_022cf1a4': duel + 0x38, 'data_ov002_022cf1a8': duel + 0x3c,
               'data_ov002_022cf1a2': duel + 0x36,
               'data_ov002_022cf180': duel + 0x14,
               'data_ov002_022cf16c': duel, 'data_ov002_022cf178': duel + 12,
               'data_ov002_022cf17c': duel + 16, 'data_ov002_022d016c': duel + 0x1000}
    if bss['data_ov002_022cd708'] != bss['data_ov002_022cd524'] + 0x1e4:
        raise ValueError((target, 'AI target score layout'))
    callers = selected | helpers
    needs = set().union(*(uses[obj] for obj in callers))
    # DR01 contains three fusion IDs, four HERO Flash costs and three token arrays.
    records = subprocess.check_output(['nm', '-g', '-P', base/'records.o'], text=True)
    layout = {s[0]: int(s[2], 16) for s in map(str.split, records.splitlines()) if s[1] == 'B'}
    for suffix, offset in [('120', 64), ('12c', 76), ('13c', 92), ('144', 100), ('154', 116), ('160', 128)]:
        label = 'data_ov002_022be' + suffix
        if layout[label] != layout['duel_records'] + offset or label in bss:
            raise ValueError((target, label, 'unexpected record span'))
        bss[label] = layout[label]
        aliases[label] = layout['duel_records'] + offset
    paths = {source(obj) for obj in callers}
    owners = {}
    for name in needs:
        if name.startswith(('__stack_chk_', '__imp_')):
            continue
        if name == 'abort' and not providers[name]:
            continue  # Checked below against the C runtime prototype.
        if name == 'memcpy' and not providers[name]:
            # GCC lowers the halfword staging loop to libc at -O2.
            sources = {source(obj) for obj in callers if name in uses[obj]}
            if sources != {Path('../src/overlay002/func_ov002_0226b1b4.c')}:
                raise ValueError((target, name, sources))
            continue
        if len(providers[name]) != 1:
            raise ValueError((target, name, providers[name]))
        obj, = providers[name]
        if name.startswith(('data_ov002_', 'gOv002_')):
            if name not in aliases or bss.get(name) != aliases[name]:
                raise ValueError((target, name, 'unchecked data layout'))
            continue
        owners[name] = source(obj)
        paths.add(owners[name])
    with ThreadPoolExecutor(3) as pool:
        ir = dict(zip(sorted(paths), pool.map(lambda p: signatures(p, target), sorted(paths))))
    count = 0
    for obj in sorted(callers):
        unit = ir[source(obj)]
        name = Path(obj).stem
        signature = ('define', 'i32', 'ptr') + (('ptr',) if name in chain else ())
        if obj in selected and unit.get('pc_call_' + name) != signature:
            raise ValueError((target, name, 'bad adapter'))
        if 'abort' in uses[obj] and unit.get('abort') != ('declare', 'void'):
            raise ValueError((target, name, 'bad abort declaration'))
        if 'memcpy' in uses[obj] and 'memcpy' in unit:
            raise ValueError((target, name, 'unexpected explicit memcpy in unoptimized IR'))
        for fn in sorted(uses[obj] & owners.keys()):
            declaration = unit.get(fn)
            definition = ir[owners[fn]].get(fn)
            if not declaration or not definition or definition[0] != 'define' or declaration[1:] != definition[1:]:
                raise ValueError((target, name, fn, declaration, definition))
            if fn == 'pc_slot_tests':
                if declaration != ('declare', 'PcFit[190]') or owners[fn] != Path('pc/effects/filters.c'):
                    raise ValueError((target, name, fn, 'invalid predicate binding'))
            else:
                count += 1
    print(target, len(names), 'adapters,', len(helpers), 'helpers,',
          len(owners), 'providers,', count, 'call boundaries')


def check_coverage(rows, callbacks, pairs, bound):
    """Report each gap and reject losses even when totals stay unchanged."""
    expected = set(rows) - {'None'}
    if len(rows) != 1706 or len(expected) != 608 or callbacks != expected:
        raise ValueError(('resolver census', expected - callbacks, callbacks - expected))
    pending = {'Start': {'Ov002_StartCocoonOfEvolution'},
               'Choose': {'func_ov002_02242570'}}
    for index, role in enumerate(('Start', 'Choose')):
        required = {pair[index] for pair in pairs}
        missing = required - bound[role]
        for name in sorted(missing):
            print('unbound', role, name)
        if missing - pending[role]:
            raise ValueError((role, 'lost callbacks', missing - pending[role]))


if __name__ == '__main__':
    registry = Path('pc/resolve/registry.inc').read_text()
    names = re.findall(r'^GX_RESOLVE\((\w+)\)$', registry, re.M)
    chain = re.findall(r'^GX_CHAIN\((\w+)\)$', registry, re.M)
    names.extend(chain)
    phases = re.findall(r'^GX_PHASE\((Start|Choose), (\w+)\)$',
                        Path('pc/resolve/phases.inc').read_text(), re.M)
    prior = re.findall(r'^GX_PREVIOUS\((\w+)\)$', Path('pc/resolve/phases.inc').read_text(), re.M)
    phases.extend(('Start', name) for name in prior)
    chain.extend(prior)
    linked = re.findall(r'^GX_CHOICE_LINK\((\w+)\)$', Path('pc/resolve/phases.inc').read_text(), re.M)
    phases.extend(('Choose', name) for name in linked)
    chain.extend(linked)
    adapters = names + [name for role, name in phases]
    if not names or sorted(adapters) != sorted(p.stem for p in Path('pc/resolve').glob('*.c')):
        raise ValueError('invalid or duplicate registry entry')
    rows = re.findall(r'\{ 0x[0-9a-f]+, Resolve_(\w+),', Path('pc/effects/catalog.c').read_text())
    dispatch = set(re.findall(r'case Resolve_(\w+):', Path('pc/links/dispatch.c').read_text()))
    if set(names) & dispatch or set(names) - set(rows):
        raise ValueError('duplicate or unknown callback')
    print(len(dispatch | set(names)), 'callbacks,', sum(r in names for r in rows), 'registry rows')
    catalog = Path('pc/effects/catalog.c').read_text()
    for role, name in phases:
        if not re.search(r'\b' + role + '_' + name + r'\b', catalog):
            raise ValueError((role, name, 'unknown phase callback'))
    print(len(phases), 'phase adapters')
    # Count dispatch coverage separately from behavior. A missing phase
    # in the EUR record is intentional and requires no callback.
    code = Path('pc/links/dispatch.c').read_text()
    pairs = re.findall(r'\bStart_(\w+), Choose_(\w+) ', catalog)
    if len(pairs) != 1706:
        raise ValueError('incomplete EUR phase census')
    bound = {'Start': set(re.findall(r'e->start == Start_(\w+)', code)),
             'Choose': set(re.findall(r'case Choose_(\w+):', code))}
    for role, name in phases:
        if name in bound[role]:
            raise ValueError((role, name, 'duplicate binding'))
        bound[role].add(name)
    for index, role in enumerate(('Start', 'Choose')):
        required = {pair[index] for pair in pairs}
        if 'None' not in bound[role] or not bound[role] <= required:
            raise ValueError((role, 'invalid bindings'))
        print(role, len(bound[role]) - 1, 'of', len(required) - 1)
    check_coverage(rows, dispatch | set(names), pairs, bound)
    print(sum(a in bound['Start'] and b in bound['Choose'] for a, b in pairs),
          'of', len(pairs), 'rows with both phases covered')
    for target in ('host', 'win64'):
        audit(target, adapters, chain)
