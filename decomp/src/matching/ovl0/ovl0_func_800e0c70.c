/* @rodata_f32 0x447a0000=ovl0_D_80099bc4,ovl0_D_80099bcc 0x4f000000=ovl0_D_80099bc8,ovl0_D_80099bd0 */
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

typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; } SongSlot;
extern void func_8007dc6c(s32);
extern void sndSeqVolume(s32, u16, s32, s32);
extern void ovl0_func_800e09f4(s32);
extern s32 ovl0_D_800fdcd0;
extern s32 ovl0_D_800fdd30;
extern u8 ovl0_D_800fde50;
extern SongSlot ovl0_D_800fde60[8];
void ovl0_func_800e0c70(f32 arg0) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].f0 != -1) {
            ovl0_D_800fde60[i].f0 = -1;
            func_8007dc6c(ovl0_D_800fde60[i].f4);
        }
    }
    if (ovl0_D_800fde50 != 0) {
        func_8007dc6c(ovl0_D_800fdcd0);
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), ovl0_D_800fdd30, 1);
    } else {
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), ovl0_D_800fdcd0, 1);
    }
    ovl0_func_800e09f4(1);
}
