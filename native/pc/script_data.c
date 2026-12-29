/* EUR command streams are immutable. Only explicit operand sites in the
 * pack can denote references. Script IDs are stable for the process. */
#include "script_data.h"
#include "message/views.h"
#include "message/attack.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Keep the original pack readable. A process binds one verified layout:
 * live game objects retain pointers into this storage. */
enum { max_bytes = 312072, max_commands = 199660, max_edges = 6940, max_parts = 757 };
typedef struct {
    char magic[5];
    unsigned bytes, commands, edges, scripts, parts;
    uint32_t crc;
} ScriptLayout;

static const ScriptLayout layouts[] = {
    {"GXS2",267596,173664,5694,PC_SHOP_CARD,336,0xc5daf689u},
    {"GXS3",271476,176528,5768,PC_CARD_LIST,348,0x620042b0u},
    {"GXS4",306824,196012,6832,PC_PASSWORD_CARD,723,0xedbd223bu},
    {"GXS5",307448,196492,6838,PC_CREDIT_PAIRS,730,0x2c312a2du},
    {"GXS6",max_bytes,max_commands,max_edges,PC_SCRIPT_COUNT,max_parts,0x3de5feb5u}
};
static size_t stream_size;
static unsigned edge_count, script_count;
static _Alignas(16) unsigned char duel_commands[max_commands];
static struct {
    unsigned offset, word;
    const unsigned char *target;
} edges[max_edges];
static struct {
    const unsigned char *base;
    int count;
} model_inputs[3];
static const unsigned char *configs;
static PcScriptPart parts[max_parts];
static struct {
    unsigned begin, count;
    const PcScriptPart *parts;
} scripts[PC_SCRIPT_COUNT];
PcEffectDefinition gOv002_SpriteEffectDefinitions[78];
static size_t loaded;
static PcLightDefaults lights;
_Static_assert(sizeof lights == 48, "EUR light records");
const PcLightDefaults *pc_light_defaults(void) { return loaded ? &lights : NULL; }

static unsigned next(const unsigned char **p) {
    uint32_t n;
    memcpy(&n, *p, sizeof n);
    *p += sizeof n;
    return n;
}

static int unpack(const unsigned char *buf, const ScriptLayout *layout) {
    stream_size = layout->commands;
    edge_count = layout->edges;
    script_count = layout->scripts;
    unsigned part_count = layout->parts;
    const unsigned char *p = buf + 4, *end = buf + layout->bytes;
    if (memcmp(buf, layout->magic, 4) ||
        next(&p) != stream_size || next(&p) != edge_count)
        return 0;
    memcpy(duel_commands, p, stream_size);
    p += stream_size;
    for (unsigned i = 0; i < edge_count; i++) {
        unsigned site = next(&p), word = next(&p), target = next(&p);
        if (site > stream_size - 4 || target >= stream_size || (i && edges[i - 1].offset >= site) ||
            memcmp(duel_commands + site, &word, 4))
            return 0;
        /* In GXS2 through GXS6 a data label at 020f0c09 splits the
         * extension of guard 9's pose member. The unreferenced suffix
         * occupies four alignment bytes in these CRC-checked packs. */
        if (word == 0x020f0bf6) {
            if (stream_size - target < 23 || duel_commands[target + 18] != '.' ||
                memcmp(duel_commands + target + 19, "\0\0\0", 4))
                return 0;
            memcpy(duel_commands + target + 19, "bin", 4);
        }
        edges[i].offset = site;
        edges[i].word = word;
        edges[i].target = duel_commands + target;
    }
    unsigned used = 0;
    for (unsigned i = 0; i < script_count; i++) {
        if (end - p < 8)
            return 0;
        unsigned count = next(&p), n = next(&p);
        if (n > 128 || count > n || n > part_count - used || end - p < 8 * n)
            return 0;
        scripts[i].begin = n ? 0xf1000000u : 0;
        scripts[i].count = n;
        scripts[i].parts = n ? parts + used : NULL;
        if (i >= 2 && i < PC_FOCUS_SCRIPT)
            gOv002_SpriteEffectDefinitions[i - 2] = (PcEffectDefinition){n ? &scripts[i].begin : NULL, (int)count};
        for (unsigned j = 0; j < n; j++) {
            unsigned offset = next(&p), kind = next(&p);
            if (offset > stream_size - 4 || offset % 4 || kind >= 7)
                return 0;
            parts[used++] = (PcScriptPart){duel_commands + offset, kind};
        }
    }
    if (used != part_count ||
        end - p != 28 + sizeof lights + sizeof gSummonViews + sizeof gCardModels +
                       sizeof gMiniMonsterInfos + 18*24)
        return 0;
    unsigned offset = next(&p);
    if (offset > stream_size - 17 * 44 || offset % 4)
        return 0;
    configs = duel_commands + offset;
    for (unsigned i = 0; i < 3; i++) {
        unsigned base = next(&p), count = next(&p);
        if (base >= stream_size || base % 4 || count > (stream_size - base) / 44)
            return 0;
        model_inputs[i].base = duel_commands + base;
        model_inputs[i].count = (int)count;
    }
    memcpy(&lights, p, sizeof lights);
    for (unsigned i = 0; i < 4; i++)
        if (lights.indices[i] != i)
            return 0;
    p += sizeof lights;
    memcpy(gSummonViews,p,sizeof gSummonViews);
    p += sizeof gSummonViews;
    memcpy(gCardModels,p,sizeof gCardModels);
    p += sizeof gCardModels;
    memcpy(gMiniMonsterInfos,p,sizeof gMiniMonsterInfos);
    p += sizeof gMiniMonsterInfos;
    for(int i=0;i<615;i++)
        if(gCardModels[i].id!=gMiniMonsterInfos[i].id)
            return 0;
    if (!pc_load_attacks(p, end-p))
        return 0;
    if(gSummonViews[56].id!=-1 || gCardModels[614].id!=-1)
        return 0;

    return duel_check_input_contracts();
}

