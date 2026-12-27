"""Private, headless test oracle only. Never linked with the native executable."""
from ctypes import (CDLL, CFUNCTYPE, POINTER, Structure, c_bool, c_char_p, c_int,
                    c_int16, c_size_t, c_uint, c_void_p, cast, byref, string_at)
from pathlib import Path
import os
import hashlib
import tempfile
import numpy as np


class Content(Structure):
    _fields_=[("path",c_char_p),("data",c_void_p),("size",c_size_t),("meta",c_char_p)]

class Variable(Structure):
    _fields_=[("key",c_char_p),("value",c_char_p)]

class SystemInfo(Structure):
    _fields_=[("name",c_char_p),("version",c_char_p),("ext",c_char_p),
              ("path",c_bool),("extract",c_bool)]

options={b"desmume_firmware_language":b"French",b"desmume_screens_layout":b"top/bottom",
         b"desmume_screens_gap":b"0",b"desmume_pointer_type":b"touch",
         b"desmume_pointer_mouse":b"enabled",b"desmume_pointer_stylus_jitter":b"disabled"}
fmt=0
last=None
pressed=set()
pointer=None
folder=b"."

@CFUNCTYPE(c_bool,c_uint,c_void_p)
def environment(cmd,data):
    global fmt
    if cmd==10:
        fmt=cast(data,POINTER(c_uint))[0]
        return fmt in (0,1,2)
    if cmd in (9,30,31):
        cast(data,POINTER(c_char_p))[0]=folder
        return True
    if cmd==3:
        cast(data,POINTER(c_bool))[0]=True
        return True
    if cmd==15:
        var=cast(data,POINTER(Variable))[0]
        var.value=options.get(var.key)
        return bool(var.value)
    if cmd==17:
        cast(data,POINTER(c_bool))[0]=False
        return True
    if cmd==39:
        cast(data,POINTER(c_uint))[0]=2
        return True
    return cmd in (11,16,18)

@CFUNCTYPE(None,c_void_p,c_uint,c_uint,c_size_t)
def video(data,w,h,pitch):
    global last
    if data:
        last=(w,h,pitch,string_at(data,pitch*h))

@CFUNCTYPE(None)
def poll():
    pass

@CFUNCTYPE(c_int16,c_uint,c_uint,c_uint,c_uint)
def read(port,device,index,key):
    if port: return 0
    if device==1: return int(key in pressed)
    if device==6 and pointer:
        return (round((pointer[0]+0.5)*65534/256)-32767,
                round((pointer[1]+192.5)*65534/384)-32767,1,1)[key] if key<4 else 0
    return 0

@CFUNCTYPE(None,c_int16,c_int16)
def audio(left,right):
    pass

@CFUNCTYPE(c_size_t,c_void_p,c_size_t)
def batch(data,n):
    return n

