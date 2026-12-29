#include "host2d.h"
#include "room.h"
#include "story.h"
#include "game/ov012_state.h"

typedef struct { unsigned char map[6][4]; } Nav;
typedef struct { const char *entry[6]; } NameTable;
typedef struct { const char *entry[5][8]; } ChoiceTable;
extern const Nav data_ov012_021cc108;
static const NameTable data_ov012_021cc0f0={{
    "MyRoom/High_Door.LZ5bg","MyRoom/High_Disk.LZ5bg","MyRoom/High_Chest.LZ5bg",
    "MyRoom/High_Bed.LZ5bg","MyRoom/High_Pda.LZ5bg","MyRoom/High_Pc.LZ5bg"
}};
static const ChoiceTable data_ov012_021cc1e8={0}; // Mode 1 is not bound yet.
Ov012State data_ov012_021cc6dc={.tiles=room.tiles};
_Alignas(4) unsigned char data_ov000_021c7530[2*44];
_Alignas(4) unsigned char data_ov000_021c758c[48],gOv000_Story_Background[48];
extern void func_ov000_021ab4ec(int,int),func_ov000_021ab4bc(int,int);
extern int func_020139b4(void),func_ov000_021ac7a8(Ov012Button *);
extern void func_ov000_021af4d8(int,int,int);
Ov012Button *func_ov012_021caf44(void);
// The room dialogue worker and 3D cursor animation are not active yet.
#define func_ov000_021b142c() 0
#define func_ov000_021add44(text,flag) ((void)0)
#define func_ov000_021af560(a,b,c) ((void)(c))
static Input pointer;
static int released;
void func_02006110(int *x,int *y) { *x=pointer.x; *y=pointer.y; }
u32 func_0200617c(void) { return released; }
#include "build/room.inc"

int room_selection(Input p) {
    Ov012State *state=&data_ov012_021cc6dc;
    if (p.touch && ((unsigned)p.x>=W || (unsigned)p.y>=H)) return 0;
    if (p.touch && func_ov012_021ca36c(p.x,p.y)>6) return 0;
    pointer=p;
    state->step=1;
    state->active=0;
    released=0;
    if (p.touch==3) p.touch=0;
    host_controls(p);
    func_ov012_021cb088();
    func_ov012_021ca450();
    func_ov012_021ca6dc();
    if (data_ov000_021c7530[12]&1) image(N,host_layer(0,0));
    // A one-frame tap from a test represents both pointer events.
    if (pointer.touch==1 || pointer.touch==3) {
        released=1;
        func_ov012_021cb088();
        released=0;
    }
    return state->active?state->selection:0;
}
