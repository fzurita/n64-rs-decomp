/* @rodata_f32 0x43800000=D_80031e6c 0x4f000000=D_80031e70 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 unk0;
    s8 unk2;
    s8 unk3;
    u16 flags;
    u16 rate;
    u16 accum;
} AnimSlot;

extern u16 func_8001cda4(s32);
extern u16 func_8001d794(u16);
extern AnimSlot D_80128860[8];

u16 func_8004c47c(s32 arg0, s8 arg1, s8 arg2, f32 arg3, u16 arg4) {
    s32 i;
    AnimSlot *slot;

    for (i = 0, slot = D_80128860; i < 8; i++, slot++) {
        if (slot->flags == 0) {
            u16 tex = func_8001cda4(arg0);
            if (tex != 0xFFFF) {
                u16 h = func_8001d794(tex);
                if (h != 0xFFFF) {
                    slot->unk0 = h;
                    slot->unk2 = arg1;
                    slot->unk3 = arg2;
                    slot->rate = (u32)(arg3 * 256.0f);
                    slot->accum = 0;
                    slot->flags = arg4;
                    return i;
                }
            }
        }
    }
    return 0xFFFF;
}
