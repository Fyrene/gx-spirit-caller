#include "deck_catalog.h"
#include "resources.h"
#include "duel_card_tables.h"
#include <string.h>

extern char *GameText_Get(int id);
extern int Duelist_GetForPerson(int person);

/* EUR data_020b52d0, with the path relocations resolved to native strings.
 * The first row is empty. Only the ROM records have a stride of 12. */
typedef struct {
    const char *deck;               /* the path of its file */
    uint16_t person, name, level, reserved;
} DeckRecord;

static char data_020c4638[]="deck/011.ydc";    /* "deck/011.ydc" */
static char data_020c4718[]="deck/SS3702.ydc";    /* "deck/SS3702.ydc" */
static char data_020c4728[]="deck/SS0404.ydc";    /* "deck/SS0404.ydc" */
static char data_020c4738[]="deck/SS3801.ydc";    /* "deck/SS3801.ydc" */
static char data_020c4748[]="deck/SS2802.ydc";    /* "deck/SS2802.ydc" */
static char data_020c4758[]="deck/SS1704.ydc";    /* "deck/SS1704.ydc" */
static char data_020c4768[]="deck/SS2503.ydc";    /* "deck/SS2503.ydc" */
static char data_020c4778[]="deck/SS3802.ydc";    /* "deck/SS3802.ydc" */
static char data_020c4788[]="deck/SS1504.ydc";    /* "deck/SS1504.ydc" */
static char data_020c4798[]="deck/SS1501.ydc";    /* "deck/SS1501.ydc" */
static char data_020c47a8[]="deck/SS2504.ydc";    /* "deck/SS2504.ydc" */
static char data_020c47b8[]="deck/SS1701.ydc";    /* "deck/SS1701.ydc" */
static char data_020c47c8[]="deck/SS1703.ydc";    /* "deck/SS1703.ydc" */
static char data_020c47d8[]="deck/SS1904.ydc";    /* "deck/SS1904.ydc" */
static char data_020c47e8[]="deck/SS1903.ydc";    /* "deck/SS1903.ydc" */
static char data_020c47f8[]="deck/SS1902.ydc";    /* "deck/SS1902.ydc" */
static char data_020c4808[]="deck/SS0901.ydc";    /* "deck/SS0901.ydc" */
static char data_020c4818[]="deck/SS1905.ydc";    /* "deck/SS1905.ydc" */
static char data_020c4828[]="deck/SS0605.ydc";    /* "deck/SS0605.ydc" */
static char data_020c4838[]="deck/SS2502.ydc";    /* "deck/SS2502.ydc" */
static char data_020c4848[]="deck/SS1402.ydc";    /* "deck/SS1402.ydc" */
static char data_020c4858[]="deck/SS1702.ydc";    /* "deck/SS1702.ydc" */
static char data_020c4868[]="deck/SS2702.ydc";    /* "deck/SS2702.ydc" */
static char data_020c4878[]="deck/SS1201.ydc";    /* "deck/SS1201.ydc" */
static char data_020c4888[]="deck/SS4901.ydc";    /* "deck/SS4901.ydc" */
static char data_020c4898[]="deck/SS1202.ydc";    /* "deck/SS1202.ydc" */
static char data_020c48a8[]="deck/SS0802.ydc";    /* "deck/SS0802.ydc" */
static char data_020c48b8[]="deck/SS5402.ydc";    /* "deck/SS5402.ydc" */
static char data_020c48c8[]="deck/SS5403.ydc";    /* "deck/SS5403.ydc" */
static char data_020c48d8[]="deck/SS5501.ydc";    /* "deck/SS5501.ydc" */
static char data_020c48e8[]="deck/SS5503.ydc";    /* "deck/SS5503.ydc" */
static char data_020c48f8[]="deck/SS5603.ydc";    /* "deck/SS5603.ydc" */
static char data_020c4908[]="deck/SS5602.ydc";    /* "deck/SS5602.ydc" */
static char data_020c4918[]="deck/SS5703.ydc";    /* "deck/SS5703.ydc" */
static char data_020c4928[]="deck/SS0608.ydc";    /* "deck/SS0608.ydc" */
static char data_020c4938[]="deck/SS5903.ydc";    /* "deck/SS5903.ydc" */
static char data_020c4948[]="deck/SS6002.ydc";    /* "deck/SS6002.ydc" */
static char data_020c4958[]="deck/SS0702.ydc";    /* "deck/SS0702.ydc" */
static char data_020c4968[]="deck/SS0703.ydc";    /* "deck/SS0703.ydc" */
static char data_020c4978[]="deck/SS0505.ydc";    /* "deck/SS0505.ydc" */
static char data_020c4988[]="deck/SS6101.ydc";    /* "deck/SS6101.ydc" */
static char data_020c4998[]="deck/SS0506.ydc";    /* "deck/SS0506.ydc" */
static char data_020c49a8[]="deck/SS6103.ydc";    /* "deck/SS6103.ydc" */
static char data_020c49b8[]="deck/SS6201.ydc";    /* "deck/SS6201.ydc" */
static char data_020c49c8[]="deck/SS6202.ydc";    /* "deck/SS6202.ydc" */
static char data_020c49d8[]="deck/SS6001.ydc";    /* "deck/SS6001.ydc" */
static char data_020c49e8[]="deck/SS5902.ydc";    /* "deck/SS5902.ydc" */
static char data_020c49f8[]="deck/SS0602.ydc";    /* "deck/SS0602.ydc" */
static char data_020c4a08[]="deck/SS5702.ydc";    /* "deck/SS5702.ydc" */
static char data_020c4a18[]="deck/SS5701.ydc";    /* "deck/SS5701.ydc" */
static char data_020c4a28[]="deck/SS5601.ydc";    /* "deck/SS5601.ydc" */
static char data_020c4a38[]="deck/SS0606.ydc";    /* "deck/SS0606.ydc" */
static char data_020c4a48[]="deck/SS0507.ydc";    /* "deck/SS0507.ydc" */
static char data_020c4a58[]="deck/SS6301.ydc";    /* "deck/SS6301.ydc" */
static char data_020c4a68[]="deck/SS0501.ydc";    /* "deck/SS0501.ydc" */
static char data_020c4a78[]="deck/SS5202.ydc";    /* "deck/SS5202.ydc" */
static char data_020c4a88[]="deck/SS4801.ydc";    /* "deck/SS4801.ydc" */
static char data_020c4a98[]="deck/SS4502.ydc";    /* "deck/SS4502.ydc" */
static char data_020c4aa8[]="deck/SS4103.ydc";    /* "deck/SS4103.ydc" */
static char data_020c4ab8[]="deck/SS0902.ydc";    /* "deck/SS0902.ydc" */
static char data_020c4ac8[]="deck/SS6302.ydc";    /* "deck/SS6302.ydc" */
static char data_020c4ad8[]="deck/SS3701.ydc";    /* "deck/SS3701.ydc" */
static char data_020c4ae8[]="deck/SS2801.ydc";    /* "deck/SS2801.ydc" */
static char data_020c4af8[]="deck/SS1302.ydc";    /* "deck/SS1302.ydc" */
static char data_020c4b08[]="deck/SS6303.ydc";    /* "deck/SS6303.ydc" */
static char data_020c4b18[]="deck/SS2501.ydc";    /* "deck/SS2501.ydc" */
static char data_020c4b28[]="deck/SS1503.ydc";    /* "deck/SS1503.ydc" */
static char data_020c4b38[]="deck/SS1502.ydc";    /* "deck/SS1502.ydc" */
static char data_020c4b48[]="deck/SS6401.ydc";    /* "deck/SS6401.ydc" */
static char data_020c4b58[]="deck/SS6402.ydc";    /* "deck/SS6402.ydc" */
static char data_020c4b68[]="deck/SS6403.ydc";    /* "deck/SS6403.ydc" */
static char data_020c4b78[]="deck/SS0405.ydc";    /* "deck/SS0405.ydc" */
static char data_020c4b88[]="deck/SS6501.ydc";    /* "deck/SS6501.ydc" */
static char data_020c4b98[]="deck/SS1401.ydc";    /* "deck/SS1401.ydc" */
static char data_020c4ba8[]="deck/SS1301.ydc";    /* "deck/SS1301.ydc" */
static char data_020c4bb8[]="deck/SS1901.ydc";    /* "deck/SS1901.ydc" */
static char data_020c4bc8[]="deck/SS0701.ydc";    /* "deck/SS0701.ydc" */
static char data_020c4bd8[]="deck/SS0801.ydc";    /* "deck/SS0801.ydc" */
static char data_020c4be8[]="deck/SS0609.ydc";    /* "deck/SS0609.ydc" */
static char data_020c4bf8[]="deck/SS0607.ydc";    /* "deck/SS0607.ydc" */
static char data_020c4c08[]="deck/SS0604.ydc";    /* "deck/SS0604.ydc" */
static char data_020c4c18[]="deck/SS0603.ydc";    /* "deck/SS0603.ydc" */
static char data_020c4c28[]="deck/SS0601.ydc";    /* "deck/SS0601.ydc" */
static char data_020c4c38[]="deck/SS0402.ydc";    /* "deck/SS0402.ydc" */
static char data_020c4c48[]="deck/SS6503.ydc";    /* "deck/SS6503.ydc" */
static char data_020c4c58[]="deck/SS2701.ydc";    /* "deck/SS2701.ydc" */
static char data_020c4c68[]="deck/SS5301.ydc";    /* "deck/SS5301.ydc" */
static char data_020c4c78[]="deck/SS6801.ydc";    /* "deck/SS6801.ydc" */
static char data_020c4c88[]="deck/SS7001.ydc";    /* "deck/SS7001.ydc" */
static char data_020c4c98[]="deck/SS4101.ydc";    /* "deck/SS4101.ydc" */
static char data_020c4ca8[]="deck/SS5302.ydc";    /* "deck/SS5302.ydc" */
static char data_020c4cb8[]="deck/SS4102.ydc";    /* "deck/SS4102.ydc" */
static char data_020c4cc8[]="deck/SS7401.ydc";    /* "deck/SS7401.ydc" */
static char data_020c4cd8[]="deck/SS0101.ydc";    /* "deck/SS0101.ydc" */
static char data_020c4ce8[]="deck/SS7601.ydc";    /* "deck/SS7601.ydc" */
static char data_020c4cf8[]="deck/SS7801.ydc";    /* "deck/SS7801.ydc" */
static char data_020c4d08[]="deck/SS0105.ydc";    /* "deck/SS0105.ydc" */
static char data_020c4d18[]="deck/SS5201.ydc";    /* "deck/SS5201.ydc" */
static char data_020c4d28[]="deck/SS5401.ydc";    /* "deck/SS5401.ydc" */
static char data_020c4d38[]="deck/SS7901.ydc";    /* "deck/SS7901.ydc" */
static char data_020c4d48[]="deck/SS8001.ydc";    /* "deck/SS8001.ydc" */
static char data_020c4d58[]="deck/SS7701.ydc";    /* "deck/SS7701.ydc" */
static char data_020c4d68[]="deck/SS8101.ydc";    /* "deck/SS8101.ydc" */
static char data_020c4d78[]="deck/SS7501.ydc";    /* "deck/SS7501.ydc" */
static char data_020c4d88[]="deck/SS8201.ydc";    /* "deck/SS8201.ydc" */
static char data_020c4d98[]="deck/SS7301.ydc";    /* "deck/SS7301.ydc" */
static char data_020c4da8[]="deck/SS7201.ydc";    /* "deck/SS7201.ydc" */
static char data_020c4db8[]="deck/SS7101.ydc";    /* "deck/SS7101.ydc" */
static char data_020c4dc8[]="deck/SS8301.ydc";    /* "deck/SS8301.ydc" */
static char data_020c4dd8[]="deck/SS6901.ydc";    /* "deck/SS6901.ydc" */
static char data_020c4de8[]="deck/SS0104.ydc";    /* "deck/SS0104.ydc" */
static char data_020c4df8[]="deck/SS6603.ydc";    /* "deck/SS6603.ydc" */
static char data_020c4e08[]="deck/SS6602.ydc";    /* "deck/SS6602.ydc" */
static char data_020c4e18[]="deck/SS6601.ydc";    /* "deck/SS6601.ydc" */
static char data_020c4e28[]="deck/SS0103.ydc";    /* "deck/SS0103.ydc" */
static char data_020c4e38[]="deck/SS6502.ydc";    /* "deck/SS6502.ydc" */
static char data_020c4e48[]="deck/SS0106.ydc";    /* "deck/SS0106.ydc" */
static char data_020c4e58[]="deck/SS0107.ydc";    /* "deck/SS0107.ydc" */
static char data_020c4e68[]="deck/SS0201.ydc";    /* "deck/SS0201.ydc" */
static char data_020c4e78[]="deck/SS0401.ydc";    /* "deck/SS0401.ydc" */
static char data_020c4e88[]="deck/SS4501.ydc";    /* "deck/SS4501.ydc" */
static char data_020c4e98[]="deck/SS0203.ydc";    /* "deck/SS0203.ydc" */
static char data_020c4ea8[]="deck/SS0301.ydc";    /* "deck/SS0301.ydc" */
static char data_020c4eb8[]="deck/SS6203.ydc";    /* "deck/SS6203.ydc" */
static char data_020c4ec8[]="deck/SS0303.ydc";    /* "deck/SS0303.ydc" */
static char data_020c4ed8[]="deck/SS0204.ydc";    /* "deck/SS0204.ydc" */
static char data_020c50ec[]="deck/SS6102.ydc";    /* "deck/SS6102.ydc" */
static char data_020c50fc[]="deck/SS0302.ydc";    /* "deck/SS0302.ydc" */
static char data_020c510c[]="deck/SS9901.ydc";    /* "deck/SS9901.ydc" */
static char data_020c511c[]="deck/SS0705.ydc";    /* "deck/SS0705.ydc" */
static char data_020c512c[]="deck/SS0704.ydc";    /* "deck/SS0704.ydc" */
static char data_020c513c[]="deck/SS0403.ydc";    /* "deck/SS0403.ydc" */
static char data_020c514c[]="deck/SS0202.ydc";    /* "deck/SS0202.ydc" */
static char data_020c515c[]="deck/SS0304.ydc";    /* "deck/SS0304.ydc" */
static char data_020c516c[]="deck/SS0102.ydc";    /* "deck/SS0102.ydc" */
static char data_020c517c[]="deck/SS0503.ydc";    /* "deck/SS0503.ydc" */
static char data_020c518c[]="deck/SS0504.ydc";    /* "deck/SS0504.ydc" */
static char data_020c519c[]="deck/SS5901.ydc";    /* "deck/SS5901.ydc" */
static char data_020c51ac[]="deck/SS5801.ydc";    /* "deck/SS5801.ydc" */
static char data_020c51bc[]="deck/SS0502.ydc";    /* "deck/SS0502.ydc" */
static char data_020c51cc[]="deck/SS5502.ydc";    /* "deck/SS5502.ydc" */