def frame():
    w,h,pitch,buf=last
    if (w,h,fmt)!=(256,384,2): raise ValueError((w,h,pitch,fmt))
    rgb=np.frombuffer(buf,"<u2").reshape(h,pitch//2)[:,:w]
    return (rgb>>11)|((rgb>>1)&992)|((rgb&31)<<10)

def run(rom,limit,events,observe=None,*,backup_output=None):
    # This core writes its backup one level above the ROM directory.
    # Isolate both levels so a SaveGame test cannot change the next boot.
    with tempfile.TemporaryDirectory(dir="build") as scratch:
        previous=Path.cwd()
        directory=Path(scratch)/"rom"
        directory.mkdir()
        # An unformatted backup adds a first-use prompt. Freeze the empty
        # formatted EUR backup used for the original seven sequences.
        blank=Path("build/reference/empty-eur.dsv").read_bytes()
        if hashlib.sha256(blank).hexdigest()!="3a814ce4dd08610b6b86dd630a4b0e468523a2025e0eb1550b2c1d5e489791cf":
            raise ValueError("wrong initial backup")
        (Path(scratch)/"private-eur.dsv").write_bytes(blank)
        try:
            yield from capture(rom,limit,events,directory,observe)
        finally:
            os.chdir(previous)
        if backup_output is not None:
            # Only the disposable device created in this invocation.
            with Path(backup_output).open("xb") as target:
                target.write((Path(scratch)/"private-eur.dsv").read_bytes()[:0x40000])

def capture(rom,limit,events,directory,observe=None,*,continue_save=False):
    global pressed,pointer
    rom=Path(rom).resolve()
    data=rom.read_bytes()
    if hashlib.sha1(data).hexdigest()!="1da50df7c210fae96dc69b3825554b9ce13b4f75":
        raise ValueError("Unexpected EUR ROM")
    os.chdir(directory)
    lib=CDLL("/usr/lib64/libretro/desmume2015_libretro.so")
    for name,fn in [("environment",environment),("video_refresh",video),("input_poll",poll),
                    ("input_state",read),("audio_sample",audio),("audio_sample_batch",batch)]:
        getattr(lib,"retro_set_"+name)(fn)
    lib.retro_init()
    lib.retro_get_memory_data.restype=c_void_p
    lib.retro_get_memory_size.restype=c_size_t
    info=SystemInfo()
    lib.retro_get_system_info(byref(info))
    print(info.name,info.version,info.path,flush=True)
    content=Content(b"private-eur.nds",cast(c_char_p(data),c_void_p),len(data),None)
    if info.path:
        Path("private-eur.nds").write_bytes(data)
        content.data=None
    lib.retro_load_game.restype=c_bool
    if not lib.retro_load_game(byref(content)): raise ValueError("load failed")
    try:
        state=None
        checkpoint=730 if 561 in events else 1340
        # The fresh-game map checkpoint is not part of Continue. Validate
        # its saved room entry instead in the caller's observation callback.
        if continue_save and observe is None:
            raise ValueError("Continue needs an independent scene observer")
        for tick in range(limit if continue_save else max(limit,checkpoint+16)):
            pad,touch,x,y=events.get(tick,(0,0,0,0))
            pressed={key for i,key in enumerate((8,0,2,3,7,6,4,5,11,10,9,1)) if pad&(1<<i)}
            pointer=(x,y) if touch else None
            lib.retro_run()
            if observe: observe(tick,lib)
            if tick>=510:
                expected=frame()
                if not continue_save and tick==checkpoint:
                    # Independent EUR state check at the first map initialization.
                    ram=lib.retro_get_memory_data(2)
                    if not ram or lib.retro_get_memory_size(2)<0x1d4820:
                        raise ValueError("libretro main RAM unavailable")
                    def integer(offset):
                        return c_int.from_address(ram+offset).value
                    scene=integer(0x1040ac+0xb64)
                    step=integer(0x1040ac+0xb6c)
                    x,y,scale=(integer(0x1d4000+k) for k in (0x258,0x25c,0x254))
                    def display(index):
                        base=0x1c7530+44*index
                        level=(integer(base+8)>>10)&63
                        return integer(base+12)&31,level-64 if level>=32 else level
                    a,b=display(0),display(1)
                    state=(f"map setup step={step} camera={x},{y} scale={scale} "
                           f"planes={a[0]:02x},{b[0]:02x} brightness={a[1]},{b[1]}")
                    if scene!=4 or step!=1:
                        raise ValueError((scene,step))
                    # Inspect the actor records after initialization, independently
                    # of the earlier (black) frame used for the display comparison.
                if not continue_save and tick==checkpoint+15:
                    def checksum(data):
                        value=0
                        for byte in data:
                            value=(31*value+byte)&0xffffffff
                        return value
                    records=b"".join(string_at(ram+0x1d41a0+20*i,16) for i in range(5))
                    tiles,mapping,base,flags=(integer(0x1d403c+k) for k in (0x28c,0x290,0x294,0x29c))
                    if not 0x02000000<=base<=0x02400000-5220:
                        raise ValueError("Invalid area file pointer")
                    area=string_at(ram+base-0x02000000,5220)
                    state=(state,f"actors={checksum(records):08x} area={checksum(area):08x} "
                           f"map={mapping-base} tiles={tiles-base} flags={flags&7}")
                if not continue_save and tick==checkpoint+32:
                    # After the covered location transition, while both displays
                    # are still black, read the independent game's selection.
                    region=(integer(0x1d403c+0x268)>>5)&15
                    place=integer(0x1d403c+0x280)&255
                    current=integer(0x1c758c+0x30)
                    state+=("map region=%d place=%d bg=%d page=%d" %
                            (region,place,(current>>8)&255,(current>>16)&31),)
                yield tick,expected,state
    finally:
        lib.retro_unload_game()
        lib.retro_deinit()
