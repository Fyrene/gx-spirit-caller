#include "platform.h"
#include "game/newgame.h"
#include "room.h"
#include "story.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef int (*Handler)(void);
typedef struct { const char *name; int overlay,aux; Handler handler; } Registration;
static struct { Handler callback; long long seed,multiplier,increment; } gSceneCallback;
static int dispatch_error;
static const Registration *selected;
// Native overlays are statically linked. Record both banks requested by the game.
static int bank,secondary;
#ifndef GX_PROTOTYPE
extern void overlay_request(int,int,int);
extern int overlay_ready(void);
extern void host_present(void);
#endif
static void func_020071a4(int id,int aux,int flags) {
#ifndef GX_PROTOTYPE
    overlay_request(id,aux,flags);
#else
    (void)flags;
#endif
    bank=id;
    secondary=aux;
}
extern void func_02000e70(void);
extern int Scene_ReturnOne(void);
extern int func_02000d4c(void);

_Static_assert(offsetof(Scene,result)==0x3c && offsetof(Scene,step)==0xb6c,"EUR scene ABI");
static char *scene_bytes(void) { return (char *)&data_021040ac; }
static char *return_stack(void) { return (char *)&data_02104f4c+0x9b8; }
#define data_021040ac scene_bytes()
#define gSave_SceneStack return_stack()
#ifdef GX_PROTOTYPE
#define func_ov011_021d0afc NULL
#else
extern int func_ov011_021d0afc(void),func_0200127c(void);
#endif
#ifdef GX_CHARACTER
#include "card.h"
extern int Ov014_RunCharaMakeScene(void),creation_begin(void);
extern void host_set_tile_planes(int);
#else
#define Ov014_RunCharaMakeScene NULL
#endif
#ifdef GX_MAP_QUEUE
extern int Ov012_RunRoomScene(void),room_step_available(int);
static int duel_dispatch(void);
#include "room_dispatch.inc"
#else
#include "build/dispatch.inc"
#endif
#undef data_021040ac
#undef gSave_SceneStack

void func_02000e34(void) {
    memset(return_stack()+0x80,0,4);
    ((State *)scene_bytes())->state=0;
    gSceneCallback.callback=NULL;
}

