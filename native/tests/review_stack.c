#include "story_scene.h"
#include "janken/entry.h"
#include "save/game_save.h"
#include <stdio.h>
#include <string.h>

extern void Scene_Reset(void);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"stack:%d %s\n",__LINE__,#x); return 1; } } while (0)
static unsigned char expected[PC_SAVE_BYTES], actual[PC_SAVE_BYTES];
static unsigned char *const shared = (unsigned char *)&gSharedState;
enum { BASE = 0x9b8, COUNT = 0xa38, MODE = 0xb64 };
static void put(unsigned char *p, int value) { memcpy(p,&value,4); }
static int get(const unsigned char *p) { int value; memcpy(&value,p,4); return value; }
static int matches(void) {
    pc_save_snapshot(actual);
    return !memcmp(actual,expected,sizeof actual);
}
static int tag(int i) { return 0x12340000 + 256*i; }
static void prepare(int i, int mode) {
    put(shared+MODE,mode);
    for (int j=1;j<=3;++j) put(shared+0x38+4*j,tag(i)+j);
}
static void record(int i, int mode) {
    unsigned char *p=expected+BASE+16*i;
    put(p,mode);
    for (int j=1;j<=3;++j) put(p+4*j,tag(i)+j);
}
int main(void) {
    CHECK(GetSystemWork()==(char *)&gSave+12);
    pc_save_snapshot(expected);
    for (int i=0;i<0x92c;i++) expected[12+i]=(unsigned char)(i*13+1);
    pc_restore_snapshot(expected);
    CHECK(!memcmp(GetSystemWork(),expected+12,0x92c));
    ((char *)GetSystemWork())[0x92b]=0x42;
    expected[12+0x92b]=0x42;
    CHECK(matches());
    for (int i=0;i<4;i++) {
        Sleep_SetDisabled(i*17);
        CHECK(matches());
        pc_restore_snapshot(expected);
        CHECK(Sleep_IsDisabled()==i*17);
    }
    Sleep_SetDisabled(0);
    for (int i=0;i<8;i++) {
        prepare(i,4+i);
        record(i,4+i);
        Scene_RecordCurrent();
        CHECK(matches());
        prepare(i,6+i);
        record(i,6+i);
        put(expected+COUNT,i+1);
        Scene_Push();
        CHECK(matches());
    }
    CHECK(!Scene_ResumeSaved() && matches()); /* PC guard beyond final record */
    for (int i=7;i>=0;i--) {
        prepare(10,8);
        put(expected+COUNT,i);
        CHECK(Scene_Pop()==6+i && matches());
        CHECK(pc_scene_mode()==8 && !memcmp(shared+0x3c,expected+BASE+16*i+4,12));
    }
    CHECK(Scene_Pop()==-1 && !Scene_ResumeSaved() && matches());

    const int skip[]={22,54,46,56,38};
    int cases=0;
    for (int n=1;n<8;n++) for (int depth=0;depth<=n;depth++)
    for (int k=0;k<5;k++) for (int mode=0;mode<=8;mode+=2) {
        for (int i=0;i<=n;i++) record(i,i>n-depth ? skip[(i+k)%5] : mode);
        put(expected+COUNT,n);
        pc_restore_snapshot(expected);
        prepare(11,99);
        put(expected+COUNT,n-depth);
        CHECK(Scene_ResumeSaved()==(mode>=4) && matches());
        CHECK(pc_scene_mode()==mode-1);
        CHECK(get(shared+0x3c)==(depth ? 0 : tag(n-1)+1));
        CHECK(get(shared+0x40)==(depth ? 0 : tag(n-1)+2));
        CHECK(get(shared+0x44)==tag(depth ? n-depth : n-1)+3);
        ++cases;
    }
    /* EUR 020c3bc0[4,6,8] -> 020c4204[14..16], overlays 11..13. */
    const SceneStep handlers[]={Ov011_RunMapScene,Ov012_RunRoomScene,Ov013_RunAcademyScene};
    for (int i=0;i<3;i++) for (int m=0;m<=56;m++) {
        int ok=m==22 || m==28 || m==32 || m==52 || m==54;
        record(0,4+2*i);
        put(expected+COUNT,1);
        pc_restore_snapshot(expected);
        prepare(12,m);
        memset(shared+0xb68,0x55,24);
        Scene_SetFunction(Ov018_RunTitleScene);
        CHECK(get(shared+0xb68)==0x55555555 && get(shared+0xb7c)==0x55555555);
        for (int j=0;j<4;j++) CHECK(!get(shared+0xb6c+j*4));
        put(expected+COUNT,!ok);
        CHECK(Scene_ReturnToPrevious()==ok && matches());
        CHECK(pc_current_scene()==(ok ? handlers[i] : Ov018_RunTitleScene));
        CHECK(pc_scene_mode()==(ok ? 4+2*i : m));
        CHECK(get(shared+0xb68)==(ok ? 0 : 0x55555555));
        CHECK(gSharedState.result==(ok ? tag(0) : tag(12))+1);
    }
    Scene_Reset();
    put(expected+COUNT,0);
    CHECK(matches() && !pc_scene_mode() && pc_current_scene()==pc_request_first_scene);
    CHECK(!pc_current_scene()() && pc_current_scene()==Scene_ReturnOne);
    printf("stack: 8 records, %d resumes, 171 dispatch checks, reset and save boundaries OK\n",cases);
    return 0;
}
