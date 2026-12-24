"""Cache successful COFF objects together with their exact clang diagnostics."""
import hashlib, json, os, shlex, subprocess, threading, time
from collections import Counter
from functools import lru_cache
from pathlib import Path

@lru_cache(None)
def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

class Batch:
    def __init__(self, opts):
        self.start=time.monotonic()
        self.stats=Counter()
        self.lock=threading.Lock()
        self.out=opts.out
        self.compiler=digest(opts.zig)
        free=int(next(s.split()[1] for s in Path('/proc/meminfo').read_text().splitlines()
                      if s.startswith('MemAvailable:')))//1024
        targets=getattr(opts,'parallel_targets',1)
        capacity=min(len(os.sched_getaffinity(0)),(free-2048)//768)
        opts.j=max(1,min(opts.j,capacity//targets))
        self.jobs=opts.j

    def compile(self,flags,source,obj,*,reuse=True):
        dep=obj.with_suffix('.d')
        record=obj.with_suffix('.cache.json')
        cmd=flags+['-MD','-MF',str(dep),'-c',str(source),'-o',str(obj)]
        key=[self.compiler,str(Path.cwd()),cmd]
        try:
            if not reuse: raise KeyError("forced compile")
            saved=json.loads(record.read_text())
            if (saved['key']==key and saved['obj']==digest(obj)
                and all(digest(p)==h for p,h in saved['files'].items())):
                with self.lock: self.stats['reused']+=1
                return subprocess.CompletedProcess(cmd,0,saved['diagnostics'])
        except (OSError,ValueError,KeyError):
            pass
        result=subprocess.run(cmd,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
        with self.lock: self.stats['compiled']+=1
        if result.returncode==0:
            files=shlex.split(dep.read_text().replace('\\\n',' ').split(':',1)[1])
            if not files: raise ValueError(dep)
            record.write_text(json.dumps(dict(key=key,files={p:digest(p) for p in files},
                obj=hashlib.sha256(obj.read_bytes()).hexdigest(),diagnostics=result.stdout)))
        return result

    def report(self):
        stats=dict(self.stats,jobs=self.jobs,seconds=round(time.monotonic()-self.start,2))
        (self.out/'timing.json').write_text(json.dumps(stats))
        print(stats)
