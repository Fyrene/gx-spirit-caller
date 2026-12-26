"""Follow the radar via physical direction keys from a clean boot."""
from pathlib import Path
from ctypes import c_uint32
import sys,subprocess,os,tempfile,hashlib
from door_reference import reference,START,walk_keys

keys=walk_keys()
keys.update({i:16 for i in range(42651,42666)})
keys.update({i:64 for i in range(42690,42697)})
keys.update({42775:1,42785:1})
keys.update({i:1 for i in range(43100,46000,90)})
limit=46000
exe=Path(sys.argv[1]).resolve()
if exe.suffix=='.nds':
    last=None
    previous_deck=None
    def observe(tick,lib):
        global last,previous_deck
        t=tick-START
        if t<42650 and '--counter' not in sys.argv:return
        ram=lib.retro_get_memory_data(2)
        if not ram or lib.retro_get_memory_size(2)<0x1d4800:raise ValueError('RAM')
        def read(off):return c_uint32.from_address(ram+off).value
        scene=read(0x1040ac+0xb64)
        if '--counter' in sys.argv:
            print('clock',t,scene,read(0x1040e4),read(0x102aa0))
        if t<42650:return
        if t>=43988 and '--duel' in sys.argv:
            print('boot',t,read(0x1040e4),read(0x102aa0),read(0x2d0f2c),
                  *(read(i) for i in (0x186af4,0x194354,0x194364,0x1984e4,
                                      0x18e4dc,0x18e4e0,0x18e4e4,0x18e4e8,0x18e4ec,
                                      0x18e4f8,0x18e4fc,0x18e500,0x18e504)))
        if 43988<=t<44200 and '--models' in sys.argv and read(0x2d0f2c)==2:
            size=lib.retro_get_memory_size(2)
            count=read(0x186af4)
            start=read(0x186afc)-0x02000000
            if count!=112 or not 0<=start<=size-count*0x284:raise ValueError('object pool')
            frame=read(0x197434)
            if "--script-inputs" in sys.argv:
                values = [read(0x19743c + i * 4) for i in range(16)]
                print("inputs", t, frame, *(half for pair in values for half in (pair & 65535, pair >> 16)))
                ring = read(0x18fd08)
                print("transfers", t, frame, ring & 65535, ring >> 16, read(0x18fd0c) & 65535,
                      read(0x1040c8), read(0x1040cc), read(0x1040dc), read(0x1040e4))
            print('view',t,frame,read(0x2d1408),*(read(0x18fd10+4*i) for i in range(12)))
            for i in range(count):
                obj=start+i*0x284
                if read(obj+0x60)&1:
                    print('model',t,frame,i,*(read(obj+j) for j in
                        (0x34,0x38,0x3c,0x40,0x44,0x48,0x4c,0x50,0x60,0x64,0x68,
                         0x6c,0x70,0x74,0x78,0x7c,0x84)),int(bool(read(obj+0x27c))))
        if ((44330<=t<44400 and '--selection' in sys.argv) or
            (44440<=t<44900 and '--main-choice' in sys.argv)) and read(0x2d0f2c)==2:
            def half(addr):
                return (read(addr&~3)>>(16 if addr&2 else 0))&65535
            print('choice',t,*(read(0x2cf16c+off) for off in (0x1d20,0x1d48,0x1d4c,0x1d50,0x1d54)),
                  *(read(0x2d1410+off) for off in (0x588,0x58c)),
                  *(half(0x2d1410+off) for off in (0x590,0x592,0x594)),
                  *(half(0x2d1a9c+off) for off in (0,2)),
                  *(read(0x2d1a9c+off) for off in (28,32,36,44,56,60,64,68)),
                  *(read(0x2d0f2c+off) for off in (0xd0,0xd4)),
                  *(half(0x104bac+off) for off in (0x52,0x54,0x56)),flush=True)
            if '--main-choice' in sys.argv:
                print('action',t,*(read(0x2cf16c+off) for off in (0x1d1c,0x1d58,0x1d5c,0x1d60,0x1d64,0x1d68,0x1d70,0x1d74,0x1d78,0x1d80)),flush=True)
        if t>=43988 and '--core' in sys.argv and read(0x2d0f2c)==2:
            words=tuple(read(0x2cf16c+off) for off in (0x1d18,0x1d20,0x1d88,12,16,0x874,0x878))
            row=words+tuple(read(0x2ce950+off) for off in (0x808,0x80c))
            if row!=getattr(observe,'last_core',None):
                print('core',t,*row,flush=True)
                observe.last_core=row
        if 44648 <= t <= 44899 and '--life' in sys.argv and read(0x2d0f2c)==2:
            print('life', t, *(read(address) for address in (0x2cf16c,0x2cf16c+0x868,
                  0x2d1af8+0x24,0x2d1af8+0x28,0x2d1af8+0x54,0x2d1af8+0x5c,
                  0x2cf180,0x2cf180+0x868)))
        if t>=43988 and '--queue' in sys.argv and read(0x2d0f2c)==2:
            print('queue',t,*(read(addr) for addr in
                (0x2ce950,0x2ce954,0x2ce950+0x808,0x2ce950+0x80c,0x2ce950+0x810,
                 0x2cf16c+0x1d88,0x2d1b7c+0xc54,0x2d1b7c+0xc60,0x2d1b7c+0xc64,
                 0x2d1400,0x2d1408,0x2cf178,0x2cf17c,0x2cf178+0x868,0x2cf17c+0x868,
                 0x2cf16c+0x120,0x2cf16c+0x260,0x2d1b7c+0xc5c,0x2d1b7c+0xc8c,
                 0x2d1b7c+0xc90,0x2d1b7c+0xc94,0x2d1b7c+0xc98,0x2d1b7c+0xc9c,0x2d1b7c+0xca0)))
        if t>=43988 and '--banner' in sys.argv and read(0x2d0f2c)==2:
            n=read(0x2d1408)
            if 0<n<=104 and not hasattr(observe,'banner_done'):
                print('banner',n,*(read(0x2d0fb4+i*4) for i in range(16)),flush=True)
                if n==104:observe.banner_done=True
        if t>=43988 and '--shuffle' in sys.argv:
            import hashlib,ctypes
            def block(addr,n):
                return hashlib.sha256(ctypes.string_at(ram+addr,n)).hexdigest()
            if read(0x2d0f2c)==2 and not hasattr(observe,'dealt'):
                observe.dealt=True
                print('shuffle',t,block(0x104ce4,0x22c),read(0x2cf16c+0x1ce4),read(0x2cf16c+0x1cec),
                    *(v for base in (0x2cf16c,0x2cf16c+0x868) for v in
                      (read(base),read(base+16),block(base+0x260,80*4),block(base+0x3a0,30*4))),
                    block(0x2ce958,24),flush=True)
        now=(scene,read(0x1040ac+0xb6c))
        if scene==52 and (last is None or last[0]!=52):
            print('duel-setup',t,*(read(0x1040ac+o) for o in
                (0xb84,0xb88,0xba0,0xbbc,0xbc0,0xbc4,0xbc8,0xc38,0xc40,0xc44,0xc48)),flush=True)
        if scene==52 and '--deck-hash' in sys.argv:
            import hashlib,ctypes
            addr=0x1040ac
            def digest(offset,size):
                return hashlib.sha256(ctypes.string_at(ram+offset,size)).hexdigest()
            deck=(read(addr+0xba0),read(addr+0xba4),digest(0x104e00,264),digest(0x104cca,26))
            if deck!=previous_deck:print('opponent',t,*deck,flush=True)
            previous_deck=deck
        if scene==52 and 43409<=t<=43990 and '--janken' in sys.argv:
            print('janken',t,*(read(o) for o in (0x1040e4,0x104c4c,0x104cf4,0x102aa0,0x1059b0,
                0x1cf6c0,0x1cf72c,0x1cf730,0x1cf734,0x1cf738,0x1cf73c,0x1cf740,
                0x1cf744,0x1cf704,0x1cf708,0x1cf70c,0x1cf710)),flush=True)
        if scene==4:
            now+=(read(0x1d426c),read(0x1d4270),read(0x1d42b0)&0x1fff,
                  read(0x1d427c)&7,(read(0x1d4294)>>10)&255,read(0x1c8c40+0xfa8))
        if now!=last or t==limit-1:print('reference',t,*now,flush=True)
        last=now
    for tick,img,_ in reference.run(exe,START+limit,{START+t:(k,0,0,0) for t,k in keys.items()},observe):
        if '--janken' in sys.argv and 43409<=tick-START<=43990:
            import hashlib
            print('pair',tick-START,hashlib.sha256(img.tobytes()).hexdigest())
