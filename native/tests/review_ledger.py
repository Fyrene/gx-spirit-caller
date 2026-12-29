"""Audit the fixed EUR population against the two native archives."""
from collections import Counter
import csv
from hashlib import sha256
from pathlib import Path
import sys
from review_inventory import exports

root = Path(__file__).resolve().parents[2]
ledger = root / 'docs/batches/eur-review.tsv'
rows = list(csv.DictReader(ledger.open(), delimiter='\t'))
fingerprint = sha256(''.join('\t'.join(line.split('\t')[:5])+'\n'
                             for line in ledger.read_text().splitlines()).encode())
if fingerprint.hexdigest() != 'cc9a948b41ccad57126c0d4a344eca5eb2a9ca84e0e5c0897f95b333651761a0':
    raise ValueError("review population changed")
if len(set(r['name'] for r in rows)) != 1627:
    raise ValueError("duplicate or missing function")
libs = [exports(Path(sys.argv[1])/t/'libgxpc.a') for t in ('host','win64')]
allowed = {'restored': {'slot-owner','zone-depth','reply-depth','reward-lines','filtered-copy','pile-register','card-loop','prompt-halfword','trap-destinations','capture-start','graphics-blocks','rom-open','sector-retry','raw-spans','capture-active','read-services','shape-capacity','oam-reservations','copy-order','promotion-range','owner-boundary','clock-word','choice-views','image-sequence','mono-ink','menu-language','camera-nodes','camera-ports','geometry-lists','card-images','lesson-owners','mail-scene','hud-state','machine','over-cells','mode-bits','map-rows','bg-origin','sprite-sets','catalog-rows','fs-prefix','gx-reset','oam-transfer','original','video','fx','activation','banks','animation','window-reset','resident-glyph'},
           'justified': {'rope-keys','trigger-capacity','deck-event','hats-event','equip-predecessor',
                         'records','duel','end','video','fx','script','slots','rewards',
                         'catalog','map','walk','activation','banks','sprites','texture',
                         'query','cards','heap','dispatch','pool','messages','moves','animation','clear','mail-end','sixth-recipient','scene-domain','track-rows','material-domain','map-return','background-change','board-frames','attack-steps','screen-routes','standby-walk','chain-build','reverse-chain','shared-start','staged-queue','dispatch-steps','sprite-steps','fade-paths','bg-steps','camera-steps','screen-steps','level-search','candidate-order','light-steps','hand-retry','activation-choice','previous-zones','battle-choice','slot-choices','solo-summon','field-keys','field-marks','scene-effects','field-banner','solo-masks','attack-display','camera-tracks','solo-ui','nodes-story','solo-scene','menu-render','menu-events','list-dialog','focus-view','board-calls','focus-stream','room-title','pack-players','story-input','scene-edges','card-draws','title-motion','field-chain','field-captions','field-layers','field-steps','phase-bar','scene-owners','owner-release','local-views','summon-words','shared-views','enum-guards','packed-calls','phase-bindings','script-gates','lesson-pages','motion-cursors','battle-queue','choice-views','prompt-project','slot-scan','slot-consumers','duel-bank','word-domains','ruby-tiles','mono-ink','story-fields','texture-reset','pda-owners','schedule-bound','person-decks','coin-views','departure-effects','linked-departures','hand-events','departure-abi','attack-rules','attack-snapshots','trigger-rows','chain-keys','solo-text','tune-records','duel-thumbnail','drag-menu','name-boundary','request-ten','reaction-pair','selection-images','choice-height','menu-strip','menu-sort','menu-buttons','menu-cursor','menu-tiles','queue-text','pick-window','object-life','camera-ports','geometry-lists','card-dispatch','lesson-frames','card-images','lesson-owners','mail-scene','list-cells','story-banks','mail-rows','route-list','tile-addresses','walk-fields','hud-state','position-pairs','duel-bounds','title-images','over-cells','pile-counters','panels','mode-bits','bonus','filter-owner','rotation-table','map-rows','script-draw','visual-script','node-rows','voice-commands','single-image','sprite-sets','editor-tiles','board-steps','field-uploads','bg-blocks','lcd-input','related-rows','catalog-rows','lesson-files','gx-reset','gx-contract','limit-tail','blank','model-controls','track-control','oam-transfer','calendar','spirits','scene-stack','localized-text','script-transfer','academy-gifts','academy-rows','pack-days','reply-rows','ai-rows','summon-rows','grave-owner','paired-rows','hand-rows','list-domain','attack-gate','move-single','ai-score','ai-bank','move-prefix','immunity','action-queue','target-words','last-will','recipe-storage','card-panel','track-memory','residency','glyphs','text-layout','font-state','spirit-filter','script-pools','hand-filter','copy-list','script-open','trap-keys','script-state','display','machine','limits','filters','backup','life'},
           'unproven': {'pending','excluded','clock'}}
