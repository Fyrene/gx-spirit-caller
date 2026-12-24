"""Generate the same resource readers for the executable and COFF inventory."""
from pathlib import Path
import script_animation
import script_archive
import script_model

def once(source,old,new):
    if source.count(old)!=1:raise ValueError(old)
    return source.replace(old,new)

def generate(main,out):
    for module in (script_animation,script_model,script_archive):
        module.generate(main,out,once)

if __name__=='__main__':
    generate(Path('../src/main'),Path('build'))
