/* EUR command streams are immutable. Only explicit operand sites in the
 * pack can denote references. Script IDs are stable for the process. */
#include "script_data.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { bytes = 150712, stream_size = 104880, edge_count = 3550, part_count = 312 };
static _Alignas(16) unsigned char duel_commands[stream_size];
static struct {
    unsigned offset, word;
    const unsigned char *target;
} edges[edge_count];
static struct {
    const unsigned char *base;
    int count;
} model_inputs[3];
static const unsigned char *configs;
static PcScriptPart parts[part_count];
static struct {
    unsigned begin, count;
    const PcScriptPart *parts;
} scripts[PC_SCRIPT_COUNT];
PcEffectDefinition data_ov002_022cd090[78];
static int loaded;
static PcLightDefaults lights;
_Static_assert(sizeof lights == 48, "EUR light records");
const PcLightDefaults *pc_light_defaults(void) { return loaded ? &lights : NULL; }

static unsigned next(const unsigned char **p) {
    uint32_t n;
    memcpy(&n, *p, sizeof n);
    *p += sizeof n;
    return n;
}

static int unpack(const unsigned char *buf) {
    const unsigned char *p = buf + 4, *end = buf + bytes;
    if (memcmp(buf, "GXS2", 4) || next(&p) != stream_size || next(&p) != edge_count)
        return 0;
    memcpy(duel_commands, p, stream_size);
    p += stream_size;
    for (unsigned i = 0; i < edge_count; i++) {
        unsigned site = next(&p), word = next(&p), target = next(&p);
        if (site > stream_size - 4 || target >= stream_size || (i && edges[i - 1].offset >= site) ||
            memcmp(duel_commands + site, &word, 4))
            return 0;
        edges[i].offset = site;
        edges[i].word = word;
        edges[i].target = duel_commands + target;
    }
    unsigned used = 0;
    for (unsigned i = 0; i < PC_SCRIPT_COUNT; i++) {
        if (end - p < 8)
            return 0;
        unsigned count = next(&p), n = next(&p);
        if (n > 128 || count > n || n > part_count - used || end - p < 8 * n)
            return 0;
        scripts[i].begin = n ? 0xf1000000u : 0;
        scripts[i].count = n;
        scripts[i].parts = n ? parts + used : NULL;
        if (i >= 2 && i < PC_FOCUS_SCRIPT)
            data_ov002_022cd090[i - 2] = (PcEffectDefinition){n ? &scripts[i].begin : NULL, (int)count};
        for (unsigned j = 0; j < n; j++) {
            unsigned offset = next(&p), kind = next(&p);
            if (offset > stream_size - 4 || offset % 4 || kind >= 7)
                return 0;
            parts[used++] = (PcScriptPart){duel_commands + offset, kind};
        }
    }
    if (used != part_count || end - p != 28 + sizeof lights)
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
    return duel_check_input_contracts();
}

int duel_script_data_load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f)
        return 0;
    unsigned char *buf = malloc(bytes);
    int ok = buf && fread(buf, 1, bytes, f) == bytes && fgetc(f) == EOF && !ferror(f);
    fclose(f);
    if (ok) {
        uint32_t crc = UINT32_MAX;
        for (unsigned i = 0; i < bytes; i++) {
            crc ^= buf[i];
            for (unsigned j = 0; j < 8; j++)
                crc = (crc >> 1) ^ ((0u - (crc & 1)) & 0xedb88320u);
        }
        ok = ~crc == 0x5ff4c9fdu;
        if (ok && !loaded)
            ok = loaded = unpack(buf);
    }
    free(buf);
    return ok;
}

unsigned *duel_script_header(unsigned i) {
    return loaded && i < PC_SCRIPT_COUNT && scripts[i].begin ? &scripts[i].begin : NULL;
}
const PcScriptPart *duel_script_parts(unsigned i, unsigned *count) {
    if (!loaded || !count || i >= PC_SCRIPT_COUNT)
        return NULL;
    *count = scripts[i].count;
    return scripts[i].parts;
}
const void *duel_command_ref(const void *operand) {
    uintptr_t offset = (uintptr_t)operand - (uintptr_t)duel_commands;
    size_t lo = 0, hi = sizeof edges / sizeof *edges;
    if (!edges[0].target || offset > sizeof duel_commands - 4)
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
const void *duel_config_at(const unsigned *operand, int n) {
    if (!configs || (unsigned)n >= 17 || duel_command_ref(operand) != configs)
        return NULL;
    return configs + n * 44;
}

const unsigned *duel_input_at(const unsigned *operand, int n) {
    const void *base = duel_command_ref(operand);
    for (size_t i = 0; i < sizeof model_inputs / sizeof *model_inputs; i++)
        if (base == model_inputs[i].base && n >= 0 && n < model_inputs[i].count)
            return (const unsigned *)base + 11 * n;
    return NULL;
}

int duel_check_input_contracts(void) {
    unsigned coverage = 0;
    for (size_t i = 0; i < sizeof edges / sizeof *edges; i++) {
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

/* Distinct monplane tables for command 60. EUR symbol boundaries give
 * 0xb14, 0x268 and 0x30 bytes, including 20, 0 and 4 bytes of padding. */
const unsigned *duel_track_at(const unsigned *operand, int n) {
    const unsigned *base = duel_command_ref(operand);
    if (!base)
        return NULL;
    unsigned count;
    switch (*operand) {
    case 0x020f0de0:
        count = 64;
        break;
    case 0x020f7768:
        count = 14;
        break;
    case 0x020f79d0:
        count = 1;
        break;
    default:
        return NULL;
    }
    if ((unsigned)n >= count)
        return NULL;
    return base + 11 * n;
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
