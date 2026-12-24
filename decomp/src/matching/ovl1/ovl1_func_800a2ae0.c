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

extern s32 sprintf(char *, void *, ...);
extern s32 func_8002bca0(const char *);
extern void *func_8004d09c(s32);
extern void *func_80079a70(s32, void *, s32, s32, s32);
extern void func_80079bc8(s32, s32, void *);
extern u32 ovl1_func_800bd158(u8);
extern s32 ovl1_D_80096b74;
extern s32 ovl1_D_80096b78;
extern s32 ovl1_D_80096b80;
extern s32 ovl1_D_800bda34;
extern s32 D_8012171c;

void ovl1_func_800a2ae0(u8 arg0) {
    char buf[256];
    u8 i;
    s32 cnt = 0;
    u32 mask = ovl1_func_800bd158(arg0) & ~0x100;
    u16 y;

    for (i = 0; i < 9; i++) {
        if (mask & (1 << i)) {
            cnt++;
        }
    }
    sprintf(buf, &ovl1_D_80096b78, func_8004d09c(0x5C), (D_8012171c & 0x200) ? func_8004d09c(0x5F) : &ovl1_D_80096b74);
    sprintf(buf + func_8002bca0(buf), &ovl1_D_80096b80, func_8004d09c(0x61), func_8004d09c(0x5E));
    sprintf(buf + func_8002bca0(buf), &ovl1_D_80096b78, (D_8012171c & 0x10000) ? func_8004d09c(0x5F) : &ovl1_D_80096b74, func_8004d09c(0x60));
    y = 0xFFD0;
    if (cnt == 1) {
        y = 0xFFFD;
    }
    func_80079a70(2, buf, 1, -0x100, (s16)y);
    func_80079bc8(2, 1, &ovl1_D_800bda34);
}
