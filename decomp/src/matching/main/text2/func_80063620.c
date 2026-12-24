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
    u8 pad_0[6];
    u8 f_0x6[5];
} SaveSlot;

void func_80063620(SaveSlot *arg0, u8 *arg1) {
    u8 i;
    for (i = 0; i < 5; i++) {
        arg0->f_0x6[i] = 0;
    }
    for (i = 0; i < 19; i++) {
        arg0->f_0x6[i >> 2] |= (arg1[i] & 3) << ((i & 3) << 1);
    }
}
