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
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Info_800fdcd0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s8 unkC;
    u8 pad[3];
} Entry_800fde60;

extern Info_800fdcd0 ovl0_D_800fdcd0;
extern Entry_800fde60 ovl0_D_800fde60[8];

void ovl0_func_800dec10(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 cur = ovl0_D_800fde60[i].unk0;
        if (cur == ((ovl0_D_800fdcd0.unk4 << 16) | ovl0_D_800fdcd0.unk6)) {
            if (((u32)&ovl0_D_800fde60[i] << 1) & 1U) {
                do { arg0 = cur; } while (0);
            }
            ovl0_D_800fde60[i].unk4 = ovl0_D_800fdcd0.unk0;
            ovl0_D_800fde60[i].unkC = arg0;
            ovl0_D_800fde60[i].unk8 = 0;
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].unk0 == -1) {
            ovl0_D_800fde60[i].unk0 = (ovl0_D_800fdcd0.unk4 << 16) | ovl0_D_800fdcd0.unk6;
            ovl0_D_800fde60[i].unk4 = ovl0_D_800fdcd0.unk0;
            ovl0_D_800fde60[i].unkC = arg0;
            ovl0_D_800fde60[i].unk8 = 0;
            return;
        }
    }
}