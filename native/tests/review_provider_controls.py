"""Negative controls for offline provider substitutions. Run from native."""
from review_objects import addresses, EXCLUDED
from review_providers import registry, rewrite

refs,fits=registry(addresses(),EXCLUDED)
assert ('7','func_ov002_02270184') in refs
assert fits['func_ov002_021f27b4']=='fit_func_ov002_021f27b4'
assert fits['func_ov002_022410f0']=='func_ov002_022410f0'
assert not any(f+'.c' in EXCLUDED for f in fits)
cases=[
    'func_ov002_02259324((int)func_ov002_02270184);',
    'func_ov002_022592ec((int)unknown);',
    'func_ov002_022592ec((int)func_ov002_02270184 + 1);',
    'func_ov002_022592ec((int)func_ov002_02270184, 0);',
    'Ov002_StartSlotSelection(p,c,(int)unknown);',
    'Other(p,c,(int)func_ov002_021f27b4);',
    'func_ov002_021ae400(p, 0x80);',
    'char b[128];func_ov002_021ae400(p,(int)b);',
    'char *b;Ov002_AskYesNo((int)b);',
    'char b[256];return Ov002_AskYesNo((int)b);',
    'char b[256];Ov002_FormatText(b,b,Card_GetName(2));',
    'char b[256];Ov002_FormatText(b,0x20000,Card_GetName(2));',
    'char b[256];func_ov002_0229cf10(b,2,-1);',
    'char b[256];func_ov002_0229cf10(b,2,count);',
    'char b[256];func_ov002_0229cf10(b,2,0xffffffff);',
    'char b[256];/* Ov002_AskYesNo((int)b); */',
    'char b[256];puts("Ov002_AskYesNo((int)b);");',
]
for test in cases:
    body='{'+test+'}'
    assert rewrite(body,refs,fits)==(body,'original'),test
test='{char b[256];func_ov002_0229cf10(b,2,3);Ov002_AskYesNo((int)b);return 47;}'
assert rewrite(test,refs,fits)[0]=='{char b[256];pc_request_number(b,DialogText_Get(2),3);pc_show_prompt_text(1,b,0);return 47;}'
print(len(cases),'refusals and literal, buffer, callback contracts OK')
