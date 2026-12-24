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
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    s32 f08;
    s32 f0C;
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[0x1E];
    void *f34;
    void *f38;
    u8 pad3C[0xA];
    s16 f46;
    u8 pad48[5];
    u8 f4D;
    u8 pad4E[2];
    u8 *f50;
    u8 *f54;
    u8 pad58[0x77A];
    s16 f7D2;
    u8 pad7D4[4];
    void *f7D8;
    void *f7DC;
    void *f7E0;
    void *f7E4;
    s16 f7E8;
    s16 f7EA;
    s16 f7EC;
    s16 f7EE;
} JpegDec;

extern void func_8000227c(void *);
extern void c_memcpy(void *, void *, s32);
extern s32 ovl1_func_800a7a54(JpegDec *);
extern s32 ovl1_func_800a8a18(JpegDec *);

s32 ovl1_func_800a5bf0(JpegDec *arg0, void *arg1) {
    c_memcpy(arg0, arg1, 0x30);
    if ((arg0->f04 & 1) && ((arg0->f10 < -0x100) || (arg0->f10 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f04 & 2) && ((arg0->f12 < -0x100) || (arg0->f12 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f04 & 4) && ((arg0->f14 < -0x100) || (arg0->f14 > 0x100))) {
        return 0x12;
    }
    if ((arg0->f0C != 0) && (arg0->f0C != 4)) {
        return 0x12;
    }
    if ((arg0->f04 & 0x100) && ((arg0->f00 * arg0->f02) > 0x800)) {
        return 0x12;
    }
    if (arg0->f50 != NULL) {
        arg0->f50 -= 0x100;
        func_8000227c(arg0->f50);
    }
    if (arg0->f54 != NULL) {
        arg0->f54 -= 0x100;
        func_8000227c(arg0->f54);
    }
    ovl1_func_800a8a18(arg0);
    if (arg0->f7D8 != NULL) {
        func_8000227c(arg0->f7D8);
    }
    if (arg0->f7DC != NULL) {
        func_8000227c(arg0->f7DC);
    }
    if (arg0->f7E0 != NULL) {
        func_8000227c(arg0->f7E0);
    }
    if (arg0->f7E4 != NULL) {
        func_8000227c(arg0->f7E4);
    }
    ovl1_func_800a7a54(arg0);
    if ((arg0->f08 < 2) || (arg0->f08 > 5)) {
        return 0x16;
    }
    arg0->f46 = 0;
    arg0->f7EC = 0;
    arg0->f7EE = 0;
    arg0->f7D2 = 0;
    arg0->f7E8 = 0;
    arg0->f7EA = 0;
    arg0->f4D = 0;
    arg0->f34 = arg0->f38;
    return 0;
}
