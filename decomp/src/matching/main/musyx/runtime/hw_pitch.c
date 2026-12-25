/* Merged Pure-C TU: main/musyx/runtime/hw_pitch (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "bfn_constants.h"

extern f32 msx_hw_pitch_tab[];
extern f32 audio_pan_gain_lookup_table[];
extern f32 snd_pitch_float_table[];
extern f32 snd_pitch_float_table_first[];
extern s32 mix_tscale_den_raw;
extern f32 msx_hw_pitch_tab[];
extern f32 audio_pan_gain_lookup_table[];
extern f32 snd_pitch_float_table[];
extern f32 snd_pitch_float_table_first[];
extern s32 mix_tscale_den_w;
extern f64 kHwTruncF64_TwoPow31;
extern f64 kHwTruncF64_TwoPow32;

extern __inline__ f32 lookup_vol(u32 v);
void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);
f32 hwPitchLookup(u32 x);

void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux) {
    f32 v;
    f32 t;
    f32 v0;
    f32 v1;
    u32 hi;

    if (vol > 0x7F0000) {
        vol = 0x7F0000;
    }
    hi = vol >> 16;
    t = (f32)(vol & 0xFFFF) * 0.0000152587890625f;
    v = (1.0f - t) * msx_hw_pitch_tab[hi] + t * msx_hw_pitch_tab[hi + 1];

    hi = span >> 22;
    t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
    v0 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
    *outS = (s16)(s32)((v * v0) * 0.7078999876976013f * 32767.0f);

    span = 0x800000 - span;
    if (span > 0x7FFFFF) {
        span = 0x7F0000;
    }
    hi = span >> 22;
    t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
    v1 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
    v = v * v1;

    if (pan == 0x800000) {
        *outL = (s16)(s32)(v * 0.7078999876976013f * 32767.0f);
        *outR = (s16)(s32)(v * -0.7078999876976013f * 32767.0f);
    } else {
        hi = pan >> 22;
        t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
        v0 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
        *outL = (s16)(s32)((v * v0) * 32767.0f);

        pan = 0x800000 - pan;
        if (pan > 0x7FFFFF) {
            pan = 0x7F0000;
        }
        hi = pan >> 22;
        t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
        v1 = (1.0f - t) * audio_pan_gain_lookup_table[hi] + t * audio_pan_gain_lookup_table[hi + 1];
        *outR = (s16)(s32)((v * v1) * 32767.0f);
    }

    if (auxVol > 0x7F0000) {
        auxVol = 0x7F0000;
    }
    hi = auxVol >> 16;
    t = (f32)(auxVol & 0xFFFF) * 0.0000152587890625f;
    v = (1.0f - t) * msx_hw_pitch_tab[hi] + t * msx_hw_pitch_tab[hi + 1];
    *outAux = (s16)(s32)(v * 0.7078999876976013f * 32767.0f);
}

u32 sndGetPitch(u32 a0, u32 a1) {
    u32 hi;
    f32 f;

    if (a1 == 0xFFFFFFFF) {
        a1 = 0x40005622;
    }
    a0 &= 0xFF;
    hi = a1 >> 24;
    if (a0 != hi) {
        f = (f32)(a1 & 0xFFFFFF);
        if (a0 > hi) {
            f *= snd_pitch_float_table[a0 - hi];
        } else {
            f *= snd_pitch_float_table_first[hi - a0];
        }
    } else {
        f = (f32)(a1 & 0xFFFFFF);
    }
    return (u32)((f * 4096.0f) / (f32)mix_tscale_den_raw);
}

u16 hwScaleSemitone(u16 val) {
    return (u16)(u32)((f32)val * 1.059463143f);
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
f64 hwTruncF64(f64 xVal) {
    f64 floorVal;
    s32 magicInt;

    if (!(xVal >= kHwTruncF64_TwoPow31)) {
        magicInt = (s32) xVal;
    } else {
        magicInt = (s32) (xVal - kHwTruncF64_TwoPow31) | 0x80000000;
    }
    floorVal = (f64) magicInt;
    if (magicInt < 0) {
        floorVal += kHwTruncF64_TwoPow32;
    }
    return floorVal;
}
