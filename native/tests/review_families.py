"""Group open rows for triage only. No classification grants equivalence."""
from collections import Counter
from difflib import SequenceMatcher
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

def deltas(before,after):
    # Rank edited operations separately from unchanged provider references.
    # An equal token outside a hunk is not evidence that the callee changed.
    edits=[]
    for op,a,b,c,d in SequenceMatcher(None,before,after,autojunk=False).get_opcodes():
        if op=='equal':
            continue
        left,right=before[a:b],after[c:d]
        changed=set(left+right)
        key=classify(changed,'')[0]
        if key=='unclassified':
            if any(re.fullmatch(r'abort|pc_bad_\w+|assert',x) for x in right):
                key='guard'
            elif changed & {'switch','case','if','default','goto','break','while','for','return','else'}:
                key='branch'
            elif any(re.fullmatch(r'data_(?:ov\d{3}_)?[0-9a-f]{8}|gOv\d{3}_\w+',x) for x in changed):
                key='global-owner'
            elif changed & {'->','.'} or (a and before[a-1] in ('.','->')) or (c and after[c-1] in ('.','->')):
                key='field'
            elif any(re.fullmatch(r'(?:func_|Ov\d{3}_|pc_|[A-Z]\w+_)\w+',x) for x in changed):
                key='provider'
            elif changed & {'int','short','void','char','unsigned','signed','u32','u16','u8','const','struct','uintptr_t'}:
                key='type'
            elif changed & {'&','*','[',']','NULL'}:
                key='address'
            elif changed & {'<<','>>','|','^','~'}:
                key='bit-field'
            else:
                key='other'
        edits.append(key)
    if not edits:
        return ['no-token-change']
    # Cross-cutting guards and named contracts take precedence over punctuation.
    order=['guard','duel-message','callback-id','duel-state','card-storage','allocator',
           'sprite-bank','video-memory','scene-save','text-resource','archive','global-owner',
           'provider','field','branch','type','address','bit-field','other']
    selected=[key for key in order if key in edits]
    assert set(selected)==set(edits)
    return selected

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
    edited=Counter()
    overlaps=Counter()
    contracts=Counter()
    writer=csv.writer(sys.stdout,delimiter='\t',lineterminator='\n')
    writer.writerow(['module','address','name','first-blocker','primary-contract','also-uses','primary-edit','other-edits'])
    for row in rows:
        name,mod=row['name'],row['module']
        cause=row['evidence']
        tags=changes=[cause]
        if row in todo:
            d=diag[mod,name]
            cause=d['host'] if d['host']==d['win64'] else d['host']+'/'+d['win64']
            tokens=set()
            pair=[]
            for k in ('eur','native'):
                path='../'+row[k]
                text=Path(path).read_text()
                span=audit.span(text,loc[path,name])
                if not span:
                    tokens.clear()
                    break
                pair.append([x for x in audit.token.findall(text[slice(*span)]) if not x.startswith(('//','/*'))])
                tokens.update(pair[-1])
            changes=deltas(*pair) if tokens else ['unscoped']
            tags=classify(tokens,cause) if tokens else ['unscoped']
        elif cause=='pending':
            tags=changes=['excluded']
        edited[changes[0]]+=1
        overlaps.update(changes)
        totals[tags[0]]+=1
        contracts.update(tags)
        writer.writerow([mod,','.join(addr[mod,name]),name,cause,tags[0],','.join(tags[1:]),changes[0],','.join(changes[1:])])
    print(len(rows),'open, primary / including overlaps',file=sys.stderr)
    for k,n in totals.most_common():
        print(k,n,contracts[k],file=sys.stderr)

    assert sum(edited.values())==len(rows)
    print('changed operations only, primary / including overlaps',file=sys.stderr)
    for k,n in edited.most_common():
        print(k,n,overlaps[k],file=sys.stderr)

if __name__=='__main__':
    main()
