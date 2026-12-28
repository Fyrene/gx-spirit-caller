"""Verify the entry gates and all seven initial object limits."""
from pathlib import Path
import sys
from review_ai_choice import compare_batch

def project(name,s):
    if name=='ScriptPlayer_Init':
        assert 'int *p = data_02194340;' in s
        return s.replace('int *p = data_02194340;', 'PcScriptPlayer *p = &data_02194340;').replace(
            'Fill32(0, p, 0x30f4);','memset(p,0,sizeof *p);').replace(
            'p[i + 6]','p->sizes[i]').replace('p[6]','p->sizes[0]')
    assert s.count('Player *player')==1
    return s.replace('Player *player','PcScriptPlayer *player')

negative={'ScriptPlayer_Init':('i < 7','i < 6'),
          'ScriptPlayer_Update':('case 1: Script_UpdateAll','case 3: Script_UpdateAll'),
          'ScriptPlayer_Draw':('case 2: Script_DrawAll','case 3: Script_DrawAll')}
compare_batch(Path(sys.argv[1]),'script-gates',negative.keys(),project,negative)
