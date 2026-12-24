"""Compare import diagnostics with fresh object results, independent of link success."""
import csv
import re
from collections import Counter
from pathlib import Path

base=Path('build/pre-width')
now=Path('build/shared34')
def read(root):
    with (root/'closure/remaining.tsv').open() as f:
        return {r['symbol']:r for r in csv.DictReader(f,delimiter='\t')}

def classify(name,lines):
    # First broken boundary. Time Wizard crosses two independent boundaries.
    if name=='Ov002_ResolveTimeWizard':
        return 'player signature and deck pointer'
    for call,label in [
        ('CountListableCards','player signature'),
        ('021afb64','cursor word overlaps count'),
        ('021b0bdc','stat index signature'),('AddPlayerEffect','player signature'),
        ('strcpy','text ID or address'),('strcat','text ID or address'),
        ('AddDeckCardToHand','deck pointer'),('DestroyHandCard','hand destruction pointer'),
        ('SendHandCardToGrave','hand pointer and scalar flags'),
        ('DiscardHandCard','discard player signature'),
        ('Card_HasGenre','genre card ID signature'),('SlotHasEffectValue','player and word lookup'),
        ('0226db7c','player signature for hand count'),
        ('022a8694','unused touch context signature'),
        ('G2S_GetBG','VRAM address'),('0208b0f0','SDK declaration conflict'),
        ('GraphicsFile_GetSpriteTiles','sprite tiles address'),('GXS_LoadOBJ','sprite transfer address'),
        ('02037dc0','audio scalar signature')]:
        if call in lines:return label
    if 'CountSlotsWhere' in lines:
        return 'slot callback' if 'callback' in lines else 'slot context'
    raise ValueError((name,lines))

old,new=read(base),read(now)
def blocked(rows):
    return {k for k,r in rows.items() if r['unit'].startswith('src/overlay002/') and 'compile' in r['category']}
counts,edges,fixed=Counter(),Counter(),Counter()
with (now/'width.tsv').open('w') as f:
    w=csv.writer(f,delimiter='\t',lineterminator='\n')
    w.writerow(['symbol','cause','consumers','compiled','first error statement'])
    for k in sorted(blocked(old)):
        if 'pointer/width' not in old[k]['category']:continue
        unit=Path(old[k]['unit']).stem
        errors=re.findall(r'error:.*\n[^|\n]*\|([^\n]*)',(base/(unit+'.log')).read_text())
        label=classify(k,' '.join(errors))
        ok=(now/(unit+'.log')).read_text().splitlines()[0]=='0'
        if ok and not (now/(unit+'.obj')).is_file():raise ValueError(unit)
        counts[label]+=1
        fixed[label]+=int(ok)
        edges[label]+=int(old[k]['consumers'])
        w.writerow([k,label,old[k]['consumers'],int(ok),errors[0].strip()])
for label,n in edges.most_common():
    print(f'{label:36} {fixed[label]}/{counts[label]} compiled, {n} import references')
print('imports',len(old),len(new),'blocked',len(blocked(old)),len(blocked(new)),
      'compiled',sum(fixed.values()),'of',sum(counts.values()),'new failures',sorted(blocked(new)-blocked(old)))

# COFF counts include native bridge functions. Report them separately.
import json
for root in (base,now):
    units=json.loads((root/'units.json').read_text())
    with (root/'variants.tsv').open() as f:
        adapted={Path(r['original']).name for r in csv.DictReader(f,delimiter='\t')}
    compiled={k for k,v in units.items() if v['compiled']}
    functions={x for k in compiled for x in units[k].get('functions',())}
    bridges={x for x in functions if x.startswith('filter_func_ov002_') or x.startswith('filter_Ov002_')}
    print(root, 'objects',len(compiled),'of',len(units),'compiled without variant',len(compiled-adapted),
          'global functions',len(functions),'including selection bridges',len(bridges))
    if root==base:
        previous=compiled
        old_functions=functions
    else:
        print('new units',len(compiled-previous),'lost units',sorted(previous-compiled),
              'new globals excluding selection bridges',len(functions-old_functions-bridges),
              'lost globals',sorted(old_functions-functions))
print('imports gone',len(old.keys()-new.keys()),'introduced',sorted(new.keys()-old.keys()))
print('outstanding by category',Counter(v['category'] for v in new.values()))
