"""Static EUR review, run from native. This script never emits build inputs."""
from collections import Counter, defaultdict
import argparse
import csv
import json
from pathlib import Path
import re
import subprocess


def exports(lib):
    text = subprocess.check_output(['nm', '-g', '--defined-only', lib], text=True)
    return Counter(re.findall(r' T (\w+)$', text, re.M))


def definitions(paths, wanted):
    paths = sorted(paths)
    locations = defaultdict(list)
    tags = subprocess.check_output(['ctags', '--options=NONE', '--sort=no', '--output-format=json',
                                    '--fields=+ne', '--language-force=C', '--kinds-C=f', '-o', '-', '-L', '-'],
                                   input=''.join(p+'\n' for p in paths), text=True)
    for line in tags.splitlines():
        t = json.loads(line)
        if t['name'] in wanted and 'end' in t:
            locations[t['path'], t['name']].append((t['line'], t['end']))
    return locations


# Only flag a lexical signal for manual triage. Same tokens or a similar
# control-flow inventory cannot establish the platform contracts.
token = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\w+|>>=|<<=|==|!=|>=|<=|<<|>>|&&|\|\||->|\+\+|--|\S''', re.S)


def body(lines, ranges):
    if len(ranges) != 1:
        return []
    a, b = ranges[0]
    tokens = [s for s in token.findall('\n'.join(lines[a-1:b])) if not s.startswith(('//', '/*'))]
    if '{' not in tokens or not tokens or tokens[-1] != '}':
        return []
    return tokens[tokens.index('{'):]


def classify(old, new):
    if not old or not new:
        return 'unmapped'
    if old == new:
        return 'tokens'
    controls = {'if', 'switch', 'case', 'goto', 'break', 'continue', 'return', 'while', 'for', '?', 'do'}
    def calls(seq):
        return [s for s, n in zip(seq, seq[1:]) if n == '(' and re.match(r'[A-Za-z_]', s)
                and s not in controls and s != 'sizeof']
    if any(re.match(r'0x0?[4567][0-9a-f]{6}[ul]*$', s, re.I) for s in old if s not in new):
        return 'possible-mmio'
    if any(s.startswith(('pc_', 'host_')) for s in set(calls(new))-set(calls(old))):
        return 'native-adapter'
    if (set(new)-set(old)) & {'abort', 'assert', 'exit'}:
        return 'guard'
    if [v for v in old if v in controls] != [v for v in new if v in controls]:
        return 'control'
    if calls(old) != calls(new):
        return 'calls'
    if any(s in new or s in old for s in ('->', '.', '[', 'offsetof')):
        return 'layout-or-index'
    return 'expressions'


def audit(args):
    targets = [exports(args.build / t / 'libgxpc.a') for t in ('host', 'win64')]
    eur = set()
    for path in Path('../config/eur/arm9').rglob('symbols.txt'):
        eur.update(re.findall(r'^(\w+) kind:function', path.read_text(), re.M))
    live = eur.intersection(targets[0], targets[1])
    if eur.intersection(targets[0]) != eur.intersection(targets[1]) or any(
            t[name] != 1 for name in live for t in targets):
        raise ValueError('inconsistent EUR text providers')
    print(len(live), 'common EUR named exports')
    if not args.csv:
        return
    with args.csv.open(encoding='utf-8-sig') as f:
        rows = list(csv.reader(f, delimiter=';'))[1:]
    report = json.loads(args.diagnostics.read_text())
    if len(rows) != 1627 or len({r[0] for r in rows}) != len(rows) or len(report) != 307:
        raise ValueError('expected f82196487 review inputs')
    paths = {'../'+p for r in rows for p in r[2:4]}
    loc = definitions(paths, live)
    native_locations = defaultdict(list)
    for path, entry in loc:
        if path.startswith('../native/'):
            native_locations[entry].append(path)
    lines = {p: Path(p).read_text(errors='replace').splitlines() for p in paths}
    tally = defaultdict(Counter)
    restored = {'Ov002_EffectFitsSlot', 'func_ov002_022537f8', 'func_ov002_02280ad8', 'func_ov002_022b3898'}
    for r in rows:
        name = r[0]
        if name not in live:
            raise ValueError(('no current definition', name))
        if name in report and report[name]['status'] in {'linux_unresolved', 'linux_only'} and name not in restored:
            cohort = 'unproven'
        elif name not in report and r[9].startswith(('Non tranché', 'Corps original compilable Linux')):
            cohort = 'other'
        else:
            cohort = 'reviewed'
        a, b = ['../'+p for p in r[2:4]]
        # Follow a moved definition only when the reviewed units contain a
        # single native candidate. Never guess which same-name overload won.
        if (b, name) not in loc and len(native_locations[name]) == 1:
            b = native_locations[name][0]
        key = classify(body(lines[a], loc[a, name]), body(lines[b], loc[b, name]))
        tally[cohort][key] += 1
        if args.details:
            print(cohort, key, name, r[1], b[3:], sep='\t')
    for cohort, counts in sorted(tally.items()):
        print(cohort, sum(counts.values()), dict(sorted(counts.items())))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', type=Path)
    parser.add_argument('--csv', type=Path)
    parser.add_argument('--diagnostics', type=Path)
    parser.add_argument('--details', action='store_true')
    args = parser.parse_args()
    if bool(args.csv) != bool(args.diagnostics):
        parser.error('both review inputs required')
    audit(args)
