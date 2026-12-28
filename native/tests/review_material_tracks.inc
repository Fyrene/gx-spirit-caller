#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "model_material.c"
static int seed;
static short state[4];
typedef struct {unsigned words[64],n;} Trace;
static Trace t;
static void push(unsigned reg,unsigned v){assert(t.n<62);t.words[t.n++]=reg;t.words[t.n++]=v;}
/* SOURCES */
int main(void){
    static Context p,parent;
    static EObj e;
    static ModelMaterial pm[32];static EEntry em[32];
    static Texture tx[4];static ETexture ex[4];
    static Palette pl[4];static EPalette ep[4];
    EResource res={.textures=ex+2,.palettes=ep+2};
    parent.model.f18=tx+2;parent.model.f1c=pl+2;
    e.entries=em;p.model.f00=pm;
    e.textures=ex;p.model.f18=tx;e.palettes=ep;p.model.f1c=pl;
    for(int i=0;i<4;i++){
        ex[i].address=tx[i].w18=0x1000*(i+1);ep[i].address=pl[i].f8=0x240*(i+1);
        ex[i].format=tx[i].a=i+1;ex[i].width=tx[i].h4=32<<i;ex[i].height=tx[i].h6=64;
        e.colors[i]=p.colors[i]=0x132*i+1;
    }
    for(int i=0;i<8;i++){
        e.textureCache[i].index=p.entries[i].index=e.paletteCache[i].index=p.entries2[i].index=-1;
    }
    e.textureCache[7].texture=ex[3];p.entries[7].texture=tx[3];
    e.paletteCache[7].palette=ep[3];p.entries2[7].palette=pl[3];
    static TileEntry tiles[32];static ColorTime times[32];
    static Cell cells[13],*cc[13];static ColorCurve colors[13],*ec[13];
    TileGroup tile={.count=13,.cells=cc},*tg[32];TileData td={32,tg};
    ColorTrack color={.active=1,.curves=ec},*cg[32];ColorTracks cd={32,cg};
    static u8 bytes[13][8];
    for(int i=0;i<13;i++){
        cc[i]=cells+i;ec[i]=colors+i;
        cells[i]=(Cell){8,i%3+1,bytes[i]};colors[i]=(ColorCurve){8,i%3+1,bytes[i]};
        for(int j=0;j<8;j++)bytes[i][j]=(i*3+j*5)&31;
    }
    static AnimEntry anims[32];static MatrixTime mt[32];
    static Anim curves[5],*ac[5];static MatrixCurve matrix[5],*mc[5];
    AnimGroup ag={.count=5,.anims=ac},*aa[32];AnimData ad={32,aa};
    MatrixTrack mg={.active=1,.curves=mc},*ma[32];MatrixTracks md={32,ma};
    float values[]={-1.25f,0.0f,0.5f,1.25f,2.0f},angles[]={0,45,-90,180,359};
    for(int i=0;i<5;i++){
        ac[i]=curves+i;mc[i]=matrix+i;curves[i].count=5;
        matrix[i].values=i==4?angles:values;curves[i].values=matrix[i].values;
    }
    static TrackEntry tracks[32];static FrameTime frames[32];
    u8 ti[]={1,0,1,0},pi[]={0,1,1,0};
    TrackA track={.pad=1,.count=4,.pad8=ti,.padc=pi},*ta[32];TrackDataA data={32,ta};
    FrameTrack frame={1,0,ti,pi},*fa[32];FrameTracks fd={32,fa};
    const unsigned *over[32];void *over2[32];e.overrides=over2;p.f280=over;
    e.textureTimes=frames;p.trackentriesA=tracks;e.textureTracks=&fd;p.trackdataA=&data;
    p.tileentries=tiles;e.colorTimes=times;p.animentries=anims;e.matrixTimes=mt;
    int equal=0,diff=0;
    for(unsigned n=0;n<131072;n++){
        unsigned x=n*2654435761u;int i=n%32;
        tg[i]=&tile;cg[i]=&color;aa[i]=&ag;ma[i]=&mg;ta[i]=&track;fa[i]=&frame;
        int absent=(n>>5&15)==15;
        e.resource=n&512?&res:NULL;p.parent=n&512?&parent:NULL;
        e.textureMode=p.textureMode=(n>>10)&1;
        frames[i].active=-1;tracks[i].on=1;frames[i].index=tracks[i].pos.index=x%4;
        e.matrixTracks=(n&2048)&&!absent?&md:NULL;p.animdata=e.matrixTracks?&ad:NULL;
        e.colorTracks=n&4096?&cd:NULL;p.tiledata=e.colorTracks?&td:NULL;
        over[i]=n&8192?&x:NULL;over2[i]=n&8192?&x:NULL;
        e.textureCache[7].index=p.entries[7].index=n&16384?0:-1;
        e.paletteCache[7].index=p.entries2[7].index=n&32768?1:-1;
        e.enabled=p.enabled=x;e.scale=p.scale=x>>2;e.hidden=p.hidden=x<<4;
        p.flags=x;p.flags2=x*53u;
        memcpy(&e.flags,&p.flags,4);memcpy(&e.poly,&p.flags2,4);
        pm[0].b46=em[0].b46=(x>>10)&1;
        pm[i].texture=absent?-1:(int)(x>>13&1);pm[i].palette=x>>15&1;
        pm[i].cull=x%4;pm[i].alpha=x%32;pm[i].light1=x%2;pm[i].light3=(x>>8)&1;
        for(int j=0;j<12;j++)pm[i].rgb[j]=(x>>j)&31;
        memcpy(&em[i],&pm[i],sizeof em[i]);
        for(int j=0;j<13;j++){
            times[i].channel[j].step=tiles[i].values[j].value=(x>>j)%21;
            times[i].channel[j].index=tiles[i].values[j].q=-1;
        }
        for(int j=0;j<5;j++)mt[i].channel[j].index=anims[i].values[j].index=(x>>j)%5;
        state[0]=gObject3dState.first=3;state[1]=gObject3dState.field=x%7;state[3]=gObject3dState.limit=7;
        seed=n>>16?2:0;t=(Trace){0};int a=original(&e,i);Trace ref=t;
        t=(Trace){0};int b=native_material(&p,i);
        assert(a==b && e.poly.id==p.poly.id && state[1]==gObject3dState.field && t.n==ref.n);
        for(int j=0;j<13;j++)assert(times[i].channel[j].index==tiles[i].values[j].q);
        if(memcmp(&ref,&t,sizeof t)){
            assert(absent && seed==2 && t.n && t.words[t.n-2]==8 && ref.words[t.n-1]==2*t.words[t.n-1]);
            ref.words[t.n-1]=t.words[t.n-1];assert(!memcmp(&ref,&t,sizeof t));diff++;
        }else equal++;
    }
    assert(diff && equal);
    printf("material %d matching %d seeded palette differences\n",equal,diff);
}
