"""Offline: preserve byte addressing inside the pointer-free EUR duel arena."""
import re
from pathlib import Path
from review_inventory import token

ROOT='data_ov002_022cf16c'
BASE=0x022cf16c
SIZE=0x1dc0
def aliases():
    symbols=Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
    pairs=re.findall(r'^(data_ov002_\w+) kind:bss addr:(0x[0-9a-f]+)$',symbols,re.M)
    refs={name:int(addr,16)-BASE for name,addr in pairs if BASE<=int(addr,16)<BASE+SIZE}
    assert refs[ROOT]==0 and refs['data_ov002_022d016c']==0x1000
    assert all(int(k[-8:],16)==v+BASE for k,v in refs.items())
    return refs

def slot_address(body,legacy,src):
    # Old row cursor used solely as an address, never compared numerically.
    if not all('extern char '+ROOT+'[];' in x and 'struct subrow { char pad[0x30]; unsigned int id:13;' in x
               for x in (legacy,src)):
        return body,'original'
    offsets=('int row = (player & 1) * 0x868;' in body and 'int col = idx * 20;' in body)
    scaled=re.search(r'player &= 1;\s*player \*= 0x868;\s*row = player;\s*idx \*= 20;\s*col = idx;',body)
    if not (offsets or scaled):
        return body,'original'
    base='slot = (unsigned int)('+ROOT+' + row);'
    uses=['unsigned int slot',base,'slot += col;','((struct subrow *)slot)->id']
    if any(body.count(u)!=1 for u in uses) or len(re.findall(r'\bslot\b',body))!=4-int('unsigned int '+base in body):
        return body,'original'
    return body.replace(uses[0],'char *slot').replace(base,base.replace('(unsigned int)','')),'slot-byte-cursor'

def rewrite(body,legacy,refs,src):
    narrow,rule=slot_address(body,legacy,src)
    if rule!='original':
        return narrow,rule
    if 'extern char '+ROOT+'[];' in src:
        return body,'original'
    core='#include "ov002_core.h"' in legacy
    if '#define D016C' in legacy or '#define data_ov002_' in legacy:
        return body,'original'
    declared=dict((sym,typ) for typ,sym in re.findall(
        r'^extern (char|unsigned char|int|unsigned int) (data_ov002_\w+)\[\];',legacy,re.M))
    if core:
        declared.update({'data_ov002_'+k:'char' for k in ('022cf178','022cf1a4')})
        declared.update({'data_ov002_'+k:'int' for k in ('022cf17c','022cf184')})
        if 'game/ov002_duel.h' not in legacy:
            declared[ROOT]='char'
            declared['data_ov002_022d016c']='char'
    seq=list(token.finditer(body))
    edits=[]
    for i,m in enumerate(seq):
        sym=m[0]
        if sym in refs and sym in declared:
            off=refs[sym]
            ty=declared[sym]
            if ty.endswith('int') and off%4:
                return body,'original'
            if i<1 or i+1==len(seq) or seq[i+1][0] not in ('+',')',',',';','['):
                return body,'original'
            if seq[i-1][0] in ('&','->','.','sizeof'):
                return body,'original'
            # Only array-to-pointer decay. The original expression still
            # determines the stride and all loads, control flow and calls.
            expr='(('+ty+' *)((char *)&'+ROOT+'+'+hex(off)+'))'
            edits.append((m.start(),m.end(),expr))
        if sym=='D016C' and core and i+2<len(seq) and seq[i+1][0]=='->':
            field=seq[i+2][0]
            key=re.fullmatch(r'f_([0-9a-f]+)',field)
            if not key:
                return body,'original'
            off=int(key[1],16)
            if not (off in (0x1c,0x20,0xd0,0xd4,0xd8,0xdc,0xe0) or
                    0xce8<=off<=0xd9c and off%4==0 and off!=0xd10):
                return body,'original'
            if not re.search(r'^    int '+field+r';',Path('../src/overlay002/ov002_core.h').read_text(),re.M):
                return body,'original'
            expr='(*(int *)((char *)&'+ROOT+'+'+hex(off+0x1000)+'))'
            edits.append((m.start(),seq[i+2].end(),expr))
    if not edits:
        return body,'original'
    for lo,hi,value in reversed(edits):
        body=body[:lo]+value+body[hi:]
    if core and 'struct Ov002Slot' in body and 'struct Ov002Slot {' not in legacy:
        # Legacy id-only word view, NOT the host's twenty-byte board slot.
        body=body.replace('struct Ov002Slot','struct ReviewIdWord')
        body='{struct ReviewIdWord {unsigned int id:13;};_Static_assert(sizeof(struct ReviewIdWord)==4,"id");'+body[1:]
    return ('{_Static_assert(__builtin_types_compatible_p(__typeof__('+ROOT+'),Ov002Duel)'
            ' && sizeof('+ROOT+')==0x1dc0 && sizeof(Ov002Player)==0x868'
            ' && __builtin_offsetof(Ov002Duel,nodes)==0x14e4'
            ' && __builtin_offsetof(Ov002Duel,replyValues)==0x1db0,"arena");'+body[1:]),'eur-arena'
