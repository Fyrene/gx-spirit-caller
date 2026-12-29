"""Audit the fixed EUR population against the two native archives."""
from collections import Counter
import csv
from hashlib import sha256
from pathlib import Path
import sys
from review_inventory import exports

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root/'native'))
from closure import eur_index

# Resolve the frozen audit IDs against the current EUR symbol table.
owners, _, _ = eur_index(root/'config/eur/arm9')
functions = {}
for name, refs in owners.items():
    for segment, address, kind, path in refs:
        if kind == 'function':
            key = segment, address
            if key in functions:
                raise ValueError(f"ambiguous EUR address: {key}")
            functions[key] = name, path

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
    module = r['module']
    if module.startswith('overlay'):
        module = f'overlay({int(module[7:])})'
    elif r['eur'].startswith('src/main/itcm/'):
        module = 'itcm'
    current, path = functions[module, int(proof['address'], 16)]
    if not path or not (root/path).is_file() or not (root/r['native']).is_file():
        raise FileNotFoundError((r, path))
    if not all(lib[current] == 1 for lib in libs):
        raise ValueError(f"export count: {current} ({r['name']})")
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

# The frozen comparisons belong to the pre-rebase audit. Upstream now
# uses different C bodies. Pin both sides independently, without treating
# the historical verdicts as a new differential test.
pinned = {
    'native/tests/review_gates_eur.c': '7a6877171f7857dca7f54450544217051c4cab414978402e7d376bd1c2d7be15',
    'native/tests/review_packs_eur.inc': 'f76a9ce1d6a9e357a9e11af2a9871d16570cd8ab7ab7b006bbd659631bc3f9a0',
    'src/overlay002/Ov002_PassesAttackRestrictions.c': '305d402c956babb488891cd403e105ad88e11f35409db7303a930bce3dbc9ccd',
    'src/main/PackShop_GetPacksOnSale.c': 'b75cabf6f1d7d8b01c6970d4fdc15bb3938d5f89ba7e1ebb44e315e97d9804f7',
    'src/main/PackShop_SellSome.c': 'efeb970e0b1bf7eda868cc991b8e21b201bd43a7ad9b8787aae8cf76c6618089',
    'src/main/PackShop_PlanDelivery.c': 'c7cbd7d4e58c2ad5708aeece92b830b402647ccdbdc0b9abe71f7736cc86658d',
    'src/main/Pack_DrawRarities.c': '2ee165bcb6891391fdab36b4f36fe62be2843b9be988401d8531b69c40490767',
    'src/main/PackShop_TakeDelivery.c': '55b9bb11b9eb0c8673ad0c97bf7ac745acf3787a6854c767f7f57a955d04464c',
    'src/main/Pack_UpdateState.c': 'db21e9dd3c191f586ebdbf20cd23f59581edad62482fb133421a748eeeb7f1fd',
}
for path, digest in pinned.items():
    if sha256((root/path).read_bytes()).hexdigest() != digest:
        raise ValueError(f"review fixture or upstream source changed: {path}")
