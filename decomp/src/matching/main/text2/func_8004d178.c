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

extern u8 func_800055a0(s32, s32, s32, s32, s32, u8 *);
extern s32 D_80092d74;
extern u16 *D_80092d78;
extern s32 D_801294f0;
extern s32 D_80129a50;
extern u8 D_80129a60[];
void func_8004d178(s32 arg0) {
    u16 off = D_80092d78[arg0];
    s32 len = D_80092d78[arg0 + 1] - off;
    u8 *p;
    u8 key;
    func_800055a0(D_801294f0, 0, D_80092d74, D_80129a50 + off, len, D_80129a60);
    p = D_80129a60;
    key = 0xF5;
    while (1) {
        u8 c = *p ^ key;
        key ^= c;
        if (c >= 'a' && c <= 'z') {
            c -= 0x20;
        }
        *p = c;
        if (c == 0) {
            break;
        }
        p++;
    }
}
