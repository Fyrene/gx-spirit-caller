/* Optional ALSA sink for the Linux host. The game thread owns both the
 * device and the mixer. Keep unwritten frames across partial writes. */
#include "effect_audio.h"
#include "effect_output.h"
#include <dlfcn.h>
#include <errno.h>
#include <stdlib.h>

typedef struct _snd_pcm snd_pcm_t;
static struct {
    void *lib;
    snd_pcm_t *pcm;
    int (*open)(snd_pcm_t **,const char *,int,int);
    int (*close)(snd_pcm_t *);
    int (*format)(const char *);
    int (*params)(snd_pcm_t *,int,int,unsigned,unsigned,int,unsigned);
    long (*write)(snd_pcm_t *,const void *,unsigned long);
    long (*available)(snd_pcm_t *);
    int (*recover)(snd_pcm_t *,int,int);
    int16_t block[256*2];
    unsigned offset, pending;
} sink;

void pc_output_close(void) {
    if (sink.pcm) sink.close(sink.pcm);
    if (sink.lib) dlclose(sink.lib);
    sink.pcm = sink.lib = NULL;
    sink.pending = sink.offset = 0;
}

int pc_output_open(void) {
    if (sink.lib) return 0;
    sink.lib = dlopen("libasound.so.2",RTLD_NOW | RTLD_LOCAL);
    if (!sink.lib) return 0;
#define LOAD(member,name) if (!(sink.member = dlsym(sink.lib,"snd_pcm_" #name))) goto fail
    LOAD(open,open);
    LOAD(close,close);
    LOAD(format,format_value);
    LOAD(params,set_params);
    LOAD(write,writei);
    LOAD(available,avail_update);
    LOAD(recover,recover);
#undef LOAD
    const char *device = getenv("GX_ALSA_DEVICE");
    /* SND_PCM_STREAM_PLAYBACK, SND_PCM_NONBLOCK and RW_INTERLEAVED. */
    if (sink.open(&sink.pcm,device ? device : "default",0,1) < 0 ||
        sink.params(sink.pcm,sink.format("S16_LE"),3,2,PC_EFFECT_HZ,1,50000) < 0)
        goto fail;
    return 1;
fail:
    pc_output_close();
    return 0;
}

int pc_output_pump(void) {
    if (!sink.pcm) return 0;
    for (int i = 0; i < 4; ++i) {
        long room = sink.available(sink.pcm);
        if (room == -EAGAIN) return 1;
        if (room < 0) return sink.recover(sink.pcm,(int)room,1) >= 0;
        if (!sink.pending) {
            if (room < 256) break;
            pc_audio_stereo(sink.block,256);
            sink.offset = 0;
            sink.pending = 256;
        }
        long n = sink.write(sink.pcm,sink.block+2*sink.offset,sink.pending);
        if (n == -EAGAIN || !n) break;
        if (n < 0) return sink.recover(sink.pcm,(int)n,1) >= 0;
        sink.offset += n;
        sink.pending -= n;
    }
    return 1;
}
