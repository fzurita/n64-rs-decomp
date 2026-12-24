#include "musyx_types.h"

u16 hwScaleSemitone(u16 val) {
    return (u16)(u32)((f32)val * 1.059463143f);
}
