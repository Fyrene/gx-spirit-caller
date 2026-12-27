"""Classify first diagnostics and emitted-object differences. Never grant evidence."""
import csv
from collections import Counter
from pathlib import Path
import re
import sys
from review_object_report import loaded, batch_load
from review_objects import TARGETS


def cause(message):
    for key, pattern in (
            ('void-owner', 'dereferencing .*void|dereferencing a pointer to .void|member reference base type .void'),
            ('flow', 'control reaches end|fall through|non-void function does not return'),
            ('pointer-width', 'pointer-to-int|int-to-pointer|different size|smaller integer|smaller type'),
            ('member', 'no member|has no member|is a pointer|undefined type|incomplete (type|definition)|member reference|request for member'),
            ('type', 'unknown type|undeclared type'),
            ('prototype', 'implicit declaration|undeclared function|few arguments|many arguments|incompatible function'),
            ('parameter', 'unused parameter'),
            ('identifier', 'undeclared|not declared'),
            ('storage', 'subscript|invalid operands|not a pointer|indirection requires'),
            ('conversion', 'incompatible|convert|conversion|pointer-sign|discards|qualifier|integer from pointer'),
            ('unused', 'unused'),
            ('sign', 'sign-compare|signedness')):
        if re.search(pattern, message):
            return key
    return 'other-error'


def difference(base, new, load=loaded):
    # This is triage only. Preserve all targets and addends in the strict test.
    a, b = load(base), load(new)
    def relocs(data):
        return [tuple(line.split()) for line in data.splitlines()
                if re.match(rb'^[0-9a-f]+\s+', line)]
    ra, rb = relocs(a[1]), relocs(b[1])
    if ra != rb:
        # ELF can display +0x or -0x in the value. COFF addends are in bytes.
        def targets(records):
            return Counter(re.split(rb'[+-]0x', row[2])[0] for row in records)
        if targets(ra) != targets(rb):
            return 'target-or-count'
        if Counter(row[1:] for row in ra) != Counter(row[1:] for row in rb):
            return 'type-or-addend'
        return 'site-or-order'
    if a[3] != b[3]:
        return 'code-or-inline'
    if a[2] != b[2]:
        return 'data'
    return 'section-or-metadata'


def classify(roots):
    chosen = {}
    for index_pass, root in enumerate(roots, 1):
        bases = {}
        with (root/'report.tsv').open() as stream:
            for r in csv.DictReader(stream, delimiter='\t'):
                pair = [r[t] for t in TARGETS]
                if not r['variant']:
                    continue
                folder = root/(r['module']+'-'+r['name'])
                base = bases.setdefault(r['unit'], folder)
                rank = (pair == ['equal','equal'], 2-pair.count('compile'))
                key = r['module'], r['address'], r['name']
                # Last pass wins ties for diagnostic triage, independently
                # of the earliest successful proof retained in eur-machine.
                if key not in chosen or rank >= chosen[key][0]:
                    chosen[key] = rank, index_pass, r, base, folder
    with open('../docs/batches/eur-machine.tsv') as stream:
        index = list(csv.DictReader(stream, delimiter='\t'))
    with open('../docs/batches/eur-review.tsv') as stream:
        ledger = list(csv.DictReader(stream, delimiter='\t'))
    paths=[]
    for entry,proof in zip(ledger,index,strict=True):
        if entry['evidence']!='pending':
            continue
        key=proof['module'],proof['address'],proof['name']
        if key in chosen:
            _,_,r,base,folder=chosen[key]
            for t in TARGETS:
                if r[t] not in ('compile','equal'):
                    paths.extend([base/(t+'-native.o'),folder/(t+'-eur.o')])
    images=batch_load(paths)
    writer = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    writer.writerow('module address name pass rule host win64'.split())
    stats = Counter()
    for entry, proof in zip(ledger, index, strict=True):
        if entry['evidence'] != 'pending':
            continue
        key = proof['module'], proof['address'], proof['name']
        if key[2] != entry['name'] or key[0] != entry['module']:
            raise ValueError(key)
        if key not in chosen:
            if proof['comparison'] not in ('ambiguous/ambiguous','scope/scope','outside'):
                raise ValueError(key)
            categories = [proof['comparison'].split('/')[0]]*2
            tag = rule = '-'
        else:
            rank, tag, row, base, folder = chosen[key]
            if rank[0] or rank[1] != 2-proof['comparison'].split('/').count('compile'):
                raise ValueError(key)
            rule = row['variant']
            categories = []
            for t in TARGETS:
                if row[t] == 'compile':
                    category = cause(row[t+'_detail'])
                elif row[t] == 'equal':
                    category = 'equal'
                else:
                    category = difference(base/(t+'-native.o'), folder/(t+'-eur.o'),images.__getitem__)
                categories.append(category)
        writer.writerow([*key,tag,rule,*categories])
        stats.update([categories[0]])
    print(sum(stats.values()), 'pending, host', stats, file=sys.stderr)


if __name__ == '__main__':
    classify(list(map(Path,sys.argv[1:])))