else:
    cmd=(['wine'] if exe.suffix=='.exe' else [])+[str(exe),'--trace']
    with tempfile.TemporaryFile() as log:
        compare='--janken' in sys.argv
        env=dict(os.environ,GX_OWNER='DeSmuME',GX_TRACE_MAP='1',GX_TRACE_STATE='1')
        if compare: env['GX_JANKEN_TRACE']='1'
        if '--reads' in sys.argv: env['GX_READ_TRACE']='1'
        if '--counter' in sys.argv: env['GX_COUNTER']='1'
        if '--shuffle' in sys.argv: env['GX_CAPTURE_DECKS']='1'
        with tempfile.TemporaryFile() as inputs:
            inputs.write(''.join(f'{keys.get(t,0)} 0 0 0\n' for t in range(limit)).encode())
            inputs.seek(0)
            with subprocess.Popen(cmd,cwd=exe.parent,stdin=inputs,stderr=log,env=env,
                    stdout=subprocess.PIPE if compare else subprocess.DEVNULL) as result:
                if compare:
                    for t in range(limit):
                        pair=result.stdout.read(256*384*2)
                        if not pair:break
                        if len(pair)!=256*384*2:raise ValueError('short frame')
                        if 43409<=t<=43990: print('pair',t,hashlib.sha256(pair).hexdigest())
        log.seek(0)
        for line in log:
            s=line.decode(errors='replace')
            if '--reads' in sys.argv and s.startswith(('read-open ','read-hit ','foreground files=','card files=')):
                print(s,end='')
            if s.startswith(('clock ','boot ','janken ','duel-setup ','duel-stage ','Unsupported','Unported','BYSC selected','Unbound')) or (
                s.startswith(('map-state ','radar-state ','state ')) and int(s.split()[1])>=42650):
                print(s,end='')
    print('exit',result.returncode)
    raise SystemExit(result.returncode)
