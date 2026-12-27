"""Offline local declaration audit. Both compilers must agree by name."""
import re
from review_inventory import token


def unused(folder):
    results = []
    for target in ('host','win64'):
        path = folder / (target+'-eur.log')
        if not path.is_file():
            return set()
        names = []
        for line in path.read_text().splitlines():
            if 'error:' not in line:
                continue
            match = re.search(r"error: unused variable [‘'](\w+)[’'] .*unused-variable\]",line)
            if not match:
                return set()
            names.append(match[1])
        if len(set(names)) != len(names):
            return set()
        results.append(set(names))
    return results[0] if results[0]==results[1] else set()


def remove(body, names):
    # No initializers, arrays, function pointers, storage classes, volatile
    # or mixed pointer declarators. Never erase a write to a dead local.
    simple = r'(?:unsigned int|int|u16|u32|char)'
    pointer = r'(?:struct \w+|SavedPack|char|u32)'
    declaration = re.compile(r'^([ \t]*)(?:('+simple+r')\s+(\w+(?:\s*,\s*\w+)*)|'
                             +pointer+r'\s*\*\s*(\w+));',re.M)
    occurrences = [m[0] for m in token.finditer(body)]
    if not names or any(occurrences.count(n)!=1 for n in names):
        return None
    changed = set()
    def prune(match):
        fields = [match[4]] if match[4] else re.split(r'\s*,\s*',match[3])
        if not names.intersection(fields):
            return match[0]
        changed.update(names.intersection(fields))
        remaining = [n for n in fields if n not in names]
        return match[1]+match[2]+' '+', '.join(remaining)+';' if remaining else ''
    result = declaration.sub(prune,body)
    if changed!=names:
        return None
    # Reject a declaration-shaped line inside a comment or literal.
    for match in declaration.finditer(body):
        if not set(m[0] for m in token.finditer(match[0])).intersection(names):
            continue
        if not any(t.start()>=match.start() and t.end()<=match.end() and t[0] in names
                   for t in token.finditer(body)):
            return None
    return result
