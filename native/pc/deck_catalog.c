#include "deck_catalog.h"
#include "resources.h"
#include "duel_card_tables.h"
#include <string.h>

extern char *GameText_Get(int id);
extern int Duelist_GetForPerson(int person);

/* EUR gDeckRecords, with the path relocations resolved to native strings.
 * The first row is empty. Only the ROM records have a stride of 12. */
typedef struct {
    const char *deck;               /* the path of its file */
    uint16_t person, name, level, reserved;
} DeckRecord;

static char gDeckPath011[]="deck/011.ydc";    /* "deck/011.ydc" */
static char gDeckPathSS3702[]="deck/SS3702.ydc";    /* "deck/SS3702.ydc" */
static char gDeckPathSs0404[]="deck/SS0404.ydc";    /* "deck/SS0404.ydc" */
static char gDeckPathSS3801[]="deck/SS3801.ydc";    /* "deck/SS3801.ydc" */
static char gDeckPath_SS2802[]="deck/SS2802.ydc";    /* "deck/SS2802.ydc" */
static char gDeckPathSs1704[]="deck/SS1704.ydc";    /* "deck/SS1704.ydc" */
static char gDeckPathSS2503[]="deck/SS2503.ydc";    /* "deck/SS2503.ydc" */
static char gDeckPath_SS3802[]="deck/SS3802.ydc";    /* "deck/SS3802.ydc" */
static char gDeckPathSs1504[]="deck/SS1504.ydc";    /* "deck/SS1504.ydc" */
static char gDeckPathSS1501[]="deck/SS1501.ydc";    /* "deck/SS1501.ydc" */
static char gDeckPathSS2504[]="deck/SS2504.ydc";    /* "deck/SS2504.ydc" */
static char gDeckPathSS1701[]="deck/SS1701.ydc";    /* "deck/SS1701.ydc" */
static char gDeckPathSS1703[]="deck/SS1703.ydc";    /* "deck/SS1703.ydc" */
static char gDeckPathSs1904[]="deck/SS1904.ydc";    /* "deck/SS1904.ydc" */
static char gDeckPath_SS1903[]="deck/SS1903.ydc";    /* "deck/SS1903.ydc" */
static char gDeckPathSS1902[]="deck/SS1902.ydc";    /* "deck/SS1902.ydc" */
static char gDeckPathSs0901[]="deck/SS0901.ydc";    /* "deck/SS0901.ydc" */
static char gDeckPathSS1905[]="deck/SS1905.ydc";    /* "deck/SS1905.ydc" */
static char gDeckPathSS0605[]="deck/SS0605.ydc";    /* "deck/SS0605.ydc" */
static char gDeckPath_SS2502[]="deck/SS2502.ydc";    /* "deck/SS2502.ydc" */
static char gDeckPathSS1402[]="deck/SS1402.ydc";    /* "deck/SS1402.ydc" */
static char gDeckPathSs1702[]="deck/SS1702.ydc";    /* "deck/SS1702.ydc" */
static char gDeckPathSs2702[]="deck/SS2702.ydc";    /* "deck/SS2702.ydc" */
static char gDeckPathSS1201[]="deck/SS1201.ydc";    /* "deck/SS1201.ydc" */
static char gDeckPathSS4901[]="deck/SS4901.ydc";    /* "deck/SS4901.ydc" */
static char gDeckPathSs1202[]="deck/SS1202.ydc";    /* "deck/SS1202.ydc" */
static char gDeckPathSS0802[]="deck/SS0802.ydc";    /* "deck/SS0802.ydc" */
static char gDeckPath_SS5402[]="deck/SS5402.ydc";    /* "deck/SS5402.ydc" */
static char gDeckPathSs5403[]="deck/SS5403.ydc";    /* "deck/SS5403.ydc" */
static char gDeckPathSs5501[]="deck/SS5501.ydc";    /* "deck/SS5501.ydc" */
static char gDeckPathSS5503[]="deck/SS5503.ydc";    /* "deck/SS5503.ydc" */
static char gDeckPath_SS5603[]="deck/SS5603.ydc";    /* "deck/SS5603.ydc" */
static char gDeckPathSS5602[]="deck/SS5602.ydc";    /* "deck/SS5602.ydc" */
static char gDeckPathSS5703[]="deck/SS5703.ydc";    /* "deck/SS5703.ydc" */
static char gDeckPathSs0608[]="deck/SS0608.ydc";    /* "deck/SS0608.ydc" */
static char gDeckPath_SS5903[]="deck/SS5903.ydc";    /* "deck/SS5903.ydc" */
static char gDeckPathSS6002[]="deck/SS6002.ydc";    /* "deck/SS6002.ydc" */
static char gDeckPathSs0702[]="deck/SS0702.ydc";    /* "deck/SS0702.ydc" */
static char gDeckPathSs0703[]="deck/SS0703.ydc";    /* "deck/SS0703.ydc" */
static char gDeckPathSS0505[]="deck/SS0505.ydc";    /* "deck/SS0505.ydc" */
static char gDeckPathSS6101[]="deck/SS6101.ydc";    /* "deck/SS6101.ydc" */
static char gDeckPathSS0506[]="deck/SS0506.ydc";    /* "deck/SS0506.ydc" */
static char gDeckPathSS6103[]="deck/SS6103.ydc";    /* "deck/SS6103.ydc" */
static char gDeckPathSS6201[]="deck/SS6201.ydc";    /* "deck/SS6201.ydc" */
static char gDeckPathSs6202[]="deck/SS6202.ydc";    /* "deck/SS6202.ydc" */
static char gDeckPath_SS6001[]="deck/SS6001.ydc";    /* "deck/SS6001.ydc" */
static char gDeckPathSs5902[]="deck/SS5902.ydc";    /* "deck/SS5902.ydc" */
static char gDeckPath_SS0602[]="deck/SS0602.ydc";    /* "deck/SS0602.ydc" */
static char gDeckPathSS5702[]="deck/SS5702.ydc";    /* "deck/SS5702.ydc" */
static char gDeckPathSs5701[]="deck/SS5701.ydc";    /* "deck/SS5701.ydc" */
static char gDeckPathSS5601[]="deck/SS5601.ydc";    /* "deck/SS5601.ydc" */
static char gDeckPathSS0606[]="deck/SS0606.ydc";    /* "deck/SS0606.ydc" */
static char gDeckPathSs0507[]="deck/SS0507.ydc";    /* "deck/SS0507.ydc" */
static char gDeckPathSS6301[]="deck/SS6301.ydc";    /* "deck/SS6301.ydc" */
static char gDeckPathSS0501[]="deck/SS0501.ydc";    /* "deck/SS0501.ydc" */
static char gDeckPathSS5202[]="deck/SS5202.ydc";    /* "deck/SS5202.ydc" */
static char gDeckPathSs4801[]="deck/SS4801.ydc";    /* "deck/SS4801.ydc" */
static char gDeckPathSs4502[]="deck/SS4502.ydc";    /* "deck/SS4502.ydc" */
static char gDeckPath_SS4103[]="deck/SS4103.ydc";    /* "deck/SS4103.ydc" */
static char gDeckPathSS0902[]="deck/SS0902.ydc";    /* "deck/SS0902.ydc" */
static char gDeckPathSS6302[]="deck/SS6302.ydc";    /* "deck/SS6302.ydc" */
static char gDeckPathSs3701[]="deck/SS3701.ydc";    /* "deck/SS3701.ydc" */
static char gDeckPathSS2801[]="deck/SS2801.ydc";    /* "deck/SS2801.ydc" */
static char gDeckPath_SS1302[]="deck/SS1302.ydc";    /* "deck/SS1302.ydc" */
static char gDeckPathSs6303[]="deck/SS6303.ydc";    /* "deck/SS6303.ydc" */
static char gDeckPathSs2501[]="deck/SS2501.ydc";    /* "deck/SS2501.ydc" */
static char gDeckPathSs1503[]="deck/SS1503.ydc";    /* "deck/SS1503.ydc" */
static char gDeckPath_SS1502[]="deck/SS1502.ydc";    /* "deck/SS1502.ydc" */
static char gDeckPathSS6401[]="deck/SS6401.ydc";    /* "deck/SS6401.ydc" */
static char gDeckPathSS6402[]="deck/SS6402.ydc";    /* "deck/SS6402.ydc" */
static char gDeckPathSS6403[]="deck/SS6403.ydc";    /* "deck/SS6403.ydc" */
static char gDeckPathSS0405[]="deck/SS0405.ydc";    /* "deck/SS0405.ydc" */
static char gDeckPathSs6501[]="deck/SS6501.ydc";    /* "deck/SS6501.ydc" */
static char gDeckPathSS1401[]="deck/SS1401.ydc";    /* "deck/SS1401.ydc" */
static char gDeckPathSS1301[]="deck/SS1301.ydc";    /* "deck/SS1301.ydc" */
static char gDeckPath_SS1901[]="deck/SS1901.ydc";    /* "deck/SS1901.ydc" */
static char gDeckPathSs0701[]="deck/SS0701.ydc";    /* "deck/SS0701.ydc" */
static char gDeckPathSs0801[]="deck/SS0801.ydc";    /* "deck/SS0801.ydc" */
static char gDeckPathSS0609[]="deck/SS0609.ydc";    /* "deck/SS0609.ydc" */
static char gDeckPath_SS0607[]="deck/SS0607.ydc";    /* "deck/SS0607.ydc" */
static char gDeckPathSs0604[]="deck/SS0604.ydc";    /* "deck/SS0604.ydc" */
static char gDeckPathSS0603[]="deck/SS0603.ydc";    /* "deck/SS0603.ydc" */
static char gDeckPathSS0601[]="deck/SS0601.ydc";    /* "deck/SS0601.ydc" */
static char gDeckPathSs0402[]="deck/SS0402.ydc";    /* "deck/SS0402.ydc" */
static char gDeckPath_SS6503[]="deck/SS6503.ydc";    /* "deck/SS6503.ydc" */
static char gDeckPathSS2701[]="deck/SS2701.ydc";    /* "deck/SS2701.ydc" */
static char gDeckPathSs5301[]="deck/SS5301.ydc";    /* "deck/SS5301.ydc" */
static char gDeckPathSS6801[]="deck/SS6801.ydc";    /* "deck/SS6801.ydc" */
static char gDeckPathSS7001[]="deck/SS7001.ydc";    /* "deck/SS7001.ydc" */
static char gDeckPath_SS4101[]="deck/SS4101.ydc";    /* "deck/SS4101.ydc" */
static char gDeckPathSS5302[]="deck/SS5302.ydc";    /* "deck/SS5302.ydc" */
static char gDeckPathSs4102[]="deck/SS4102.ydc";    /* "deck/SS4102.ydc" */
static char gDeckPathSs7401[]="deck/SS7401.ydc";    /* "deck/SS7401.ydc" */
static char gDeckPathSS0101[]="deck/SS0101.ydc";    /* "deck/SS0101.ydc" */
static char gDeckPathSS7601[]="deck/SS7601.ydc";    /* "deck/SS7601.ydc" */
static char gDeckPathSS7801[]="deck/SS7801.ydc";    /* "deck/SS7801.ydc" */
static char gDeckPathSs0105[]="deck/SS0105.ydc";    /* "deck/SS0105.ydc" */
static char gDeckPathSS5201[]="deck/SS5201.ydc";    /* "deck/SS5201.ydc" */
static char gDeckPathSs5401[]="deck/SS5401.ydc";    /* "deck/SS5401.ydc" */
static char gDeckPathSS7901[]="deck/SS7901.ydc";    /* "deck/SS7901.ydc" */
static char gDeckPath_SS8001[]="deck/SS8001.ydc";    /* "deck/SS8001.ydc" */
static char gDeckPath_SS7701[]="deck/SS7701.ydc";    /* "deck/SS7701.ydc" */
static char gDeckPathSS8101[]="deck/SS8101.ydc";    /* "deck/SS8101.ydc" */
static char gDeckPathSS7501[]="deck/SS7501.ydc";    /* "deck/SS7501.ydc" */
static char gDeckPathSS8201[]="deck/SS8201.ydc";    /* "deck/SS8201.ydc" */
static char gDeckPathSs7301[]="deck/SS7301.ydc";    /* "deck/SS7301.ydc" */
static char gDeckPathSs7201[]="deck/SS7201.ydc";    /* "deck/SS7201.ydc" */
static char gDeckPathSS7101[]="deck/SS7101.ydc";    /* "deck/SS7101.ydc" */
static char gDeckPathSS8301[]="deck/SS8301.ydc";    /* "deck/SS8301.ydc" */
static char gDeckPathSS6901[]="deck/SS6901.ydc";    /* "deck/SS6901.ydc" */
static char gDeckPath_SS0104[]="deck/SS0104.ydc";    /* "deck/SS0104.ydc" */
static char gDeckPathSs6603[]="deck/SS6603.ydc";    /* "deck/SS6603.ydc" */
static char gDeckPathSs6602[]="deck/SS6602.ydc";    /* "deck/SS6602.ydc" */
static char gDeckPathSS6601[]="deck/SS6601.ydc";    /* "deck/SS6601.ydc" */
static char gDeckPath_SS0103[]="deck/SS0103.ydc";    /* "deck/SS0103.ydc" */
static char gDeckPathSs6502[]="deck/SS6502.ydc";    /* "deck/SS6502.ydc" */
static char gDeckPathSS0106[]="deck/SS0106.ydc";    /* "deck/SS0106.ydc" */
static char gDeckPathSs0107[]="deck/SS0107.ydc";    /* "deck/SS0107.ydc" */
static char gDeckPathSS0201[]="deck/SS0201.ydc";    /* "deck/SS0201.ydc" */
static char gDeckPathSs0401[]="deck/SS0401.ydc";    /* "deck/SS0401.ydc" */
static char gDeckPathSS4501[]="deck/SS4501.ydc";    /* "deck/SS4501.ydc" */
static char gDeckPathSs0203[]="deck/SS0203.ydc";    /* "deck/SS0203.ydc" */
static char gDeckPathSS0301[]="deck/SS0301.ydc";    /* "deck/SS0301.ydc" */
static char gDeckPathSS6203[]="deck/SS6203.ydc";    /* "deck/SS6203.ydc" */
static char gDeckPath_SS0303[]="deck/SS0303.ydc";    /* "deck/SS0303.ydc" */
static char gDeckPathSS0204[]="deck/SS0204.ydc";    /* "deck/SS0204.ydc" */
static char gDeckPathSS6102[]="deck/SS6102.ydc";    /* "deck/SS6102.ydc" */
static char gDeckPathSS0302[]="deck/SS0302.ydc";    /* "deck/SS0302.ydc" */
static char gDeckPathSs9901[]="deck/SS9901.ydc";    /* "deck/SS9901.ydc" */
static char gDeckPathSs0705[]="deck/SS0705.ydc";    /* "deck/SS0705.ydc" */
static char gDeckPath_SS0704[]="deck/SS0704.ydc";    /* "deck/SS0704.ydc" */
static char gDeckPath_SS0403[]="deck/SS0403.ydc";    /* "deck/SS0403.ydc" */
static char gDeckPathSs0202[]="deck/SS0202.ydc";    /* "deck/SS0202.ydc" */
static char gDeckPathSs0304[]="deck/SS0304.ydc";    /* "deck/SS0304.ydc" */
static char gDeckPathSS0102[]="deck/SS0102.ydc";    /* "deck/SS0102.ydc" */
static char gDeckPathSS0503[]="deck/SS0503.ydc";    /* "deck/SS0503.ydc" */
static char gDeckPathSS0504[]="deck/SS0504.ydc";    /* "deck/SS0504.ydc" */
static char gDeckPathSs5901[]="deck/SS5901.ydc";    /* "deck/SS5901.ydc" */
static char gDeckPathSS5801[]="deck/SS5801.ydc";    /* "deck/SS5801.ydc" */
static char gDeckPathSS0502[]="deck/SS0502.ydc";    /* "deck/SS0502.ydc" */
static char gDeckPathSS5502[]="deck/SS5502.ydc";    /* "deck/SS5502.ydc" */

