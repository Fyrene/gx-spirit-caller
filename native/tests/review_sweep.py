"""Offline screening. Print object results, never assign ledger status."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import struct
import sys
import time
from review_triage import opened, obj


def adapt(name, source):
    def edit(old,new,count=1):
        nonlocal source
        if source.count(old)!=count:
            raise ValueError((name,old))
        source=source.replace(old,new)
    if name in ('Ov011_RunStoryScript','Ov011_UpdateScript','Ov013_UpdateAcademy'):
        edit('Ov000_StartScript(SCRIPT_WORK()->script);','Ov000_StartScript(pc_take_story_code());')
        if name=='Ov013_UpdateAcademy':
            edit('Ov000Task *task;', 'Ov000Button *task;')
            edit('SCRIPT_WORK()->number = a + 1;', 'SCRIPT_WORK()->yourPack = a + 1;')
    elif name=='Ov012_ReadInput':
        assert 'if (!room->object)' in source
        for direction in range(4):
            edit(f'(nextObjects.next - 1)[room->object][{direction}]',
                 f'nextObjects.next[room->object - 1][{direction}]')
    elif name=='Ov012_UpdateRoom':
        edit('Ov000_StartScript(SysWork_GetStoryEvent()->script);','Ov000_StartScript(pc_take_story_code());',3)
        edit('i < (u32)BUTTONS','i < BUTTONS',2)
        edit('OS_SPrintf(path, gOv012_PathNoSleepYet);','OS_SPrintf(path, "%s", gOv012_PathNoSleepYet);')
    elif name=='Ov000_WriteBackgroundFilePath':
        edit('OS_SPrintf(path, gOv000_BlackBackground);','strcpy(path, gOv000_BlackBackground);')
    elif name=='Ov000_UpdateButton':
        for s in ('button->x + button->width','button->y + height'):
            edit('< '+s,'< (u32)('+s+')')
    elif name=='Ov000_DrawMenu':
        for v in ['memory','address']:
            edit('int '+v+';', 'char *'+v+';')
        edit('u32 i;', 'int i;')
        edit('(void *)(tiles + (int)Layer_GetTiles(LAYER_BG2))','(char *)Layer_GetTiles(LAYER_BG2) + tiles')
        edit('memory = (int)Layer_GetTiles','memory = Layer_GetTiles')
        edit('(char *)(tiles + memory)','memory + tiles')
        edit('next + (int)Layer_GetTiles(LAYER_BG2)','(char *)Layer_GetTiles(LAYER_BG2) + next')
        edit('(char *)address,','address,')
    elif name in ('Ov005_OpenDialog','Ov009_LayOutDialog'):
        edit('int tiles;', 'char *tiles;')
        if name=='Ov005_OpenDialog':
            edit('(int)Vram_GetBankBaseCD()', '(char *)Vram_GetBankBaseCD()')
            edit('char string[32];','char *string;')
            edit('OS_SPrintf(string, GameText_Get(TEXT_OK));','string = GameText_Get(TEXT_OK);')
            edit('Text_GetWidth(GameText_Get(TEXT_OK), 12)','Text_GetWidth(string, 12)')
        else:
            edit('(int)Vram_GetBankBaseCD()', 'Vram_GetBankBaseCD()')
            for k in ('TEXT_OK','TEXT_YES','TEXT_NO','dialog->text + TEXT_PASSWORDS'):
                call='OS_SPrintf(string.chars, GameText_Get('+k+'));'
                edit(call,call.replace('GameText_Get','"%s", GameText_Get'),2 if k.startswith('dialog') else 1)
    elif name=='func_ov002_022b9350':
        edit('int h = File_Load','void *h = File_Load')
    return source


def main():
    start=time.monotonic()
    out=Path(sys.argv[1])
    out.resolve().relative_to(Path('build').resolve())
    out.mkdir()
    flags=obj.production_flags()
    names="""OS_IsThreadAvailable Ov000_WriteBackgroundFilePath func_02088d7c Ov011_RunStoryScript
Ov011_UpdateScript Ov013_FreeAcademy Ov011_AddRadarSprites func_ov002_021d7d0c
OS_IsAlarmAvailable Ov013_UpdateAcademy func_020931e8 Ov000_UpdateButton
Ov010_UpdateTutorialPage func_02037ab8 func_ov002_022b9350 Ov012_FreeRoom
Ov017_ShowEffectWindow Memory_FreeGroups Ov000_InitScripts Ov002_ChooseFormationUnion
Ov008_DrawFrame Ov009_LayOutDialog func_ov002_021f8348 func_ov002_021facbc
func_ov002_022b53c4 Ov013_LoadBackgrounds func_020092c8 Ov005_AddKeyboardSprites
Ov005_OpenDialog Ov012_UpdateRoom func_ov002_02244554 func_ov002_021f52f0
Ov012_ReadInput func_ov002_02216a08 Ov015_UpdateMessage func_ov002_02210810
Ov018_InitTitle Ov010_OpenTutorialPage func_ov002_0229a414 Ov000_DrawMenu""".split()
    jobs=[(r['name'],r,p) for r,p in opened({'scene-sweep'}) if r['name'] in names and len(p)==2]
    assert len(set(names))==len(jobs)==40
    sys.path.insert(0,str(Path.cwd()))
    from prepare import read_file
    rom=Path(sys.argv[2]).read_bytes()
    for lang in 'JEGFIS':
        idx,txt=(read_file(rom,'bin/GAME_'+key+'_'+lang+'.bin',ignore_case=True) for key in ('Indx','Text'))
        for num in (29,30,31,0x1b8+2,0x1b8+11):
            a,b=struct.unpack_from('<II',idx,num*4)
            m=txt[a:b].split(bytes(1))[0]
            assert m and b'%' not in m and len(m)<(32 if num==31 else 256) and len(m)<b-a
    assert 'gOv000_BlackBackground[] = "bg2d/blackBG.LZ5bg";' in Path('pc/story_services.c').read_text()
    assert 'gOv012_PathNoSleepYet[] = "BSC/SYSMSG_NOSLEEP_YET.bysc";' in Path('pc/room_paths.c').read_text()

    def test(job):
        name,r,((eur,b),(src,a))=job
        unit=Path(r['native']).relative_to('native')
        folder=out/name
        folder.mkdir()
        path=folder/unit.name
        body=adapt(name,eur[slice(*b)])
        body,rule=obj.adapt(name,src,a,eur,b,body)
        candidate=src[:a[0]]+body+src[a[1]:]
        result=[name,rule]
        for target in obj.TARGETS:
            def build(label,s):
                return obj.build(path,target,label,folder,s,unit.parent,flags[target,str(unit)])
            new,err=build('eur',candidate)
            if not new:
                result.append('error:'+err[:60])
                continue
            old,err=build('native',src)
            assert old,err
            assert name in obj.sp.check_output(['nm','-g','--defined-only',new],text=True).split()
            result.append(obj.compare(old,new)[0])
        return '\t'.join(result)
    with ThreadPoolExecutor(3) as executor:
        rows=list(executor.map(test,jobs))
    (out/'results.tsv').write_text('\n'.join(rows)+'\n')
    print(len(jobs),round(time.monotonic()-start,2),'seconds')
    for row in rows:
        if 'error:' not in row:
            print(row)

if __name__=='__main__':
    main()
