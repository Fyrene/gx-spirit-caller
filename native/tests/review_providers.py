"""Offline pass. Derive calls only from the EUR body and provider contracts."""
from pathlib import Path
import re
from review_inventory import token, exports

RULES={'filter-id','slot-callback','slot-forwarder','prompt-buffer',
       'yes-no-buffer','name-format','count-format'}

def registry(addresses,excluded):
    libs=[exports(Path("build/direct",target,"libgxpc.a")) for target in ("host","win64")]
    def available(name):
        return all(lib[name]==1 for lib in libs)
    refs=set()
    entries=Path('pc/request/filters.c').read_text()
    for addr,kind,name in re.findall(r'\{(0x\w+), ([79]), (\w+)\}',entries):
        if addresses['overlay002',name]!=[addr] or name+'.c' in excluded:
            continue
        if not available(name) or entries.count('int '+name+'(int, int, int);')!=1:
            continue
        refs.add((kind,name))
    fits={}
    table=Path('pc/links/slot_selection.c').read_text()
    for addr,name in re.findall(r'\{(0x\w+), ((?:func_ov002_|Ov002_)\w+)\}',table):
        if (name+'.c' not in excluded and addresses['overlay002',name]==[addr]
                and available(name) and table.count(', '+name+'}')==1):
            fits[name]=name
    for addr,name in re.findall(r'\{(0x\w+), fit_(\w+)\}',Path('pc/links/slot_selection.c').read_text()):
        file=Path('pc/fits',name+'.c')
        if file.name in excluded or addresses['overlay002',name]!=[addr] or not file.exists():
            continue
        # A wrapper must include the actual EUR translation unit and
        # forward all three arguments unmodified. Reject any other code.
        source=''.join(token.findall(file.read_text()))
        if available('fit_'+name) and source==('#include"../../../src/overlay002/'+name+'.c"#include"fits.h"'
                    'intfit_'+name+'(void*card,intside,intslot){return'+name+'(card,side,slot);}'):
            fits[name]='fit_'+name
    return refs,fits

def rewrite(body,refs,fits,native=''):
    # Work on tokens with source positions. Never substitute inside a
    # comment, macro definition, string literal or multi-statement expression.
    matches=list(token.finditer(body))
    t=[m[0] for m in matches]
    if '#' in t or any(x.startswith(('//','/*')) and '\\\n' in x for x in t):
        return body,'original'
    buffers={t[i+1] for i,x in enumerate(t) if x=='char' and i+5<len(t)
             and t[i+2]=='[' and t[i+3] in ('256','0x100') and t[i+4]==']'
             and t[i+5] in (',',';')}
    edits=[]
    def change(i,j,x,key):
        edits.append((matches[i].start(),matches[j-1].end(),x,key))
    def literal(x):
        return bool(re.fullmatch(r'0x[0-9a-fA-F]+|[1-9]\d*',x)) and 0<int(x,0)<0x20000
    def clean(x):
        return re.sub(r'^\((?:void\*|int|constchar\*)\)','',x)
    def args(i):
        start=i+2
        nesting=0
        fields=[]
        for j in range(start,len(t)):
            if t[j] in (';','{','}'):
                return [],0
            if nesting==0 and t[j] in (',',')'):
                fields.append(''.join(t[start:j]))
                if t[j]==')':
                    return fields,j+1
                start=j+1
            if t[j]=='(':
                nesting+=1
            if t[j]==')':
                nesting-=1
        return [],0
    setters={'func_ov002_022592ec':'7','func_ov002_02259324':'9'}
    consumers={'func_ov002_022593a8':3,'Ov002_StartSlotSelection':3,'Ov002_CountSlotsWhere':2,'func_ov002_02257750':2}
    for i,x in enumerate(t[:-1]):
        if t[i+1]!='(' or x not in {*setters,*consumers,'func_ov002_021ae400','Ov002_AskYesNo',
                                        'Ov002_FormatText','func_ov002_0229cf10'}:
            continue
        a,end=args(i)
        if not a or end>=len(t):
            continue
        if x in setters:
            f=clean(a[0])
            if len(a)==1 and (setters[x],f) in refs:
                change(i+2,end-1,'pc_request_reference('+f+')','filter-id')
        elif x in consumers:
            f=clean(a[-1])
            if (len(a)==consumers[x] and f in fits and (f!=fits[f] or a[-1]!=f)
                    and (f!=fits[f] or x in ('Ov002_StartSlotSelection','func_ov002_022593a8'))):
                j=end-2
                if a[-1]!=f:
                    while j>i and t[j-1]!=',':
                        j-=1
                change(j,end-1,fits[f],'slot-forwarder' if f!=fits[f] else 'slot-callback')
        elif t[end]!=';' or t[i-1] not in (';',':','{','}'):
            continue
        elif x=='func_ov002_021ae400' and len(a)==2 and clean(a[1]) in buffers:
            change(i,end,'pc_request_text('+a[0]+','+clean(a[1])+')','prompt-buffer')
        elif x=='Ov002_AskYesNo' and len(a)==1 and clean(a[0]) in buffers:
            change(i,end,'pc_show_prompt_text(1,'+clean(a[0])+',0)','yes-no-buffer')
        elif len(a)==3 and a[0] in buffers:
            fmt=clean(a[1])
            if literal(fmt):
                fmt='DialogText_Get('+fmt+')'
            elif fmt not in buffers or fmt==a[0]:
                continue
            if x=='Ov002_FormatText' and re.fullmatch(r'Card_Get(?:Name|TypeName)\(.+\)',clean(a[2])):
                change(i,end,'pc_expand_text('+a[0]+','+fmt+',"%s",'+clean(a[2])+')','name-format')
            elif x=='func_ov002_0229cf10' and re.fullmatch(r'[0-9]+|0x[0-9a-fA-F]+',a[2]) and int(a[2],0)<=0x7fffffff:
                change(i,end,'pc_request_number('+a[0]+','+fmt+','+a[2]+')','count-format')
    if any(a[1]>b[0] for a,b in zip(edits,edits[1:])):
        return body,'original'
    for start,stop,text,_ in reversed(edits):
        body=body[:start]+text+body[stop:]
    # Retain only documented, non-executable fallthrough comments at the
    # very same adjacent token boundary. Never add one to a changed edge.
    if edits:
        orig=list(token.finditer(body))
        host=token.findall(native)
        for i in range(len(orig)-3,7,-1):
            if orig[i][0]!='case':
                continue
            edge=[m[0] for m in orig[i-8:i+3]]
            if any(host[j:j+8]==edge[:8] and host[j+8]=='/* fall through */'
                   and host[j+9:j+12]==edge[8:] for j in range(len(host)-11)):
                pos=orig[i].start()
                body=body[:pos]+'/* fall through */\n'+body[pos:]
    return body,'+'.join(sorted({k for _,_,_,k in edits})) or 'original'