const DeckRecord gDeckRecords[145] = {
    { 0, 0, 0, 0, 0 },
    { gDeckPathSS0101, 1, 1, 8, 0 },
    { gDeckPathSS0102, 1, 2, 16, 0 },
    { gDeckPath_SS0103, 1, 3, 20, 0 },
    { gDeckPath_SS0104, 1, 4, 32, 0 },
    { gDeckPathSs0105, 1, 5, 32, 0 },
    { gDeckPathSS0106, 1, 6, 34, 0 },
    { gDeckPathSs0107, 1, 7, 32, 0 },
    { gDeckPathSS0201, 2, 8, 5, 0 },
    { gDeckPathSs0202, 2, 9, 12, 0 },
    { gDeckPathSs0203, 2, 10, 26, 0 },
    { gDeckPathSS0204, 2, 11, 22, 0 },
    { gDeckPathSS0301, 3, 12, 10, 0 },
    { gDeckPathSS0302, 3, 13, 20, 0 },
    { gDeckPath_SS0303, 3, 14, 26, 0 },
    { gDeckPathSs0304, 3, 15, 22, 0 },
    { gDeckPathSs0401, 4, 16, 10, 0 },
    { gDeckPathSs0402, 4, 17, 16, 0 },
    { gDeckPath_SS0403, 4, 18, 24, 0 },
    { gDeckPathSs0404, 4, 19, 24, 0 },
    { gDeckPathSS0405, 4, 20, 24, 0 },
    { gDeckPathSS0501, 5, 21, 12, 0 },
    { gDeckPathSS0502, 5, 22, 15, 0 },
    { gDeckPathSS0503, 5, 23, 23, 0 },
    { gDeckPathSS0504, 5, 24, 22, 0 },
    { gDeckPathSS0505, 5, 25, 25, 0 },
    { gDeckPathSS0506, 5, 26, 26, 0 },
    { gDeckPathSs0507, 5, 27, 25, 0 },
    { gDeckPathSS0601, 6, 28, 14, 0 },
    { gDeckPath_SS0602, 6, 29, 18, 0 },
    { gDeckPathSS0603, 6, 30, 20, 0 },
    { gDeckPathSs0604, 6, 31, 20, 0 },
    { gDeckPathSS0605, 6, 32, 20, 0 },
    { gDeckPathSS0606, 6, 33, 20, 0 },
    { gDeckPath_SS0607, 6, 34, 20, 0 },
    { gDeckPathSs0608, 6, 35, 18, 0 },
    { gDeckPathSS0609, 6, 36, 20, 0 },
    { gDeckPathSs0701, 7, 37, 30, 0 },
    { gDeckPathSs0801, 8, 38, 4, 0 },
    { gDeckPathSS0802, 8, 39, 7, 0 },
    { gDeckPathSs0901, 9, 40, 4, 0 },
    { gDeckPathSS0902, 9, 41, 7, 0 },
    { gDeckPathSS1201, 12, 42, 11, 0 },
    { gDeckPathSs1202, 12, 43, 14, 0 },
    { gDeckPathSS1301, 13, 44, 5, 0 },
    { gDeckPath_SS1302, 13, 45, 10, 0 },
    { gDeckPathSS1401, 14, 46, 7, 0 },
    { gDeckPathSS1402, 14, 47, 12, 0 },
    { gDeckPathSS1501, 15, 48, 16, 0 },
    { gDeckPath_SS1502, 15, 49, 20, 0 },
    { gDeckPathSs1503, 15, 50, 20, 0 },
    { gDeckPathSs1504, 15, 51, 30, 0 },
    { gDeckPathSS1701, 17, 52, 30, 0 },
    { gDeckPathSs1702, 17, 53, 32, 0 },
    { gDeckPathSS1703, 17, 54, 34, 0 },
    { gDeckPathSs1704, 17, 55, 34, 0 },
    { gDeckPath011, 17, 56, 0, 0 },
    { gDeckPath_SS1901, 19, 57, 16, 0 },
    { gDeckPathSS1902, 19, 58, 18, 0 },
    { gDeckPath_SS1903, 19, 59, 24, 0 },
    { gDeckPathSs1904, 19, 60, 25, 0 },
    { gDeckPathSS1905, 19, 61, 25, 0 },
    { gDeckPathSs2501, 25, 64, 16, 0 },
    { gDeckPath_SS2502, 25, 65, 24, 0 },
    { gDeckPathSS2503, 25, 66, 30, 0 },
    { gDeckPathSS2504, 25, 67, 26, 0 },
    { gDeckPathSS2701, 27, 68, 12, 0 },
    { gDeckPathSs2702, 27, 69, 16, 0 },
    { gDeckPathSS2801, 28, 70, 13, 0 },
    { gDeckPath_SS2802, 28, 71, 14, 0 },
    { gDeckPathSs3701, 37, 74, 18, 0 },
    { gDeckPathSS3702, 37, 75, 20, 0 },
    { gDeckPathSS3801, 38, 76, 18, 0 },
    { gDeckPath_SS3802, 38, 77, 20, 0 },
    { gDeckPath_SS4101, 41, 78, 20, 0 },
    { gDeckPathSs4102, 41, 79, 20, 0 },
    { gDeckPath_SS4103, 41, 80, 25, 0 },
    { gDeckPathSS4501, 45, 81, 12, 0 },
    { gDeckPathSs4502, 45, 82, 18, 0 },
    { gDeckPathSs4801, 48, 84, 20, 0 },
    { gDeckPathSS4901, 49, 85, 30, 0 },
    { gDeckPathSS5201, 52, 86, 24, 0 },
    { gDeckPathSS5202, 52, 87, 28, 0 },
    { gDeckPathSS5202, 52, 88, 0, 0 },
    { gDeckPathSs5301, 53, 89, 25, 0 },
    { gDeckPathSS5302, 53, 90, 28, 0 },
    { gDeckPathSs5401, 54, 91, 26, 0 },
    { gDeckPath_SS5402, 54, 92, 26, 0 },
    { gDeckPathSs5403, 54, 93, 26, 0 },
    { gDeckPathSs5501, 55, 94, 27, 0 },
    { gDeckPathSS5502, 55, 95, 27, 0 },
    { gDeckPathSS5503, 55, 96, 27, 0 },
    { gDeckPathSS5601, 56, 97, 28, 0 },
    { gDeckPathSS5602, 56, 98, 28, 0 },
    { gDeckPath_SS5603, 56, 99, 28, 0 },
    { gDeckPathSs5701, 57, 100, 18, 0 },
    { gDeckPathSS5702, 57, 154, 29, 0 },
    { gDeckPathSS5703, 57, 101, 29, 0 },
    { gDeckPathSS5801, 67, 102, 30, 0 },
    { gDeckPath011, 67, 103, 30, 0 },
    { gDeckPathSs5901, 59, 104, 40, 0 },
    { gDeckPathSs5902, 59, 105, 40, 0 },
    { gDeckPath_SS5903, 59, 106, 40, 0 },
    { gDeckPath_SS6001, 60, 108, 24, 0 },
    { gDeckPathSS6002, 60, 109, 24, 0 },
    { gDeckPath011, 60, 110, 0, 0 },
    { gDeckPathSs0702, 7, 111, 38, 0 },
    { gDeckPathSs0703, 7, 112, 38, 0 },
    { gDeckPath_SS0704, 7, 113, 38, 0 },
    { gDeckPathSs0705, 7, 114, 38, 0 },
    { gDeckPathSs9901, 86, 115, 10, 0 },
    { gDeckPathSS6101, 61, 116, 6, 0 },
    { gDeckPathSS6102, 61, 117, 9, 0 },
    { gDeckPathSS6103, 61, 118, 11, 0 },
    { gDeckPathSS6201, 62, 119, 6, 0 },
    { gDeckPathSs6202, 62, 120, 9, 0 },
    { gDeckPathSS6203, 62, 121, 11, 0 },
    { gDeckPathSS6301, 63, 122, 4, 0 },
    { gDeckPathSS6302, 63, 123, 7, 0 },
    { gDeckPathSs6303, 63, 124, 9, 0 },
    { gDeckPathSS6401, 64, 125, 4, 0 },
    { gDeckPathSS6402, 64, 126, 7, 0 },
    { gDeckPathSS6403, 64, 127, 9, 0 },
    { gDeckPathSs6501, 65, 128, 3, 0 },
    { gDeckPathSs6502, 65, 129, 5, 0 },
    { gDeckPath_SS6503, 65, 130, 7, 0 },
    { gDeckPathSS6601, 66, 131, 3, 0 },
    { gDeckPathSs6602, 66, 132, 5, 0 },
    { gDeckPathSs6603, 66, 133, 7, 0 },
    { gDeckPathSS6801, 68, 138, 28, 0 },
    { gDeckPathSS6901, 69, 139, 12, 0 },
    { gDeckPathSS7001, 70, 140, 12, 0 },
    { gDeckPathSS7101, 71, 141, 20, 0 },
    { gDeckPathSs7201, 72, 142, 15, 0 },
    { gDeckPathSs7301, 73, 143, 20, 0 },
    { gDeckPathSs7401, 74, 144, 26, 0 },
    { gDeckPathSS7501, 75, 145, 18, 0 },
    { gDeckPathSS7601, 76, 146, 14, 0 },
    { gDeckPath_SS7701, 77, 147, 25, 0 },
    { gDeckPathSS7801, 78, 148, 15, 0 },
    { gDeckPathSS7901, 79, 149, 16, 0 },
    { gDeckPath_SS8001, 80, 150, 23, 0 },
    { gDeckPathSS8101, 81, 151, 27, 0 },
    { gDeckPathSS8201, 82, 152, 19, 0 },
    { gDeckPathSS8301, 83, 153, 21, 0 },
};

