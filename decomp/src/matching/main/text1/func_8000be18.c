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
    u8 pad0[0x80];
    s32 unk80;
    u32 unk84;
} StructC430;

typedef struct {
    s32 unk0;
    u8 *unk4;
} Struct0498;

typedef struct {
    u8 pad0[0x1000];
    u8 buf[0x400];
} Struct04A0;

extern Struct0498 D_80100498;
extern Struct04A0 D_801004a0;
extern s32 D_80105f70;
extern s32 D_80105f94;
extern s32 D_80105fa0;
extern u8 D_8010c044;
extern StructC430 D_8010c430;

s32 *func_8000be18(void) {
    u32 i;

    D_8010c044++;
    if (D_8010c044 == 0) {
        D_8010c044 = 1;
    }
    for (i = 0; i < D_8010c430.unk84; i++) {
        D_80100498.unk4[D_80105f70++] = 0;
        if (D_80105f70 == D_8010c430.unk80) {
            D_80105f70 = 0;
        }
        D_801004a0.buf[D_80105f94++] = 0;
        if (D_80105f94 == 0x400) {
            D_80105f94 = 0;
        }
    }
    return &D_80105fa0;
}
