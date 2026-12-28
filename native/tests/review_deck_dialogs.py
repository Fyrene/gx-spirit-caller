"""Restrict the three deck text deltas to reviewed operations (audit only)."""
from pathlib import Path
import re

def source(name):
    return Path('../src/overlay006/Ov006_'+name+'.c').read_text()

def target(name):
    return Path('pc/deck/Ov006_'+name+'.c').read_text()

# Only remove the unused outer j, never the number rendering loop indices.
s=source('DrawListRows').replace('    int i;\n    int j;\n    int k;', '    int i;\n    int k;')
s=s.replace('                    /* Without the cast to int the loop has other registers. */\n','')
s=s.replace('(char *)(int)buffer','buffer')
s,n=re.subn(r'func_02094688\(name, (buffer|relatedBuffer), (len|length|30)\)',r'memcpy(\1, name, \2)',s)
assert n==4 and s==target('DrawListRows').replace('#include <string.h>\n','')

def body(text):
    assert text.count('    DialogLayout *layout;')==1
    return text.split('    DialogLayout *layout;')[1]

s=body(source('OpenDialog')).replace('dialog->argument = argument;', 'dialog->card = card;\n    dialog->recipe = recipe;')
s=s.replace('data_020fbd50','duel_script_header(PC_CARD_DIALOG)')
assert s==body(target('OpenDialog'))
assert 'return open_dialog(dialog, number, card, 0);' in target('OpenDialog')
assert 'return open_dialog(dialog, number, 0, recipe);' in target('OpenDialog')

s=source('DrawDialogTexts').replace('((Deck *)dialog->argument)->','dialog->recipe->')
s=s.replace('dialog->argument','dialog->card').replace('sprintf(buffer, text,','snprintf(buffer, sizeof buffer, text,')
s=s.replace('sprintf(buffer, text);','snprintf(buffer, sizeof buffer, "%s", text);')
assert s==target('DrawDialogTexts').replace('#include <stdio.h>\n','')
print("3 deck text bodies restricted to reviewed deltas")
