"""Recompute per-root candidate sets. Historical objects are only read with nm."""
from collections import Counter
from pathlib import Path
import re
import sys
from closure import RUNTIME, history, inventory, read_objects


def classify(root, sources, tags, original, imports, direct, risks):
    pending = [root]
    seen, flags, need = set(), set(), set()
    while pending:
        name = pending.pop()
        if name in RUNTIME or name.startswith(('__imp_', '__chkstk', '__mingw_', '__stack_chk_')):
            continue
        if name in direct:
            if len(direct[name]) != 1:
                flags.add('ambiguous')
            need.add(name)
            continue
        if len(original[name]) != 1:
            flags.add('missing' if not original[name] else 'ambiguous')
            continue
        obj, = original[name]
        if obj in seen:
            continue
        seen.add(obj)
        flags.update(tags[obj])
        flags.update(risks[sources[obj]])
        pending.extend(imports[obj])
    if root in direct and len(direct[root]) == 1:
        category = 'export'
    elif not original[root]:
        category = 'absent'
    elif 'missing' in flags:
        category = 'missing'
    elif flags:
        category = 'risk'
    else:
        category = 'single' if len(seen) == 1 else 'multi'
    return category, seen, need, flags


if __name__ == '__main__':
    sources, tags = history(Path('build/raw34'))
    original, imports = read_objects(sorted(sources))
    direct, _ = read_objects(['build/direct/win64/libgxpc.a'])
    risks, defs = inventory(Path('build/ast-review/inventory.tsv'))
    catalog = Path('pc/effects/catalog.c').read_text()
    role = sys.argv[1] if len(sys.argv) > 1 else 'Resolve'
    expected = {'Resolve': 608, 'Start': 125, 'Choose': 74}
    if role not in expected:
        raise ValueError('unknown callback role')
    roots = sorted(set(re.findall(r'\b' + role + r'_(\w+)\b', catalog)) - {'None'})
    if len(roots) != expected[role]:
        raise ValueError('unexpected EUR table')
    status = Counter()
    for root in roots:
        category, seen, need, flags = classify(root, sources, tags, original, imports, direct, risks)
        status[category] += 1
        print(category, root, ','.join(sorted(sources[o] for o in seen)), ','.join(sorted(need)),
              ';'.join(sorted(defs[root])), ','.join(sorted(flags)), sep='\t')
    print(status, file=sys.stderr)
