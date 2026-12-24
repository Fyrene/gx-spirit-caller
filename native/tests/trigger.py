"""Reach the event from a fresh title, varying the duration of two readiness gates."""
import os
import re
import subprocess
def run(window,transition,slow=0,pause=0):
    data=b"".join(b"1 0 0 0\n" if t in (40,110) else b"0 0 0 0\n" for t in range(340))
    p=subprocess.run(["./trigger-test","--trace"],cwd="build",input=data,
        env=dict(os.environ,EXTRA_SECTORS="0",VM_HOLD=str(pause),SLOW_SECTORS=str(slow),WINDOW_HOLD=str(window),TRANSITION_HOLD=str(transition)),
        stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,check=True)
    assert p.stderr.count(b"BYSC selected /BSC/CH01_1_0.bysc")==1,p.stderr
    m=re.search(rb"VM first=(\d+) window=(\d+) transition=(\d+)",p.stderr)
    assert m and tuple(map(int,m.groups()[1:]))==(window,transition),p.stderr
    resume=re.search(rb"VM resumed=(\d+)",p.stderr)
    assert resume and int(resume[1])==int(m[1])+pause+1,p.stderr
    if pause:
        print(re.search(rb"VM held=.*",p.stderr)[0].decode(),resume[0].decode())
    clocks=re.findall(rb"card files=(\d+) sectors=(\d+) expanded=(\d+) ticks=(\d+)",p.stderr)
    assert len(clocks)==2,p.stderr
    frames=sum((int(c[3])+263*2130-1)//(263*2130) for c in clocks)
    background=p.stderr.split(b"map region=2 place=6 bg=50 page=0")[-1].split(b"BYSC selected")[0]
    bg=re.findall(rb"foreground files=.*?ticks=(\d+)",background)
    assert len(bg)==1,p.stderr
    frames+=int(bg[0])//(263*2130)
    print(m[0].decode(),"transfer intervals",frames)
    return int(m[1]),frames
base,duration=run(0,0)
for w,t in [(7,0),(0,13),(7,13)]:
    assert run(w,t)==(base+w+t,duration)
late,slower=run(0,0,1)
assert slower>duration and late-base==slower-duration
assert run(0,0,pause=17)==(base,duration)

def foreground(extra):
    # Keep the reference sea-dialogue inputs. Slow only reads made after VM startup.
    data=b"".join(b"1 0 0 0\n" if t in (40,110,1039) else b"0 0 0 0\n" for t in range(1300))
    p=subprocess.run(["./trigger-test","--trace"],cwd="build",input=data,
        env=dict(os.environ,EXTRA_SECTORS=str(extra),SLOW_SECTORS="0",WINDOW_HOLD="0",
                 VM_HOLD="0",TRANSITION_HOLD="0"),stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,check=True)
    elapsed=re.findall(rb"foreground files=.*?expanded=[1-9]\d* ticks=(\d+)",p.stderr.split(b"BYSC selected")[-1])
    observed=re.findall(rb"VM after read pc=(\d+) stalled=(\d+)",p.stderr)
    assert [int(pc) for pc,_ in observed]==[12,45],p.stderr
    gaps=[int(n) for _,n in observed]
    assert gaps==[int(t)//(263*2130) for t in elapsed],p.stderr
    print("sector cost",1+extra,"background and portrait skipped updates",gaps)
    return gaps
normal=foreground(0)
delayed=foreground(3)
assert all(a<b for a,b in zip(normal,delayed))
