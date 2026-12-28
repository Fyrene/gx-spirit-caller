"""Reject altered forwarding, missing edges, bad prototypes and escaped pointers."""
from pathlib import Path
from review_relays import Relays,wrapper,check,SRC
from review_objects import addresses,EXCLUDED

r=Relays(addresses(),EXCLUDED)
assert all(fn+'.c' not in EXCLUDED for fn in r.relays)
fit='func_ov002_021e9e58'
caller='Ov002_ResolveRouletteBarrel'
p=[('void *','self'),('void *','arg')]
include='#include "fits/fits.h"'
send='Ov002_StartSlotSelection(0, 0, (int)'+fit+');'
assert r.rewrite(caller,send,p,include)==(send.replace('(int)','fit_'),'relay-abi')
bad=[(caller,send,p,''),(caller,send,None,include),
     (caller,send.replace('0, 0','0'),p,include),
     (caller,send.replace('SlotSelection','Other'),p,include),
     (caller,send.replace('(int)','(short)'),p,include),
     (caller,send.replace(fit,fit+'+1'),p,include),
     ('Ov002_ResolveFuhRinKaZan',send,p,include)]
for args in bad:
    assert r.rewrite(*args)==(args[1],'original')
r.registered.remove(fit)
assert r.rewrite(caller,send,p,include)==(send,'original')
src=Path('pc/fits',fit+'.c').read_text()
orig=(SRC/(fit+'.c')).read_text()
assert wrapper(fit,src,orig)
assert not wrapper(fit,src.replace('card, side, slot','card, slot, side'),orig)
assert not wrapper(fit,src,orig.replace('int idx','short idx'))
fn='func_ov002_021ff500'
src=Path('pc/activate',fn+'.c').read_text()
orig=(SRC/(fn+'.c')).read_text()
assert check(fn,src,orig)
assert not check(fn,src.replace('card, context != 0','context, card != 0'),orig)
assert not check(fn,src,orig+'\nint used = unused1;')
call=fn+'(self, arg)'
header='#include "activate/checks.h"'
caller='Ov002_StartDarkMagicianOfChaos'
assert r.rewrite(caller,call,p,header)==('check_'+call,'relay-abi')
for params in [p[:1],p[:1]+[('int','arg')]]:
    assert r.rewrite(caller,call,params,header)==(call,'original')
print(len(r.relays),'eligible wrappers, 14 rejection checks passed')
