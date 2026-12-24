#include "bfn_constants.h"
#include "musyx_types.h"

/* --- member 0 (head): salCalcVolume --- */
/* @rodata_f64 0x41f0000000000000=kRodata_hw_vol_pan_span_gains_calc_two32_f64,kSalCalcVolume_TwoPow32A,kSalCalcVolume_TwoPow32B,kSalCalcVolume_TwoPow32C,kSalCalcVolume_TwoPow32D,kSalCalcVolume_TwoPow32E */
/* @rodata_f32 0x37800000=kRodata_hw_vol_pan_span_gains_calc_1p52588eneg_05_f32,kRodata_hw_vol_pan_span_gains_calc_1p52588eneg_05_f32_b 0x3f800000=kSalCalcVolume_UnityGain,kRodata_hw_vol_pan_span_gains_calc_one_f32 0x34800000=kSalCalcVolume_InvTwoPow22 0x3f3538ef=kSalCalcVolume_SurroundAtten,kRodata_hw_vol_pan_span_gains_calc_0p7079_f32 0xbf3538ef=kRodata_hw_vol_pan_span_gains_calc_neg_0p7079_f32 0x46fffe00=kRodata_hw_vol_pan_span_gains_calc_32767_f32,kRodata_hw_vol_pan_span_gains_calc_32767_f32_b */


extern f32 msx_hw_pitch_tab[];

extern f32 audio_pan_gain_lookup_table[];

extern f32 snd_pitch_float_table[];

extern f32 snd_pitch_float_table_first[];

extern s32 mix_tscale_den_w;

extern f64 kHwTruncF64_TwoPow31;

extern f64 kHwTruncF64_TwoPow32;
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()

extern __inline__ f32 lookup_vol(u32 v);

void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);

u32 sndGetPitch(u32 a0, u32 a1);

u16 hwScaleSemitone(u16 val);

f32 hwPitchLookup(u32 x);




/* --- member 4: hwTruncF64 --- */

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