proofs = list(csv.DictReader((ledger.parent/'eur-machine.tsv').open(), delimiter='\t'))
for r, proof in zip(rows, proofs, strict=True):
    if (r['module'], r['name']) != (proof['module'], proof['name']):
        raise ValueError(proof)
    if (r['evidence']=='machine') != (proof['comparison']=='equal/equal'):
        raise ValueError(proof)
    if r['evidence']=='machine' and r['status']=='restored' and proof['rule']!='resolver-view-deck':
        raise ValueError(proof)
    if r['evidence'] not in allowed[r['status']]:
        raise ValueError(r)
    if not all((root/r[p]).is_file() for p in ('native','eur')):
        raise FileNotFoundError(r)
    if not all(lib[r['name']] == 1 for lib in libs):
        raise ValueError(f"export count: {r['name']}")
triage = list(csv.DictReader((ledger.parent/'eur-diagnostics.tsv').open(), delimiter='\t'))
keys = ('module','address','name')
expected = [tuple(proof[k] for k in keys) for row, proof in zip(rows,proofs,strict=True)
            if row['evidence']=='pending']
if [tuple(r[k] for k in keys) for r in triage]!=expected:
    raise ValueError('missing or stale diagnostic addresses')
for cohort in ('reviewed','unproven','other',None):
    print(cohort or 'total', dict(Counter(r['status'] for r in rows
                                           if not cohort or cohort == r['cohort'])))
print('evidence', dict(Counter(r['evidence'] for r in rows)))

# Keep the differential gate fixture independent of the native implementation.
original = (root/'src/overlay002/Ov002_PassesAttackRestrictions.c').read_text().rstrip()
frozen = (root/'native/tests/review_gates_eur.c').read_text().split('\n',3)
if (frozen[1:3]!=['#define Ov002_PassesAttackRestrictions eur_attack_gate',
                  '#define Ov002_ComputeCardStats eur_compute']
        or original.count('17c+off)<count)')!=1
        or frozen[3].rstrip()!=original.replace('17c+off)<count)','17c+off)<(u32)count)')):
    raise ValueError('EUR attack gate fixture changed')

# Compare the checked-in reference bodies to the EUR source, ignoring only
# test view bindings, fallthrough comments and unsigned rarity shifts.
pack_cases=('PackShop_GetPacksOnSale','PackShop_SellSome','PackShop_PlanDelivery',
            'Pack_DrawRarities','PackShop_TakeDelivery','Pack_UpdateState')
parts=[]
for name in pack_cases:
    source=(root/'src/main'/(name+'.c')).read_text()
    start='static inline void init_weights' if name=='Pack_DrawRarities' else (
        'unsigned int ' if name=='PackShop_GetPacksOnSale' else 'void ')+name+'('
    parts.append(source[source.index(start):].strip())
fixture=(root/'native/tests/review_packs_eur.inc').read_text()
directives=[line for line in fixture.splitlines() if line.startswith('#')]
if directives!=['#define data_0210593c level','#undef data_0210593c',
                '#define gSave image.raw','#undef gSave',
                '#define gSave image.plan','#undef gSave',
                '#define data_0210593c level','#undef data_0210593c',
                '#define data_0210593c delivery','#define gSave image.raw',
                '#undef gSave','#undef data_0210593c',
                '#define gSave image.update','#undef gSave']:
    raise ValueError('pack reference bindings')
fixture='\n'.join(line for line in fixture.splitlines() if not line.startswith('#'))
if (fixture.count('(unsigned)(index + 1) <<')!=2 or
    fixture.replace(' /* fall through */','').replace('(unsigned)(index + 1) <<',
                                                       '(index + 1) <<')!='\n\n'.join(parts)):
    raise ValueError('pack reference bodies')
