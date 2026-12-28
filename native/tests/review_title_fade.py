"""Compare the title fade and whirl sprite calls with their EUR bodies."""
from pathlib import Path
import os
import shlex
import subprocess
import tempfile

eur = Path('../src/overlay018/ov018_title.c').read_text()
unit = Path('pc/title/ov018_title.c')
pc = unit.read_text()

def function(text, signature):
    start = text.index(signature)
    return text[start:text.index('\n}', start)+2] + '\n'

prefix = pc[:pc.index('Title gOv018_Title = {0};')+len('Title gOv018_Title = {0};')]
for helper in ('static inline void startTimer', 'static inline void setPriority'):
    if function(pc, helper) != function(eur, helper):
        raise ValueError(helper)
    prefix += '\n' + function(pc, helper)
fields = eur[eur.rindex('typedef struct', 0, eur.index('} DisplayControl;')):eur.index('} DisplayControl;')+17]
name = 'Ov018_FadeInTitle'
ref = function(eur, 'int '+name).replace(name, 'reference')
ref = ref.replace('0x04000000', '(host_io+0)').replace('0x04001000', '(host_io+4096)')
test = r"""
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) abort(); } while (0)
_Alignas(4) unsigned char host_io[0x2000];
static int music, events[16], used;
static void event(int v){ CHECK(used<16); events[used++]=v; }
static void bright(u16 *reg,int v){
    CHECK(reg==REG_MASTER_BRIGHT || reg==REG_DB_MASTER_BRIGHT);
    event(reg==REG_MASTER_BRIGHT?10:11);
    event(v);
    *reg=(u16)v;
}
static int play(int id,int flags,int volume,int fade){
    CHECK(id==48 && flags==1 && !volume && fade==-1);
    event(3);
    return 1;
}
#define Sound_GetCurrentMusic() (event(1),music)
#define func_020379f8(id) event(2+(id))
#define Sound_PlayMusic play
#define GX_DispOn() event(4)
#define GXx_SetMasterBrightness_ bright
"""
main = r"""
int main(void){
    static unsigned char io[sizeof host_io];
    static Title state;
    int trace[16], words=0, result=0, count=0;
    for(int bits=0;bits<1024;bits++) for(music=-1;music<=0;music++)
    for(int frame=30;frame>=0;frame--){
        for(int pass=0;pass<2;pass++){
            memset(host_io,bits&255,sizeof host_io);
            REG_DISPCNT=(0xdead00efu & ~0x1f00u) | ((bits&31)<<8);
            REG_DB_DISPCNT=(0x123400abu & ~0x1f00u) | ((bits>>5)<<8);
            memset(&gOv018_Title,0,sizeof state);
            startTimer(FRAMES(30));
            gOv018_Title.phaseTimer=frame?FRAMES(frame):ONE_FRAME/2;
            used=0;
            int value=pass?Ov018_FadeInTitle():reference();
            CHECK(value==(frame<=1));
            if(!pass){
                result=value;
                memcpy(io,host_io,sizeof io);
                memcpy(&state,&gOv018_Title,sizeof state);
                words=used;
                memcpy(trace,events,used*sizeof(int));
            }else{
                CHECK(value==result && words==used && !memcmp(trace,events,used*sizeof(int)));
                CHECK(!memcmp(io,host_io,sizeof io) && !memcmp(&state,&gOv018_Title,sizeof state));
            }
        }
        count++;
    }
    printf("title fade %d\n",count);
}
"""
player = Path('pc/cell_player.c').read_text()
capacity = Path('../src/main/NNS_G2dGetOamManagerOamCapacity.legacy.c').read_text()
capacity = function(capacity, 'u16 NNS_G2dGetOamManagerOamCapacity').replace('State *s','SpriteManager *s').replace('s->previous','s->next')
whirl = function(eur, 'int Ov018_AddWhirlSprites').replace('Ov018_AddWhirlSprites','ref_whirl')
whirl = whirl.replace('gOv018_Title.whirl','animation').replace('FX(x + SCREEN_CENTRE)','((x + SCREEN_CENTRE) * 4096)')
observer = r"""
static CellAnimation animation;
static u16 parts[128][3];
static unsigned size;
static int ticks;
void NNS_G2dTickCellAnimation(CellAnimation *p,int delta){
    CHECK(p==&animation && delta==4096);
    p->cell=7;
    ticks++;
}
int pc_bank_cell(const AnimationBank *bank,unsigned index,PcCellParts *cell){
    CHECK(bank==gOv018_Title.animationBank && index==7);
    *cell=(PcCellParts){(const unsigned char *)parts,size};
    return 1;
}
static int NNS_G2dMakeCellToOams(Sprite *out,u16 free,int cell,int a,int *pos,int b,int c){
    CHECK(cell==7 && !a && !b && !c);
    unsigned n=size<free?size:free;
    for(unsigned i=0;i<n;i++){
        unsigned y=(parts[i][0]+pos[1]/4096)&255;
        unsigned x=(parts[i][1]+pos[0]/4096)&511;
        out[i].attr01=(parts[i][0]&0xff00u)+y+(((parts[i][1]&0xfe00u)+x)<<16);
        out[i].attr2=parts[i][2];
    }
    return n;
}
"""
check_whirl = r"""
static void check_whirl(void){
    SpriteList *list=&gOv018_Title.screens[1], expected;
    unsigned sizes[]={0,1,7,128};
    int count=0;
    for(int i=0;i<128;i++){
        parts[i][0]=0x4100+37*i;
        parts[i][1]=0x8000+53*i;
        parts[i][2]=0x9920+i;
    }
    gOv018_Title.sprites[0]=&animation;
    for(int x=-256;x<=0;x++) for(int cursor=0;cursor<=128;cursor++)
    for(int k=0;k<4;k++){
        size=sizes[k];
        for(int pass=0;pass<2;pass++){
            memset(list,0x52,sizeof *list);
            list->manager=(SpriteManager){.last=127,.next=cursor,.screen=1};
            Sprite *out=list->sprites;
            ticks=animation.cell=0;
            int n=(pass?Ov018_AddWhirlSprites:ref_whirl)(&list->manager,&out,x);
            CHECK(ticks==1 && n>=0 && n<=128-cursor && out==list->sprites+n);
            CHECK(n==((int)size<128-cursor?(int)size:128-cursor));
            if(!pass) memcpy(&expected,list,sizeof expected);
            else CHECK(!memcmp(&expected,list,sizeof expected));
        }
        count++;
    }
    printf("title whirl %d\n",count);
}
"""
test += '\n#define NNS_G2dGetOamManagerOamCapacity ref_capacity\n#define NNS_G2dMakeCellToOams ref_make\n'
test += '\n'.join(['#include <stdint.h>', capacity, observer, whirl,
    player[player.index('static unsigned half('):player.index('static const u8 *span(')],
    function(player,'static int cell_pixel'),function(player,'unsigned pc_cell_oams'),
    function(pc,'static int Ov018_AddCellSprites'),function(pc,'int Ov018_AddWhirlSprites'),check_whirl])
main = main.replace('int main(void){','int main(void){\n    check_whirl();')
with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / 'fade.c'
    path.write_text('\n'.join([prefix, fields, test, ref, function(pc,'int '+name), main]))
    for target, compiler in [('host','cc'), ('win64',os.environ['WINCC'])]:
        flags = shlex.split(compiler) + ('-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror '
            '-fno-strict-aliasing -iquote ../include -I. -Ipc -I../include -I../libs/nitro/include').split()
        exe = Path(tmp) / (target+'.exe')
        subprocess.run(flags + ['-c',unit,'-o',Path(tmp)/'title.o'],check=True)
        subprocess.run(flags + ['-Ipc/title',path,'-o',exe],check=True)
        subprocess.run((['wine'] if target=='win64' else [])+[exe],check=True)
