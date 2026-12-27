"""Group open rows for triage only. No classification grants equivalence."""
from collections import Counter
import csv
from pathlib import Path
import re
import sys
import review_objects as audit

def classify(tokens, cause):
    # Ordered by specific dependency before generic compiler symptom.
    contracts = [
        ('duel-message',r'Ov002_FormatText|func_ov002_0229cf10|pc_request_text|pc_request_number|pc_expand_text|pc_show_prompt_text'),
        ('callback-id',r'pc_request_reference|fit_(?:func|Ov002)_\w+'),
        ('duel-state',r'data_ov002_022(?:cf16c|d016c|cf178|cf1ac)|CE288|data_ov002_022ce288'),
        ('card-storage',r'CardData_SetWork|pc_bind_card_tables|gCardData'),
        ('allocator',r'NNS_Fnd\w+|Task_PostLocked|Task_InvokeLocked|duel_block_length'),
        ('sprite-bank',r'SpriteList_\w+|NNS_G2d\w+|SpriteSet_\w+|CellAnimation_\w+'),
        ('video-memory',r'host_(?:io|vram|palette|oam)|GX[SD]?_\w+|G2S?_\w+|G3\w*_\w+'),
        ('scene-save',r'gSave|GetSystemWork|gSharedState|SYSTEM_WORK'),
        ('text-resource',r'GameText_\w+|Text_\w+|DialogText_Get|Font_\w+|Message_\w+'),
        ('archive',r'File_\w+|FS_\w+|card_(?:overlay|main)_data|Archive_\w+'),
    ]
    tags=[k for k,p in contracts if any(re.fullmatch(p,x) for x in tokens)]
    if tags:
        return tags
    first=cause.split('/')[0]
    return [{'identifier':'binding','type':'declaration','prototype':'callee-abi',
             'pointer-width':'pointer-width','member':'record-layout','storage':'record-layout',
             'void-owner':'opaque-owner','conversion':'conversion','unused':'unused',
             'sign':'signedness','flow':'control-flow'}.get(first,'unclassified')]

def read(file):
    with file.open() as f:
        return list(csv.DictReader(f,delimiter='\t'))

def main():
    root=Path('../docs/batches')
    rows=[r for r in read(root/'eur-review.tsv') if r['status']=='unproven']
    diag={(r['module'],r['name']):r for r in read(root/'eur-diagnostics.tsv')}
    addr=audit.addresses()
    todo=[r for r in rows if r['evidence']=='pending' and Path(r['native']).name not in audit.EXCLUDED]
    paths={'../'+r[k] for r in todo for k in ('eur','native')}
    loc=audit.definitions(paths,{r['name'] for r in todo})
    totals=Counter()
    contracts=Counter()
    writer=csv.writer(sys.stdout,delimiter='\t',lineterminator='\n')
    writer.writerow(['module','address','name','first-blocker','primary-contract','also-uses'])
    for row in rows:
        name,mod=row['name'],row['module']
        cause=row['evidence']
        tags=[cause]
        if row in todo:
            d=diag[mod,name]
            cause=d['host'] if d['host']==d['win64'] else d['host']+'/'+d['win64']
            tokens=set()
            for k in ('eur','native'):
                path='../'+row[k]
                text=Path(path).read_text()
                span=audit.span(text,loc[path,name])
                if not span:
                    tokens.clear()
                    break
                tokens.update(audit.token.findall(text[slice(*span)]))
            tags=classify(tokens,cause) if tokens else ['unscoped']
        elif cause=='pending':
            tags=['excluded']
        totals[tags[0]]+=1
        contracts.update(tags)
        writer.writerow([mod,','.join(addr[mod,name]),name,cause,tags[0],','.join(tags[1:])])
    print(len(rows),'open, primary / including overlaps',file=sys.stderr)
    for k,n in totals.most_common():
        print(k,n,contracts[k],file=sys.stderr)

if __name__=='__main__':
    main()
