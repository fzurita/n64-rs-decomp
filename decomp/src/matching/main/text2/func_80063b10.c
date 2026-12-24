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
    u8 pad_0[0x14];
    u8 f_0x14;
    u8 f_0x15;
} Unk80121710;
extern Unk80121710 D_80121710;

void func_80063b10(void) {
    D_80121710.f_0x14 = (D_80121710.f_0x14 + 1) % 6;
    if (D_80121710.f_0x14 == 5) {
        if (D_80121710.f_0x15 < 4) {
            D_80121710.f_0x15++;
            D_80121710.f_0x14 = 0;
        } else {
            D_80121710.f_0x15 = 0;
        }
    }
}
