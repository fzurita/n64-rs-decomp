#include "musyx_types.h"
typedef struct SynthInfoRS {
    u32 mixFrq; u8 initialized; u8 studioNum; u8 pad_06[0x100]; u8 name[32];
} SynthInfoRS;
extern u8 D_801352bd;
extern void func_8007e670(u16, u32);
extern void func_8007e8f0(u16, u32, u8);
extern u32 D_801352d8;
extern u32 D_801352e4;
extern u32 D_801352e0;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern void func_80080604(void);
extern u16 D_80135310;
extern u32 D_80135344;
extern u32 D_80135348;
extern u32 D_8013528c;
extern u32 D_80135288;
extern u32 D_80138f08;
extern SynthInfoRS D_801387b8;
extern const u8 D_80034e88[];

static __inline__ void hwInitStudio_rs(u32 mixFrq, u16 rate) {
    if (rate != 0) {
        u32 n = (mixFrq * rate) / 1000;
        D_801352d8 = 0;
        n = (n / 192) * 192 + 192;
        D_801352e4 = n;
        { void *p = SAL_MALLOC(msx_hw_hooks, n * 2, 0); D_801352e0 = (u32)p; }
    } else {
        D_801352e0 = 0;
    }
}
void func_80080ae4(u32 *frq, u16 numVoices, u16 rate, u8 mode) {
    u8 i;
    f32 t;
    if (numVoices > 0x20) {
        numVoices = 0x20;
    }
    D_801352bd = 0;
    func_8007e670(numVoices, *frq);
    func_8007e8f0(numVoices, *frq, mode);
    hwInitStudio_rs(*frq, rate);
    D_80135310 = 0xFFFF;
    D_80135344 = 0;
    D_80135348 = 0;
    SAL_REGISTER_MIXER(msx_hw_hooks.pad_04[1], func_80080604);
    t = (f32)*frq / 60.0f;
    D_8013528c = (u32)(t / 192.0f + 0.5f);
    D_80135288 = D_8013528c;
    D_80138f08 = D_80135288 * 192;
    D_801387b8.mixFrq = *frq;
    D_801387b8.studioNum = 0x10;
    D_801387b8.initialized = 1;
    i = 0;
    while (D_80034e88[i] != 0) {
        D_801387b8.name[i] = D_80034e88[i];
        i++;
    }
    D_801387b8.name[i] = 0;
}
