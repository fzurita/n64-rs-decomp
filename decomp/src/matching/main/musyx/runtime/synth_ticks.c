#include "musyx_types.h"

extern s32 D_80138f0c;

u32 synthTicks2Samples(u32 a0) {
    return (u32)(((f32)a0 * 4096.0f) / (f32)D_80138f0c);
}
