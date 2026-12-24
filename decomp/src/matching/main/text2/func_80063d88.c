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
    u8 pad_0[0x2c];
    u8 f_0x2c;
} Unk80121710;

extern Unk80121710 D_80121710;
extern s32 D_8012b160;
extern void func_80007ff0(void *, s32, s32);
extern s32 func_80007654(s32);
extern u8 func_80006ec8(s32, s32, s32, void *, void *, s32);
extern void func_8000227c(s32);

void func_80063d88(s32 *arg0) {
    u8 buf[0x10];
    s32 msg;
    func_80007ff0(buf, 0, 0x10);
    while (1) {
        msg = func_80007654(*arg0);
        if (func_80006ec8(1, 0, 0, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
        if (func_80006ec8(1, 0, 1, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
        func_8000227c(msg);
    }
}
