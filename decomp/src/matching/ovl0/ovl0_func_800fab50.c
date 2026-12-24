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

extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9004(void);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b9150(void *);
extern s32 ovl0_func_800b942c(void *);
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800facbc();
extern void ovl0_func_800face0();
extern s32 ovl0_D_8009ad50;
extern s32 ovl0_D_8009ad60;
extern s32 ovl0_D_8009ad6c;
extern s32 ovl0_D_800fedd4;
extern s32 ovl0_D_800feddc;
s32 ovl0_func_800fab50(void) {
    s32 temp_v0;

    if ((ovl0_func_800b942c(&ovl0_D_8009ad50) < 0x41) && (ovl0_D_800fedd4 == 0)) {
        ovl0_func_800b9004();
        ovl0_D_800fedd4 = 1;
        ovl0_func_800b9150(&ovl0_D_8009ad60);
        ovl0_func_800b95e8(0x11, 0.0f);
        ovl0_func_800b95e8(6, 0.0f);
        ovl0_func_800b9130(&ovl0_func_800facbc, 5.0f);
    }
    temp_v0 = ovl0_func_800b8e68(7);
    if ((temp_v0 == 1) && (ovl0_D_800fedd4 == 0)) {
        ovl0_func_800b9004();
        ovl0_D_800fedd4 = temp_v0;
        ovl0_func_800b9150(&ovl0_D_8009ad60);
        ovl0_func_800b95e8(0x11, 0.0f);
        ovl0_func_800b95e8(6, 0.0f);
        ovl0_func_800b9130(&ovl0_func_800face0, 5.0f);
    }
    if ((ovl0_func_800b8ee8(4) == 8) && (ovl0_D_800feddc == 0)) {
        ovl0_func_800b9038();
        ovl0_func_800b9150(&ovl0_D_8009ad6c);
        ovl0_func_800b95e8(0x2BE, 0.0f);
        ovl0_func_800b95e8(0x2BF, 1.0f);
        ovl0_func_800b8f7c(3);
        ovl0_func_800b9664(7);
        ovl0_D_800feddc = 1;
    }
    return 0;
}
