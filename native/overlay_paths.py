"""Named, verified pointer tables. Do not infer a pointer from a word's value."""
import json,re
from pathlib import Path
from overlay_data import overlay
from prepare import word

class OverlayPaths:
    def __init__(self,rom,bank):
        self.base,self.data=overlay(rom,bank)
        config=Path(f'../config/eur/arm9/overlays/ov{bank:03}')
        self.names={name:int(addr,16) for name,addr in re.findall(
            r'^(\w+) kind:data\(any\) addr:(0x\w+)',(config/'symbols.txt').read_text(),re.M)}
        self.refs={}
        for src,dst,owner in re.findall(r'^from:(0x\w+) kind:load to:(0x\w+) module:overlay\((\d+)\)',
                                        (config/'relocs.txt').read_text(),re.M):
            if int(owner)!=bank: continue
            if int(src,16) in self.refs: raise ValueError(src)
            self.refs[int(src,16)]=int(dst,16)
    def literal(self,address):
        offset=address-self.base
        if not 0<=offset<len(self.data): raise ValueError(address)
        raw,end,_=self.data[offset:offset+64].partition(b'\0')
        if not end: raise ValueError('unterminated path')
        return json.dumps(raw.decode('ascii'))
    def pointers(self,name,count):
        for i in range(count):
            addr=self.names[name]+4*i
            target=self.refs[addr]
            if word(self.data,addr-self.base)!=target: raise ValueError((name,i))
            yield target
    def emit_room(self,out):
        print('#include "game/ov012_core.h"',file=out)
        names={}
        for name,addr in self.names.items():
            if not name.startswith('gOv012_Path'): continue
            if addr in names: raise ValueError(name)
            names[addr]=name
            print('char '+name+'[]='+self.literal(addr)+';',file=out)
        for suffix in ['WeekdayFiles','HitMapPaths','HighlightPaths','BackgroundPaths']:
            name='gOv012_'+suffix
            sprite=suffix=='WeekdayFiles'
            values=','.join(names[v] for v in self.pointers(name,4 if sprite else 6))
            if sprite: print('SpriteFiles '+name+'={'+values+'};',file=out)
            else: print('RoomPaths '+name+'={{'+values+'}};',file=out)
