// Load only verified scalar tables and strings. Keep pointer tables in native C.
#include "pc/records.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int loaded;
int duel_records_ready(void) { return loaded; }

int duel_records_load(const char *path) {
    FILE *f=fopen(path,"rb");
    if (!f) return 0;
    uint32_t header[3];
    unsigned char tmp[sizeof duel_records];
    int ok=fread(header,sizeof header,1,f)==1 && !memcmp(header,"DR01",4)
        && header[1]==sizeof tmp && fread(tmp,sizeof tmp,1,f)==1
        && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    if (!ok) return 0;
    uint32_t crc=UINT32_MAX;
    for (size_t i=0;i<sizeof tmp;i++) {
        crc^=tmp[i];
        for (int j=0;j<8;j++) crc=(crc>>1)^((crc&1)?0xedb88320u:0);
    }
    if (~crc!=header[2]) return 0;
    memcpy(duel_records,tmp,sizeof tmp);
    loaded=1;
    return 1;
}
