"""Run from native with the EUR image path and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile

rom = str(Path(sys.argv[1]).resolve())
base = Path(__file__).resolve().parent
flags = '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()

def body(path, signature):
    text = Path(path).read_text()
    start = text.index(signature)
    return text[start:text.index('\n}',start)+2]

def run(group, number, units, reference, extra='', init=''):
    opts = ['-iquote','pc/'+group]
    if group in ('password','credits'):
        opts += '-include pc/list/game/ov005_local.h -include pc/display_regs.h'.split()
    content = (base/f'review_{group}_edge.inc').read_text()
    content = content.replace('/* EUR */', reference).replace('/* PC */',extra).replace('/* INIT */',init)
    if group=='academy':
        update=body('../src/overlay013/Ov013_UpdateAcademy.c','int Ov013_UpdateAcademy')
        update=update.replace('Ov013_UpdateAcademy','eur_update').replace('Ov000Task *task','Ov000Button *task')
        update=update.replace('SCRIPT_WORK()->script','oldCode').replace('SCRIPT_WORK()->number','((unsigned char *)SCRIPT_WORK())[26]')
        content=content.replace('/* UPDATE */',update)
    with tempfile.TemporaryDirectory() as tmp:
        fixture = Path(tmp)/'edge.c'
        fixture.write_text(content)
        for t,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc = shlex.split(compiler)+flags+opts
            if group=='academy':
                sp.run(cc+['-c','pc/Ov000_InitScripts.c','-o',Path(tmp)/'script.o'],check=True)
            if group=='story':
                sp.run(cc+['-c','pc/ov011_script.c','-o',Path(tmp)/'story.o'],check=True)
            for unit in units:
                sp.run(cc+['-c',f'pc/{group}/Ov{number}_{unit}.c','-o',Path(tmp)/'full.o'],check=True)
            exe = Path(tmp)/(t+'.exe')
            sp.run(cc+[fixture,f'build/direct/{t}/libgxpc.a','-lm','-o',exe],check=True)
            def execute(*args):
                sp.run((['wine'] if t=='win64' else [])+[exe,prefix+rom,*args],cwd='build/solo',check=True)
            prefix='Z:' if t=='win64' else ''
            if group=='password':
                images=[Path(tmp)/str(i) for i in range(2)]
                for i,path in enumerate(images):
                    execute(str(i),prefix+str(path))
                if images[0].read_bytes()!=images[1].read_bytes():
                    raise ValueError('initial video state differs')
                print(t,'six password initializations match',flush=True)
            else:
                execute()

def academy():
    def source(name):
        return body(f'../src/overlay013/Ov013_{name}.c','void Ov013_'+name).replace('Ov013_'+name,'eur_'+name)
    menu = source('OpenPlaceMenu').replace('unsigned long text = (unsigned long)','char *text = ').replace('int size;', 'int size = -1;')
    bg = source('LoadBackgrounds').replace('BackgroundPaths files;', '(void)unk0; struct { const char *paths[2]; } files;').replace(
        'files = data_ov013_021cb750.backgrounds;', 'memcpy(files.paths, data_ov013_021cb750.backgrounds, sizeof files.paths);')
    helper = 'static inline void setLoad'
    assert body('../src/overlay013/Ov013_LoadBackgrounds.c',helper)==body('pc/academy/Ov013_LoadBackgrounds.c',helper)
    script = body('../src/overlay000/Ov000_InitScripts.c','void Ov000_InitScripts')
    script = script.replace('void Ov000_InitScripts','void eur_init_scripts').replace('CardData_SetWork(gOv000_CardDataWork)','pc_bind_card_tables(&eur_cards)').replace('PackText_SetWork(gOv000_PackNamesWork)','PackText_SetWork(&eur_packs)')
    run('academy','013',['OpenPlaceMenu','LoadBackgrounds','FreeAcademy','UpdateAcademy'],menu+'\n'+bg+'\n'+source('FreeAcademy')+'\n'+script)

def password():
    folder = Path('../src/overlay009')
    init = (folder/'Ov009_InitPassword.c').read_text()
    init = init[init.index('#define MUSIC_MA1'):]
    init = '\n'.join(line for line in init.splitlines() if not line.startswith('extern void Text_LoadFontsTo'))
    for addr,dst in [('07000000','host_oam'),('07000400','host_oam+1024'),('05000000','host_palette'),
                     ('05000400','host_palette+1024'),('06800000','host_vram')]:
        init = init.replace('(void *)0x'+addr,dst)
    init = init.replace('CardData_SetWork(gOv009_GameText)', 'CardData_SetWork(&gOv009_GameText)').replace('int Ov009_InitPassword(', 'int eur_init(')
    layout = body(folder/'Ov009_LayOutDialog.c','int Ov009_LayOutDialog')
    layout = layout.replace('int tiles;', 'char *tiles;').replace('(int)Vram_GetBankBaseCD()', 'Vram_GetBankBaseCD()')
    layout = layout.replace('int Ov009_LayOutDialog(', 'int eur_layout(')
    finish = body(folder/'Ov009_FinishPassword.c','int Ov009_FinishPassword').replace('int Ov009_FinishPassword(', 'int eur_finish(')
    finish = finish.replace('(int)Ov021_RunCreditsScene','Ov021_RunCreditsScene')
    run('password','009',['InitPassword','FinishPassword','LayOutDialog'],layout+'\n'+finish,
        body('pc/password/Ov009_FinishPassword.c','void pc_discard_password').replace('pc_discard_password','observed_discard')+'\n'+
        body('pc/password/Ov009_FinishPassword.c','int Ov009_FinishPassword').replace('pc_discard_password','observed_discard').replace('Ov009_FinishPassword','observed_finish'),init)

def credits():
    ref = body('../src/overlay021/Ov021_RunCreditsScene.c','int Ov021_RunCreditsScene')
    run('credits','021',['RunCreditsScene'],ref.replace('int Ov021_RunCreditsScene','int eur_run').replace('(int)Ov009_RunPasswordScene','Ov009_RunPasswordScene'))

def story():
    def pair(src, prefix):
        direct = body(src,'int Ov011_RunStoryScript').replace('Ov011_RunStoryScript',prefix+'_run')
        update = body(src,'void Ov011_UpdateScript').replace('Ov011_UpdateScript',prefix+'_update')
        code = direct+"\n"+update
        return code.replace("SCRIPT_WORK()->script","legacy") if prefix=="eur" else code
    eur = '../src/overlay011/ov011_script.c'
    pc = 'pc/ov011_script.c'
    helper = 'static inline int isWindowWanted'
    assert body(eur,helper)==body(pc,helper)
    run('story','011',[],body(pc,helper)+'\n'+pair(eur,'eur'),pair(pc,'pc'))

if __name__=='__main__':
    groups = {f.__name__: f for f in (academy, password, credits, story)}
    for group in sys.argv[2:] or groups:
        groups[group]()
