"""Rebind complete EUR encounter bodies to the field contracts checked in C."""
from pathlib import Path
import tempfile
import re
from review_objects import production_flags, build, compare, TARGETS

flags=production_flags()
def verify(name,entry,edits,queues):
    unit=Path('pc',name+'.c')
    native=unit.read_text()
    original=Path('../src/main',name+'.c').read_text()
    assert original.count(entry)==native.count(entry)==1
    source=original[original.index(entry):]
    for old,new in edits:
        assert old in source,(name,old)
        source=source.replace(old,new)
    source,n=re.subn(r'(?:obj|\(\(Object \*\)\(s \+ 0x810\)\))->result = ((?:Ov000_LoadScript|Story_LoadDuelistScript)\([^;]+\));',
                     r'pc_queue_story_code(\1);',source)
    assert n==queues
    candidate=native[:native.index(entry)]+source
    with tempfile.TemporaryDirectory(dir='build',prefix='review-story-') as scratch:
        directory=Path(scratch)
        for target in TARGETS:
            objects=[]
            for label,text in [('native',native),('eur',candidate)]:
                obj,msg=build(directory/unit.name,target,label,directory,text,unit.parent,flags[target,str(unit)])
                if not obj:
                    raise ValueError((name,msg))
                objects.append(obj)
            status,digest=compare(*objects)
            print(name,target,status,digest[:12])
            if status!='equal':
                raise ValueError(name)

owner=[
    ('char *s = GetSystemWork();','SystemWork *sys = SYSTEM_WORK(); ScriptWork *event = SCRIPT_WORK();'),
    ('W(0x918)','sys->storyStep'),('W(0x814)','event->nextScene'),
    ('W(0x820)','event->flags'),('*(int *)(gSave + 0x938)','sys->spiritDuel'),
    ('ID','event->duelist')]
assert 'return SysWork_GetDuelist();' in Path('../src/main/func_02018a2c.c').read_text()
verify('Story_PrepareScript','char *Story_PrepareScript(void)',owner+[
    ('W(0x8e8) &= ~0x80000','sys->showWindow = 0'),
    ('W(0x8e8) &= ~0x100000','sys->hideWindow = 0'),
    ('W(0x8e8) |= 0x80000','sys->showWindow = 1'),
    ('W(0x8e8) |= 0x100000','sys->hideWindow = 1'),
    ('W(0x828) &= ~0x2000000','event->chapterLoaded = 0'),
    ('W(0x828) |= 0x2000000','event->chapterLoaded = 1'),
    ('W(0x828) &= ~0x1000000','event->noEvent = 0'),
    ('W(0x81c) &= ~0xf','event->trigger = 0'),
    ('W(0x810)','event->scriptRef'),('W(0x818)','event->chapterScript'),
    ('StoryEvent_HandleDuelEnd(s + 0x810)','StoryEvent_HandleDuelEnd(event)'),
    ('s + 0x810','(char *)event'),('func_02018a2c()','func_02018a2c(sys)')],0)
verify('StoryEvent_HandleDuelEnd','void StoryEvent_HandleDuelEnd(',[
    ('Object *obj','ScriptWork *obj'),('obj->mode','obj->trigger'),
    ('obj->flags','obj->duelist'),('obj->events','obj->flags')],5)
verify('func_0201bfb4','roll(void) {',owner+[
    ('((u64)(unsigned int)','('),('func_02018a2c(s)','func_02018a2c(sys)'),
    ('(Object *)(s + 0x810), id','event, id'),
    ('roll() < chance','roll() < (unsigned)chance'),
    ('*(unsigned int *)((char *)Duelist_GetState(id) + 8) &= ~0x100','Duelist_GetState(id)->met = 0'),
    ('W(0x82c) &= ~0x1f0000','event->duelKind = 0')],1)