const char *Deck_GetFile(int id) {
    return gDeckRecords[id].deck;
}
char *Deck_GetName(int id) {
    return GameText_Get(0x8ca + gDeckRecords[id].name);
}
unsigned Deck_GetLevel(int id) {
    return gDeckRecords[id].level;
}
int Deck_GetDuelist(int id) {
    return Duelist_GetForPerson(gDeckRecords[id].person);
}

static int read_section(const uint8_t **cursor, size_t *left, uint16_t *cards, unsigned slots,
                        uint16_t *last, uint32_t *count) {
    if (*left < 2)
        return 0;
    const uint8_t *p = *cursor;
    unsigned n = p[0] | p[1] << 8;
    if (n > slots + (last != NULL) || n * 2 + 2 > *left)
        return 0;
    p += 2;
    for (unsigned i = 0; i < n; ++i, p += 2) {
        uint16_t value = p[0] | p[1] << 8;
        if (i < slots)
            cards[i] = value;
        else
            *last = value;
    }
    *cursor = p;
    *left -= n * 2 + 2;
    *count = n;
    return 1;
}

int pc_decode_deck(PcDuelDeck *out, const uint8_t *bytes, size_t length) {
    if (!out || !bytes || length < 8)
        return 0;
    PcDuelDeck deck = {0};
    const uint8_t *p = bytes + 8;
    size_t left = length - 8;
    /* Deck_Load treats the final halfword as extra slot 31. */
    if (!read_section(&p, &left, deck.deck, 80, NULL, &deck.deckCount) ||
        !read_section(&p, &left, deck.extra, 30, &deck.padding, &deck.extraCount) ||
        !read_section(&p, &left, deck.side, 15, NULL, &deck.sideCount) || left)
        return 0;
    *out = deck;
    return 1;
}

int Deck_Load(PcDuelDeck *out, const char *path) {
    void *src = path ? duel_try_load(path, 4, 0) : NULL;
    if (!src)
        return 0;
    int ok = pc_decode_deck(out, src, duel_block_length(src));
    duel_free(src);
    return ok;
}

/* Local Duel_RunScene catalog path. At the standalone boundary the
 * previous scene has no text owner, so supply the original temporary
 * work area with host-sized pointers. GameText_Get streams the name. */
int pc_load_catalog_deck(int id, PcDuelDeck *out, char name[26]) {
    if (id <= 0 || id >= Deck_GetCount())
        return 0;
    PcDuelDeck deck;
    if (!Deck_Load(&deck, Deck_GetFile(id)))
        return 0;
    DuelCardTables *previous = gCardData, temporary;
    if (!previous)
        CardData_SetWork(&temporary);
    const char *text = Deck_GetName(id);
    size_t length = strlen(text);
    if (length < 26) {
        memcpy(name, text, length + 1);
        *out = deck;
    }
    gCardData = previous;
    return length < 26;
}
