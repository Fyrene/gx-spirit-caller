/* Each EUR entry defines its own local record tags. Keep the same
 * external reaction storage and use the original insertion in both. */
#define Ov002_QueuePackedEffect eur_insert
#define Ov002_QueueEffectForEvent eur_primary
#include "../../src/overlay002/Ov002_QueueEffectForEvent.c"