int dispatched_overlay(void) {
    return selected && selected->overlay==bank && selected->aux==secondary?bank:-1;
}
#ifdef GX_MAP_QUEUE
static int requested;
static int play_janken(void) {
    extern int janken_frame(void);
    requested=janken_frame();
    return 0;
}
int janken_bound(void) {
    extern int scene_request_matches(int,int,int,unsigned);
    return requested==3 && selected && selected->handler==duel_dispatch &&
        gSceneCallback.callback==play_janken && ((State *)scene_bytes())->state==52 &&
        scene_request_matches(3,1,3,0x021ca1fc);
}
static int step_one_started;
static int init_duel(void) {
    extern int duel_boot_index(void),duel_next(void),trigger_failed(void);
    if (duel_boot_index()==1) {
        if (duel_next()!=1 || trigger_failed()) dispatch_error=1;
        else fprintf(stderr,"Unbound duel step 2 at Ov002_RunDuelFrame\n");
        step_one_started=1;
        return 0;
    }
    extern int duel_start(void);
    extern int duel_player_ready(void),duel_texture_ready(void),duel_object_ready(void);
    extern void *duelPictureIndex;
    if (duel_start()!=1 || !duel_player_ready() || !duel_texture_ready() ||
        !duel_object_ready() || !duelPictureIndex) dispatch_error=1;
    return 0;
}
int duel_bound(void) {
    extern int scene_request_matches(int,int,int,unsigned);
    return requested==2 && selected && selected->handler==duel_dispatch &&
        gSceneCallback.callback==init_duel && ((State *)scene_bytes())->state==52 &&
        scene_request_matches(2,-1,2,0x0229ad88);
}
static int duel_dispatch(void) {
    extern int duel_entry(void *,void *,void *);
    extern void *scene_keys(void);
    _Static_assert(offsetof(Save,looks)==0xa64,"EUR appearance");
    _Static_assert(sizeof data_021040ac==0xe70 && sizeof data_02104f4c==0x1b0c,"EUR owners");
    requested=duel_entry(scene_bytes(),&data_02104f4c,scene_keys());
    return 0; /* Scene remains active while the requested module owns control. */
}
int room_loader_bound(void) {
    return dispatched_overlay()==12 && secondary==1 &&
        selected->handler==Ov012_RunRoomScene && gSceneCallback.callback==Ov012_RunRoomScene &&
        ((State *)scene_bytes())->state==6 && data_021040ac.step==0 && room_step_available(0);
}
#endif
int title_dispatch(Input input) {
    State *state=(State *)scene_bytes();
#ifndef GX_PROTOTYPE
#ifdef GX_CHARACTER
    if (state->state==42 && dispatched_overlay()==5 && secondary==14) {
        static int active;
        if (!gSceneCallback.callback || gSceneCallback.callback!=Ov014_RunCharaMakeScene) return -1;
        if (!active) {
            int ready=overlay_ready();
            if (ready<=0) return ready;
            if (!creation_begin()) return -1;
            active=1;
            fprintf(stderr,"character begin frame=%d name=%s\n",data_021040ac.frame,data_02104f4c.name);
        }
        host_scanout();
        if (card_frame_stalled()) return 0;
        host_controls(input);
        card_begin_batch();
        func_02001540();
        card_finish_frame();
        data_021040ac.frame++;
        if (dispatch_error || !gSceneCallback.callback) return -1;
        if (state->state!=42) {
            active=0;
            host_set_tile_planes(0);
            fprintf(stderr,"character return state=%d name=%s looks=%08x\n",state->state,
                data_02104f4c.name,data_02104f4c.looks);
        }
        return 0;
    }
#endif
#ifdef GX_MAP_QUEUE
    if (state->state==52) {
        extern int card_task_running(void),card_resume(int (*)(void));
        int playing=requested==3;
        if (!selected || selected->handler!=duel_dispatch) return -1;
        int starting=requested==2;
        if (playing || starting) {
            if (playing?!janken_bound():!duel_bound()) return -1;
            int ready=overlay_ready();
            if (ready<=0) return ready;
        } else if (gSceneCallback.callback!=duel_dispatch || requested) return -1;
        if (!card_task_running()) host_controls(input);
        int status=card_resume(func_02001540);
        if (status<0 || dispatch_error) return -1;
        if (!status) { host_scanout(); return 0; }
        host_end_frame();
        if (requested==3) {
            if (!playing) {
                extern int janken_begin(void);
                if (!janken_begin()) return -1;
                gSceneCallback.callback=play_janken;
                overlay_request(3,1,0);
            }
            return 0;
        }
        if (requested==2) {
            if (!starting) {
                gSceneCallback.callback=init_duel;
                if (!duel_bound()) return -1;
                overlay_request(2,-1,0);
                return 0;
            }
            return step_one_started?-1:0;
        }
        fprintf(stderr,"Unbound encounter overlay %d (%s)\n",requested,
            requested==3?"Ov003_RunJankenScene":requested==2?"Ov002_RunDuelScene":"unknown request");
        return -1;
    }
    if (state->state==6 && dispatched_overlay()==12 && secondary==1) {
        if (gSceneCallback.callback!=Ov012_RunRoomScene) return -1;
        int ready=overlay_ready();
        if (ready<=0) return ready;
        extern int trigger_failed(void),event_failed(void);
        extern int card_task_running(void),card_resume(int (*)(void));
        int step=data_021040ac.step;
        if (!room_step_available(step)) {
            fprintf(stderr,"Unsupported room step %d in state 6, banks 12/1\n",step);
            return -1;
        }
        if (!card_task_running()) host_controls(input);
        if (step==1 || step==2 || card_task_running()) {
            int status=card_resume(func_02001540);
            if (status<0) return -1;
            if (!status) {
                host_scanout();
                return trigger_failed() ? -1 : 0;
            }
        } else func_02001540();
        if (event_failed()) { fprintf(stderr,"Unsupported room story command\n"); return -1; }
        if (dispatch_error || trigger_failed()) return -1;
        host_end_frame();
        if (trigger_failed()) return -1;
        return 0;
    }
#endif
    if (state->state==4 && dispatched_overlay()==11) {
        if (data_021040ac.step) {
            extern void host_map_scanout(void);
            if (data_021040ac.step==2) {
                extern void native_island_vblank(void);
                native_island_vblank();
                host_map_scanout();
            }
            host_controls(input);
            int done=map_advance(input);
            extern int map_waiting(void);
            if (map_waiting()) host_present();
            else host_end_frame();
            if (dispatch_error || done<0) return -1;
            if (state->state!=4 && (!selected || !selected->handler)) {
                fprintf(stderr,"Unbound state %d (%s), banks %d/%d\n",state->state,
                    selected?selected->name:"none",bank,secondary);
                return -1;
            }
            return done;
        }
        int ready=overlay_ready();
        if (ready<=0) return ready;
        if (!gSceneCallback.callback || data_021040ac.step!=0) return -1;
        func_02001540();
        if (dispatch_error || data_021040ac.step!=1) return -1;
        host_end_frame();
        map_report();
        return 0;
    }
#endif
    if (!data_021040ac.step) {
        dispatch_error=0;
        state->state=2;
        gSceneCallback.callback=func_02000c4c(state->state);
    }
    if (!gSceneCallback.callback || state->state!=2) return -1;
#ifndef GX_PROTOTYPE
    if (overlay_ready()!=1) return -1;
#endif
    host_begin_frame(input);
    func_02001540();
    host_end_frame();
    if (dispatch_error) return -1;
    if (state->state==2) return 0;
#ifndef GX_PROTOTYPE
    return state->state==4 && dispatched_overlay()==11?0:1;
#else
    // The following adapters are the explicit boundary of the guided prototype.
    if (dispatched_overlay()==11) {
        gOv014_Player=(CharaMakePlayer){1,1,1,1,0};
        stage=STORY;
    } else if (dispatched_overlay()==12) {
        resume_slot();
    } else if (dispatched_overlay()==1) {
        data_021040ac.step=0; // title music elapsed, opening overlay still absent
    } else {
        fprintf(stderr,"Unbound state %d (%s)\n",state->state,selected?selected->name:"no scene");
        return -1;
    }
    return 0;
#endif
}

/* The original EUR RNG label follows a 32-bit function pointer. On x64
 * use the actual seed member rather than adding four to the callback. */
_Static_assert(offsetof(__typeof__(gSceneCallback),increment)-
               offsetof(__typeof__(gSceneCallback),seed)==16,"random state layout");
void *native_random_state(void) { return &gSceneCallback.seed; }
unsigned char *native_save_base(void) { return (unsigned char *)&data_02104f4c; }
