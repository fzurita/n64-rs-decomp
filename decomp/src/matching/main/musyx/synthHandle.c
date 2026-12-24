#include "musyx_types.h"

extern s32 mix_tscale_num_w;
extern s32 mix_tscale_den_w;
extern u32 cached_block_stride;
extern void HandleVoices(void);

void synthHandle(void) {
    if (mix_tscale_num_w != 0) {
        cached_block_stride = (mix_tscale_num_w * 32000) / mix_tscale_den_w << 3;
        HandleVoices();
    }
}
