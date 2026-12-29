/* Preserve native ScriptPart headers and the four-byte command stream.
 * No conversion of literal integers or arbitrary DS addresses. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../src/main/data/gDuelEffectsMainScript.c"
#include "../src/main/data/gDuelEffectSubScript.c"

struct Edge { unsigned offset, word; const void *target; };
#include "build/duel-command-index.inc"
#include "build/effect-index.inc"

const void *duel_command_ref(const void *operand) {
    uintptr_t offset=(uintptr_t)operand-(uintptr_t)duel_commands;
    size_t lo=0,hi=sizeof edges/sizeof *edges;
    if (offset>sizeof duel_commands-4) return NULL;
    while (lo<hi) {
        size_t mid=lo+(hi-lo)/2;
        if (edges[mid].offset<offset) lo=mid+1;
        else if (edges[mid].offset>offset) hi=mid;
        else {
            uint32_t word;
            memcpy(&word,operand,4);
            return word==edges[mid].word?edges[mid].target:NULL;
        }
    }
    return NULL;
}

int duel_script_data_load(const char *path) {
    FILE *f=fopen(path,"rb");
    if (!f) return 0;
    unsigned char tmp[sizeof duel_commands];
    int ok=fread(tmp,sizeof tmp,1,f)==1 && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    if (!ok || gDuelEffectsMainScript.begin!=SCRIPT_BEGIN ||
        gDuelEffectsMainScript.end!=SCRIPT_END || gDuelEffectSubScript.begin!=SCRIPT_BEGIN ||
        gDuelEffectSubScript.end!=SCRIPT_END) return 0;
    uint32_t crc=UINT32_MAX;
    for (size_t i=0;i<sizeof tmp;i++) {
        crc^=tmp[i];
        for (unsigned j=0;j<8;j++) crc=(crc>>1)^((0u-(crc&1))&0xedb88320u);
    }
    if (~crc!=COMMAND_CRC) return 0;
    memcpy(duel_commands,tmp,sizeof tmp);
    if (!check_parts()) return 0;
    for (size_t i=0;i<sizeof edges/sizeof *edges;i++) {
        if (edges[i].offset>sizeof tmp-4 ||
            duel_command_ref(duel_commands+edges[i].offset)!=edges[i].target) return 0;
    }
    return 1;
}

const ScriptPart *duel_script_parts(unsigned index,unsigned *count) {
    if (index>=80 || !count) return NULL;
    if (index>=2) {
        *count=effect_parts[index-2].n;
        return effect_parts[index-2].parts;
    }
    *count=index?sizeof gDuelEffectSubScript.parts/sizeof(ScriptPart):
                 sizeof gDuelEffectsMainScript.parts/sizeof(ScriptPart);
    return index?gDuelEffectSubScript.parts:gDuelEffectsMainScript.parts;
}

unsigned *duel_script_header(unsigned index) {
    if (index==0) return &gDuelEffectsMainScript.begin;
    if (index==1) return &gDuelEffectSubScript.begin;
    if (index<80) return gOv002_SpriteEffectDefinitions[index-2].header;
    return NULL;
}

const void *duel_config_at(const unsigned *operand,int n) {
    if ((unsigned)n>=17 || duel_command_ref(operand)!=CONFIG_BASE) return NULL;
    return CONFIG_BASE+n*44;
}

const unsigned *duel_input_at(const unsigned *operand,int n) {
    const void *base=duel_command_ref(operand);
    for(size_t i=0;i<sizeof model_inputs/sizeof *model_inputs;i++)
        if(base==model_inputs[i].base && n>=0 && n<model_inputs[i].count)
            return (const unsigned *)base+11*n;
    return NULL;
}

int duel_check_input_contracts(void) {
    unsigned coverage=0;
    for(size_t i=0;i<sizeof edges/sizeof *edges;i++) {
        const unsigned *operand=(const unsigned *)(duel_commands+edges[i].offset);
        if(edges[i].target==CONFIG_BASE) {
            if(!duel_config_at(operand,16) || duel_input_at(operand,0)) return 0;
            coverage|=1;
        }
        for(unsigned j=0;j<sizeof model_inputs/sizeof *model_inputs;j++) {
            if(edges[i].target!=model_inputs[j].base) continue;
            int count=model_inputs[j].count;
            if(duel_config_at(operand,0) || duel_input_at(operand,-1) ||
               duel_input_at(operand,count) || duel_input_at(&edges[i].word,0)) return 0;
            for(int k=0;k<count;k++) {
                const unsigned *p=duel_input_at(operand,k);
                if(!p || !p[0] || !p[1]) return 0;
                for(int m=0;m<7;m++)
                    if(!!p[m]!=!!duel_command_ref(p+m)) return 0;
            }
            coverage|=2u<<j;
        }
    }
    return coverage==15;
}
