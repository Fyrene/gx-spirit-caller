/* Only the upstream audio PRNG uses these words. Never share gameplay RNG state. */
#include "game/sound_state.h"
SoundState gSound;
/* The archive is resident, so there is no loader in flight. */
unsigned short gSoundLoadState, gSoundLoadState_IsBusy;