int duel_script_data_load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f)
        return 0;
    unsigned char *buf = malloc(max_bytes);
    size_t bytes = buf ? fread(buf, 1, max_bytes, f) : 0;
    const ScriptLayout *layout = NULL;
    for (unsigned i = 0; i < sizeof layouts / sizeof *layouts; ++i)
        if (bytes == layouts[i].bytes)
            layout = &layouts[i];
    int ok = layout &&
             fgetc(f) == EOF && !ferror(f) && (!loaded || loaded == bytes);
    fclose(f);
    if (ok) {
        uint32_t crc = UINT32_MAX;
        for (unsigned i = 0; i < bytes; i++) {
            crc ^= buf[i];
            for (unsigned j = 0; j < 8; j++)
                crc = (crc >> 1) ^ ((0u - (crc & 1)) & 0xedb88320u);
        }
        ok = ~crc == layout->crc;
        if (ok && !loaded) {
            ok = unpack(buf, layout);
            if (ok)
                loaded = bytes;
        }
    }
    free(buf);
    return ok;
}

unsigned *duel_script_header(unsigned i) {
    return loaded && i < script_count && scripts[i].begin ? &scripts[i].begin : NULL;
}
const PcScriptPart *duel_script_parts(unsigned i, unsigned *count) {
    if (!loaded || !count || i >= script_count)
        return NULL;
    *count = scripts[i].count;
    return scripts[i].parts;
}
const void *duel_command_ref(const void *operand) {
    uintptr_t offset = (uintptr_t)operand - (uintptr_t)duel_commands;
    size_t lo = 0, hi = edge_count;
    if (!edges[0].target || offset > stream_size - 4)
        return NULL;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (edges[mid].offset < offset)
            lo = mid + 1;
        else if (edges[mid].offset > offset)
            hi = mid;
        else {
            uint32_t word;
            memcpy(&word, operand, 4);
            return word == edges[mid].word ? edges[mid].target : NULL;
        }
    }
    return NULL;
}
/* Exact EUR symbol spans divided by the original 44-byte stride, excluding
 * trailing padding. 020f0de0 is shared by model creation and track swaps. */
enum { MODEL = 1, TRACK = 2, SHAPE = 4 };
static const struct {
    unsigned address, count, role;
} tables[PC_TABLE_COUNT] = {
    [PC_MAGIC] = {0x020deda8, 29, MODEL},       [PC_RESULTS] = {0x020e0668, 18, MODEL},
    [PC_MONSTERS] = {0x020e5190, 56, MODEL},    [PC_PLANES] = {0x020f0de0, 614, MODEL | TRACK},
    [PC_GUARD] = {0x020f7768, 14, TRACK},       [PC_FLOAT] = {0x020f79d0, 1, TRACK},
    [PC_EXTRA_SHAPES] = {0x020d6a00, 2, SHAPE}, [PC_PLANE_SHAPES] = {0x020e5bb0, 4, SHAPE},
    [PC_SHOP_BASE_MODELS] = {0x020f7e70, 2, MODEL},
    [PC_SHOP_PACK_MODELS] = {0x020f83a0, 7, MODEL},
    [PC_SHOP_SHAPES] = {0x020f7fe0, 7, SHAPE},
    [PC_DECK_MODELS] = {0x020fa2c0, 9, MODEL},
    [PC_PACK_SHAPE] = {0x020fa0e0, 1, SHAPE},
    [PC_CREDIT_SHAPES] = {0x020c6de0, 7, SHAPE},
    [PC_CREDIT_MODEL] = {0x020c6f90, 1, MODEL}};
