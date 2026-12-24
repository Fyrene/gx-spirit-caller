#include "bysc.h"
#include "duel.h"
#include "room.h"
#include "story.h"
#include "game/newgame.h"
#include <stdio.h>
#include <string.h>

StoryAssets story;
int stage;
const char *story_save_path="gx.pc-save";
static unsigned char fought[SCRIPT_COUNT];
int encounters(void) {
    int total=0;
    for (int i=0;i<SCRIPT_COUNT;i++) total+=fought[i];
    return total;
}
static struct {
    ScriptVM vm;
    int script,background,actor[2],expression[2],speaker;
    int message,choice,answer,offset,dueling,saved;
    char text[512],options[3][32];
} scene;

int story_line(void) { return scene.message; }

static const char *line(int id) {
    return id>0 && id<=LINE_COUNT?story.lines[id-1]:"";
}

static void format_line(const char *src) {
    char *out=scene.text;
    while (*src && out-scene.text<480) {
        if (*src=='@' && src[1]>='0' && src[1]<='9') { src+=2; continue; }
        if (!strncmp(src,"PLAYER_NAME()",13)) {
            const char *name=data_02104f4c.name;
            memcpy(out,name,strlen(name));
            out+=strlen(name);
            src+=13;
        } else *out++=*src++;
    }
    *out=0;
}

static int actor_index(int id) {
    for (int i=0;i<ACTOR_COUNT;i++) if (story.actor_id[i]==id) return i+1;
    return 0;
}

int story_valid(void) {
    u32 start=0;
    for (int i=0;i<SCRIPT_COUNT;i++) {
        const Script *s=&story.scripts[i];
        if (!s->chapter || s->chapter>44 || !s->part || s->start!=start ||
            !s->count || s->count>CODE_SIZE-start) return 0;
        for (u32 j=0;j<s->count;j++) {
            Instruction op=story.code[start+j];
            if ((unsigned)op.op>10 || ((op.op==9 || op.op==10) &&
                (unsigned)op.a>=s->count)) return 0;
        }
        start+=s->count;
        if (story.code[start-1].op!=7) return 0;
    }
    return start==CODE_SIZE;
}

static void enter_script(int id) {
    if ((unsigned)id>=SCRIPT_COUNT) { stage=SCRIPT_ERROR; return; }
    scene.script=id;
    scene.vm=(ScriptVM){0};
    scene.actor[0]=scene.actor[1]=0;
    data_02104f4c.chapter=story.scripts[id].chapter;
    data_02104f4c.part=story.scripts[id].part;
    stage=STORY;
}

void story_continue(void) {
    memset(&scene,0,sizeof scene);
    Save *s=&data_02104f4c;
    if (s->chapter==2 && s->part==4) enter_script(script_id(2,5,0));
    else enter_script(script_id(s->chapter+1,1,0));
}
void story_duel_result(int won) {
    if (!scene.dueling) { stage=ROOM; return; }
    scene.dueling=0;
    enter_script(route_next(scene.script,won?1:2));
}

