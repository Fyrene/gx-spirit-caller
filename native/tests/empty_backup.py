"""Format an empty private backup by booting the independent EUR game."""
import hashlib,os,sys,tempfile
from pathlib import Path
from reference import capture
previous=Path.cwd()
with tempfile.TemporaryDirectory(dir='build') as scratch:
    root=Path(scratch).resolve()
    directory=root/'rom'
    directory.mkdir()
    run=capture(sys.argv[1],1340,{},directory)
    try:
        for tick,image,state in run:
            if tick==1200: break
    finally:
        run.close()
        os.chdir(previous)
    data=(root/'private-eur.dsv').read_bytes()
    if hashlib.sha256(data).hexdigest()!='3a814ce4dd08610b6b86dd630a4b0e468523a2025e0eb1550b2c1d5e489791cf':
        raise ValueError('unexpected initial backup')
    path=Path('build/reference/empty-eur.dsv')
    path.parent.mkdir(exist_ok=True)
    if path.exists():
        if path.read_bytes()!=data:raise ValueError('conflicting backup')
    else:
        with path.open('xb') as out: out.write(data)
    print('Initial EUR backup verified')