const unsigned *pc_table_operand(enum PcCardTable t) {
    if (!loaded || (unsigned)t >= PC_TABLE_COUNT)
        return NULL;
    for (unsigned i = 0; i < edge_count; i++)
        if (edges[i].word == tables[t].address)
            return (const unsigned *)(duel_commands + edges[i].offset);
    return NULL;
}
static const unsigned *extra_record(const unsigned *site, int n, unsigned role) {
    const unsigned char *base = duel_command_ref(site);
    if (!base)
        return NULL;
    for (unsigned i = 0; i < PC_TABLE_COUNT; i++) {
        if (*site != tables[i].address || !(tables[i].role & role))
            continue;
        if ((unsigned)n >= tables[i].count ||
            tables[i].count * 44 > (size_t)(duel_commands + stream_size - base))
            return NULL;
        return (const unsigned *)(base + 44 * n);
    }
    return NULL;
}
const unsigned *duel_track_at(const unsigned *operand, int n) {
    return extra_record(operand, n, TRACK);
}
const void *duel_config_at(const unsigned *operand, int n) {
    if (!configs || (unsigned)n >= 17 || duel_command_ref(operand) != configs)
        return extra_record(operand, n, SHAPE);
    return configs + n * 44;
}

const unsigned *duel_input_at(const unsigned *operand, int n) {
    const void *base = duel_command_ref(operand);
    for (size_t i = 0; i < sizeof model_inputs / sizeof *model_inputs; i++)
        if (base == model_inputs[i].base && n >= 0 && n < model_inputs[i].count)
            return (const unsigned *)base + 11 * n;
    return extra_record(operand, n, MODEL);
}

int duel_check_input_contracts(void) {
    unsigned coverage = 0;
    for (size_t i = 0; i < edge_count; i++) {
        const unsigned *operand = (const unsigned *)(duel_commands + edges[i].offset);
        if (duel_command_ref(operand) != edges[i].target || duel_command_ref(&edges[i].word))
            return 0;
        if (edges[i].target == configs) {
            if (!duel_config_at(operand, 16) || duel_input_at(operand, 0))
                return 0;
            coverage |= 1;
        }
        for (unsigned j = 0; j < sizeof model_inputs / sizeof *model_inputs; j++) {
            if (edges[i].target != model_inputs[j].base)
                continue;
            int count = model_inputs[j].count;
            if (duel_config_at(operand, 0) || duel_input_at(operand, -1) ||
                duel_input_at(operand, count) || duel_input_at(&edges[i].word, 0))
                return 0;
            for (int k = 0; k < count; k++) {
                const unsigned *p = duel_input_at(operand, k);
                if (!p || !p[0] || !p[1])
                    return 0;
                for (int m = 0; m < 7; m++)
                    if (!!p[m] != !!duel_command_ref(p + m))
                        return 0;
            }
            coverage |= 2u << j;
        }
    }
    return coverage == 15;
}

const char *duel_path_ref(const unsigned *operand, int n) {
    const unsigned *table = duel_command_ref(operand);
    if (!table || n < 0)
        abort();
    size_t bytes_left = (duel_commands + stream_size) - (const unsigned char *)table;
    if ((size_t)n >= bytes_left / 4)
        abort();
    const char *path = duel_command_ref(table + n);
    if (table[n] && !path)
        abort();
    return path;
}

/* 02027180 uses eight serialized words per background. Only the name
 * is a relocation. The current opening has no background objects. */
const unsigned *duel_bg_at(const unsigned *site,int index) {
    const unsigned char *base=duel_command_ref(site);
    if(!base||index<0||((uintptr_t)base&3))return NULL;
    size_t off=(uintptr_t)base-(uintptr_t)duel_commands;
    if(off>stream_size || (size_t)index>=(stream_size-off)/32)return NULL;
    const unsigned *r=(const unsigned *)(base+32u*index);
    const char *path=duel_command_ref(r);
    if(r[0]&&!path)return NULL;
    if(path){
        size_t start=(uintptr_t)path-(uintptr_t)duel_commands;
        if(start>=stream_size || !memchr(path,0,stream_size-start))return NULL;
    }
    if((r[1]&255)>1 || ((r[1]>>8)&255)>3 || (r[7]&~15u))return NULL;
    return r;
}

const char *duel_sprite_path(const unsigned *site) {
    const char *path = duel_command_ref(site);
    if (!path)
        return NULL;
    size_t start = (uintptr_t)path - (uintptr_t)duel_commands;
    if (start >= stream_size || !memchr(path, 0, stream_size - start))
        return NULL;
    return path;
}

/* 0202884c. Both record formats store names as relocated words. The
 * selector determines how many words carry names, even when the stride
 * coincides with an unrelated table such as a model descriptor. */
const unsigned *duel_sprite_at(const unsigned *site, int index, int animated) {
    const unsigned char *base = duel_command_ref(site);
    if (!base || index < 0 || ((uintptr_t)base & 3))
        return NULL;
    size_t offset = (uintptr_t)base - (uintptr_t)duel_commands;
    unsigned names = animated ? 4 : 1;
    unsigned stride = (names + 7) * 4;
    if (offset > stream_size || (size_t)index >= (stream_size - offset) / stride)
        return NULL;
    const unsigned *record = (const unsigned *)(base + stride * (unsigned)index);
    for (unsigned i = 0; i < names; i++)
        if (record[i] && !duel_sprite_path(record+i))
            return NULL;
    unsigned kind = record[names] & 255, count = (record[names] >> 8) & 255;
    if (kind > 1 || count > (animated ? 24u : 11u))
        return NULL;
    return record;
}