static int next_message(void) {
    for (int budget=4096; budget && (unsigned)scene.script<SCRIPT_COUNT; budget--) {
        const Script *script=&story.scripts[scene.script];
        Event op;
        int status=bysc_step(&scene.vm,script,scene.answer+1,scene.saved,&op);
        if (status<0) return SCRIPT_ERROR;
        if (!status) {
            int next=route_next(scene.script,0);
            if (next==ROUTE_ROOM) return ROOM;
            if (next==ROUTE_RETRY) {
                // Return to the last completed chapter. No save is written.
                u32 chapter=script->chapter-1,part=1;
                while (script_id(chapter,part+1,0)>=0) part++;
                data_02104f4c.chapter=chapter;
                data_02104f4c.part=part;
                return ROOM;
            }
            if (next<0) return SCRIPT_ERROR;
            enter_script(next);
        } else {
            int *stack=op.args;
            int a=stack[0], b=stack[1];
            if (op.command==9 && (!*line(stack[2]) || !*line(b))) return SCRIPT_ERROR;
            switch (op.command) {
            case 1:
                if (!*line(a)) return SCRIPT_ERROR;
                scene.message=a;
                scene.offset=0;
                format_line(line(a));
                return STORY;
            case 3: case 4: case 5:
                if (a<0 || a>1) return SCRIPT_ERROR;
                if (op.command==3) scene.actor[a]=actor_index(b);
                if (op.command==4) scene.expression[a]=b>=0 && b<6?b:0;
                if (op.command==5 && (b==255 || b==-255)) scene.actor[a]=0;
                break;
            case 7: scene.speaker=-actor_index(a); break;
            case 8: scene.speaker=a; break;
            case 9: {
                const char *option=line(stack[2]);
                scene.choice=0;
                while (*option && scene.choice<3) {
                    size_t len=strcspn(option,"\n");
                    if (len>27) return SCRIPT_ERROR;
                    memcpy(scene.options[scene.choice],option,len);
                    scene.options[scene.choice++][len]=0;
                    option+=len;
                    if (*option) option++;
                }
                scene.message=stack[1];
                scene.offset=0;
                format_line(line(scene.message));
                scene.answer=0;
                scene.speaker=0;
                return STORY;
            }
            case 21: case 22:
                if (a!=-1) return SCRIPT_ERROR;
                if (b!=-1) {
                    int i=0;
                    while (i<BG_COUNT && story.bg_id[i]!=b) i++;
                    if (i==BG_COUNT) return SCRIPT_ERROR;
                    scene.background=i;
                }
                break;
            case 48:
                if (script->chapter==1) return CREATION;
                break;
            case 20: {
                extern int func_020a991c(void);
                if (!start_match(func_020a991c(),a)) return SCRIPT_ERROR;
                fought[scene.script]=1;
                scene.dueling=1;
                return DUEL;
            }
            case 16: scene.saved=save_slot(story_save_path); break;
            case 13: case 17: case 46: case 47: case 50: case 51: break;
            // Presentation effects and chapter transitions handled outside the text loop.
            case 2: case 6: case 10: case 25: case 28: case 29: case 30: case 31: case 32:
            case 33: case 34: case 35: case 40: case 42: case 43: case 44: case 45:
            case 49: case 53: break;
            default: return SCRIPT_ERROR;
            }
        }
    }
    return SCRIPT_ERROR;
}

static int draw_page(void) {
    image(0,story.bg[scene.background]);
    for (int i=0;i<2;i++) {
        int id=scene.actor[i];
        if (!id) continue;
        int dx=scene.actor[1-i]?(i?58:-58):0;
        const u16 *pic=story.portrait[id-1][scene.expression[i]];
        for (int n=0;n<N;n++) {
            u16 c=pic[n];
            if (c==65535 || n%W+dx<0 || n%W+dx>=W) continue;
            pixels[n+dx]=((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;
        }
    }
    box(0,H,W,H,0x0b2045);
    box(0,H,W,28,0x134d86);
    box(0,H+28,W,2,0xf5ab39);
    label(10,H+9,scene.speaker<0?story.names[-scene.speaker-1]:line(scene.speaker),0xffffff);
    int pos=scene.offset;
    for (int row=0;row<7 && scene.text[pos];row++) {
        char buf[31];
        int len=0,space=-1;
        while (len<30 && scene.text[pos+len] && scene.text[pos+len]!='\n') {
            if (scene.text[pos+len]==' ') space=len;
            len++;
        }
        if (len==30 && scene.text[pos+len] && scene.text[pos+len]!=' ' && space>0) len=space;
        memcpy(buf,scene.text+pos,len);
        buf[len]=0;
        label(8,H+39+16*row,buf,0xffffff);
        pos+=len;
        while (scene.text[pos]==' ') pos++;
        if (scene.text[pos]=='\n') pos++;
    }
    if (scene.choice) {
        for (int i=0;i<scene.choice;i++)
            button(12,188-30*(scene.choice-i),232,28,scene.options[i],scene.answer==i);
    } else button(165,156,80,30,"Suite",1);
    return pos;
}

int story_tick(Input pad) {
    if (scene.message) {
        int end=draw_page();
        if (scene.choice) {
            if (pad.pressed&96) scene.answer=(scene.answer+scene.choice-1)%scene.choice;
            if (pad.pressed&144) scene.answer=(scene.answer+1)%scene.choice;
            int y=pad.y-(188-30*scene.choice);
            if (pad.touch && pad.x>=12 && pad.x<244 && y>=0 && pad.y<188)
                scene.answer=y/30;
            else if (!(pad.pressed&1)) return STORY;
            scene.choice=0;
        } else if (!(pad.pressed&1) && !pad.touch) return STORY;
        if (scene.text[end]) {
            scene.offset=end;
            return STORY;
        }
        scene.message=0;
    }
    int next=next_message();
    if (next==STORY) draw_page();
    if (next==SCRIPT_ERROR)
        fprintf(stderr,"BYSC script=%d pc=%d\n",scene.script,scene.vm.pc);
    return next;
}