const DeckRecord data_020b52d0[145] = {
    { 0, 0, 0, 0, 0 },
    { data_020c4cd8, 1, 1, 8, 0 },
    { data_020c516c, 1, 2, 16, 0 },
    { data_020c4e28, 1, 3, 20, 0 },
    { data_020c4de8, 1, 4, 32, 0 },
    { data_020c4d08, 1, 5, 32, 0 },
    { data_020c4e48, 1, 6, 34, 0 },
    { data_020c4e58, 1, 7, 32, 0 },
    { data_020c4e68, 2, 8, 5, 0 },
    { data_020c514c, 2, 9, 12, 0 },
    { data_020c4e98, 2, 10, 26, 0 },
    { data_020c4ed8, 2, 11, 22, 0 },
    { data_020c4ea8, 3, 12, 10, 0 },
    { data_020c50fc, 3, 13, 20, 0 },
    { data_020c4ec8, 3, 14, 26, 0 },
    { data_020c515c, 3, 15, 22, 0 },
    { data_020c4e78, 4, 16, 10, 0 },
    { data_020c4c38, 4, 17, 16, 0 },
    { data_020c513c, 4, 18, 24, 0 },
    { data_020c4728, 4, 19, 24, 0 },
    { data_020c4b78, 4, 20, 24, 0 },
    { data_020c4a68, 5, 21, 12, 0 },
    { data_020c51bc, 5, 22, 15, 0 },
    { data_020c517c, 5, 23, 23, 0 },
    { data_020c518c, 5, 24, 22, 0 },
    { data_020c4978, 5, 25, 25, 0 },
    { data_020c4998, 5, 26, 26, 0 },
    { data_020c4a48, 5, 27, 25, 0 },
    { data_020c4c28, 6, 28, 14, 0 },
    { data_020c49f8, 6, 29, 18, 0 },
    { data_020c4c18, 6, 30, 20, 0 },
    { data_020c4c08, 6, 31, 20, 0 },
    { data_020c4828, 6, 32, 20, 0 },
    { data_020c4a38, 6, 33, 20, 0 },
    { data_020c4bf8, 6, 34, 20, 0 },
    { data_020c4928, 6, 35, 18, 0 },
    { data_020c4be8, 6, 36, 20, 0 },
    { data_020c4bc8, 7, 37, 30, 0 },
    { data_020c4bd8, 8, 38, 4, 0 },
    { data_020c48a8, 8, 39, 7, 0 },
    { data_020c4808, 9, 40, 4, 0 },
    { data_020c4ab8, 9, 41, 7, 0 },
    { data_020c4878, 12, 42, 11, 0 },
    { data_020c4898, 12, 43, 14, 0 },
    { data_020c4ba8, 13, 44, 5, 0 },
    { data_020c4af8, 13, 45, 10, 0 },
    { data_020c4b98, 14, 46, 7, 0 },
    { data_020c4848, 14, 47, 12, 0 },
    { data_020c4798, 15, 48, 16, 0 },
    { data_020c4b38, 15, 49, 20, 0 },
    { data_020c4b28, 15, 50, 20, 0 },
    { data_020c4788, 15, 51, 30, 0 },
    { data_020c47b8, 17, 52, 30, 0 },
    { data_020c4858, 17, 53, 32, 0 },
    { data_020c47c8, 17, 54, 34, 0 },
    { data_020c4758, 17, 55, 34, 0 },
    { data_020c4638, 17, 56, 0, 0 },
    { data_020c4bb8, 19, 57, 16, 0 },
    { data_020c47f8, 19, 58, 18, 0 },
    { data_020c47e8, 19, 59, 24, 0 },
    { data_020c47d8, 19, 60, 25, 0 },
    { data_020c4818, 19, 61, 25, 0 },
    { data_020c4b18, 25, 64, 16, 0 },
    { data_020c4838, 25, 65, 24, 0 },
    { data_020c4768, 25, 66, 30, 0 },
    { data_020c47a8, 25, 67, 26, 0 },
    { data_020c4c58, 27, 68, 12, 0 },
    { data_020c4868, 27, 69, 16, 0 },
    { data_020c4ae8, 28, 70, 13, 0 },
    { data_020c4748, 28, 71, 14, 0 },
    { data_020c4ad8, 37, 74, 18, 0 },
    { data_020c4718, 37, 75, 20, 0 },
    { data_020c4738, 38, 76, 18, 0 },
    { data_020c4778, 38, 77, 20, 0 },
    { data_020c4c98, 41, 78, 20, 0 },
    { data_020c4cb8, 41, 79, 20, 0 },
    { data_020c4aa8, 41, 80, 25, 0 },
    { data_020c4e88, 45, 81, 12, 0 },
    { data_020c4a98, 45, 82, 18, 0 },
    { data_020c4a88, 48, 84, 20, 0 },
    { data_020c4888, 49, 85, 30, 0 },
    { data_020c4d18, 52, 86, 24, 0 },
    { data_020c4a78, 52, 87, 28, 0 },
    { data_020c4a78, 52, 88, 0, 0 },
    { data_020c4c68, 53, 89, 25, 0 },
    { data_020c4ca8, 53, 90, 28, 0 },
    { data_020c4d28, 54, 91, 26, 0 },
    { data_020c48b8, 54, 92, 26, 0 },
    { data_020c48c8, 54, 93, 26, 0 },
    { data_020c48d8, 55, 94, 27, 0 },
    { data_020c51cc, 55, 95, 27, 0 },
    { data_020c48e8, 55, 96, 27, 0 },
    { data_020c4a28, 56, 97, 28, 0 },
    { data_020c4908, 56, 98, 28, 0 },
    { data_020c48f8, 56, 99, 28, 0 },
    { data_020c4a18, 57, 100, 18, 0 },
    { data_020c4a08, 57, 154, 29, 0 },
    { data_020c4918, 57, 101, 29, 0 },
    { data_020c51ac, 67, 102, 30, 0 },
    { data_020c4638, 67, 103, 30, 0 },
    { data_020c519c, 59, 104, 40, 0 },
    { data_020c49e8, 59, 105, 40, 0 },
    { data_020c4938, 59, 106, 40, 0 },
    { data_020c49d8, 60, 108, 24, 0 },
    { data_020c4948, 60, 109, 24, 0 },
    { data_020c4638, 60, 110, 0, 0 },
    { data_020c4958, 7, 111, 38, 0 },
    { data_020c4968, 7, 112, 38, 0 },
    { data_020c512c, 7, 113, 38, 0 },
    { data_020c511c, 7, 114, 38, 0 },
    { data_020c510c, 86, 115, 10, 0 },
    { data_020c4988, 61, 116, 6, 0 },
    { data_020c50ec, 61, 117, 9, 0 },
    { data_020c49a8, 61, 118, 11, 0 },
    { data_020c49b8, 62, 119, 6, 0 },
    { data_020c49c8, 62, 120, 9, 0 },
    { data_020c4eb8, 62, 121, 11, 0 },
    { data_020c4a58, 63, 122, 4, 0 },
    { data_020c4ac8, 63, 123, 7, 0 },
    { data_020c4b08, 63, 124, 9, 0 },
    { data_020c4b48, 64, 125, 4, 0 },
    { data_020c4b58, 64, 126, 7, 0 },
    { data_020c4b68, 64, 127, 9, 0 },
    { data_020c4b88, 65, 128, 3, 0 },
    { data_020c4e38, 65, 129, 5, 0 },
    { data_020c4c48, 65, 130, 7, 0 },
    { data_020c4e18, 66, 131, 3, 0 },
    { data_020c4e08, 66, 132, 5, 0 },
    { data_020c4df8, 66, 133, 7, 0 },
    { data_020c4c78, 68, 138, 28, 0 },
    { data_020c4dd8, 69, 139, 12, 0 },
    { data_020c4c88, 70, 140, 12, 0 },
    { data_020c4db8, 71, 141, 20, 0 },
    { data_020c4da8, 72, 142, 15, 0 },
    { data_020c4d98, 73, 143, 20, 0 },
    { data_020c4cc8, 74, 144, 26, 0 },
    { data_020c4d78, 75, 145, 18, 0 },
    { data_020c4ce8, 76, 146, 14, 0 },
    { data_020c4d58, 77, 147, 25, 0 },
    { data_020c4cf8, 78, 148, 15, 0 },
    { data_020c4d38, 79, 149, 16, 0 },
    { data_020c4d48, 80, 150, 23, 0 },
    { data_020c4d68, 81, 151, 27, 0 },
    { data_020c4d88, 82, 152, 19, 0 },
    { data_020c4dc8, 83, 153, 21, 0 },
};

const char *Deck_GetFile(int id) {
    return data_020b52d0[id].deck;
}
char *Deck_GetName(int id) {
    return GameText_Get(0x8ca + data_020b52d0[id].name);
}
unsigned Deck_GetLevel(int id) {
    return data_020b52d0[id].level;
}
int Deck_GetDuelist(int id) {
    return Duelist_GetForPerson(data_020b52d0[id].person);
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
