#include "musyx_types.h"

typedef u8 (*HW_STRM_CB_RS)(s16 *, u32, s16 *, u32, u32);

typedef struct SAMPLE_INFO_RS {
    u32 info;
    u32 addr;
    u32 offset;
    u32 length;
    u32 loop;
    u32 loopLength;
    u8 compType;
    u8 pad[7];
} SAMPLE_INFO_RS;

extern u8 D_80095660;
extern HW_STREAM_VOICE_N64 msx_strm_voices[32];
extern s32 D_80138f0c;
extern void func_80081380(void);
extern void func_800813c8(void);
extern s32 func_8008a6f0(u8);
extern void func_800811f4(s32, SAMPLE_INFO_RS *, u8);
extern void func_800816c4(s32, u16);
extern void func_80081724(s32, u32, u32, u32, u32);
extern void func_80081640(s32);

s32 sndStreamAlloc(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, HW_STRM_CB_RS cb, u32 user) {
    s32 v;
    SAMPLE_INFO_RS smp;

    if (D_80095660) {
        func_80081380();
        if ((v = func_8008a6f0(prio)) != -1) {
            msx_strm_voices[v].buf = (u32)buf;
            msx_strm_voices[v].len = len;
            msx_strm_voices[v].cb = (F5Ptr32)(u32)cb;
            msx_strm_voices[v].active = 1;
            msx_strm_voices[v].lastPos = 0;
            msx_strm_voices[v].user = user;
            smp.info = frq | 0x400000;
            smp.addr = (u32)buf;
            smp.offset = 0;
            smp.length = len;
            smp.loop = 0;
            smp.loopLength = len;
            smp.compType = 0;
            func_800811f4(v, &smp, 1);
            func_800816c4(v, (u16)(u32)(((f32)frq / (f32)D_80138f0c) * 4096.0f));
            func_80081724(v, vol << 16, pan << 16, span << 16, fx << 16);
            func_80081640(v);
        }
        func_800813c8();
        return v;
    }
    return -1;
}
