"""Control the consolidated audit independently of any old positive result."""
import csv
from pathlib import Path
import sys
from review_objects import Batch


def read(directory):
    with (Path(directory)/'report.tsv').open() as f:
        return [r for r in csv.DictReader(f,delimiter='\t') if r['variant']]


def collect(directories):
    out={}
    for path in directories:
        for r in read(path):
            k=r['module'],r['address'],r['name']
            if k in out:
                raise ValueError(('overlap',k))
            out[k]=r
    return out


if __name__=='__main__':
    combined=collect(sys.argv[1:2])
    separate=collect(sys.argv[2:])
    if combined!=separate or not combined:
        raise ValueError('separate and combined reports differ')
    rules=Batch.__new__(Batch)
    rules.prior={(m,n) for m,_,n in separate}
    rules.retained(combined.values())
    first=next(k for k,r in combined.items() if r['host']==r['win64']=='equal')
    old=combined.pop(first)
    for extra in [[],[old,old],[dict(old,win64='relocations')],[dict(old,host='compile')],
                  [dict(old,variant='other')],[dict(old,address='0x00000000')]]:
        try:
            rules.retained([*combined.values(),*extra])
        except ValueError:
            continue
        raise AssertionError(extra)
    print(len(separate),'identical report rows, 6 negative controls')
