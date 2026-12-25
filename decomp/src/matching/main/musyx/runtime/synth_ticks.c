#include "musyx_types.h"

extern s32 mix_tscale_den_raw;

u32 synthTicks2Samples(u32 a0) {
    return (u32)(((f32)a0 * 4096.0f) / (f32)mix_tscale_den_raw);
}
