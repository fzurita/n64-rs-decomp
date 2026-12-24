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
    s16 f_0x0;
    u8 pad_2[0x12];
    u8 f_0x14;
    u8 pad_15[0x13];
} UnkSp10;

extern u16 D_8012b0c8[];
extern char D_800336e0[];
extern u8 *func_800592ac(char *);
extern void func_8004cc88(void *, void *);
extern u16 func_8001d284(UnkSp10 *, void *, s32);
extern void func_8000227c(void *);

void func_80060190(s32 arg0) {
    UnkSp10 sp10;
    u8 *buf;
    u8 *p;
    s32 i;
    if (D_8012b0c8[arg0] == 0xFFFF) {
        buf = func_800592ac(D_800336e0);
        while (1) {
            p = buf;
            for (i = 0; i < arg0; i++) {
                p = (u8 *)(((s32)(p + *(s32 *)p) + 7) & ~3);
            }
            func_8004cc88(p + 4, p + 4);
            *(u16 *)(p + 0x32) |= 0x2000;
            sp10.f_0x0 = 1;
            sp10.f_0x14 = 0;
            D_8012b0c8[arg0] = func_8001d284(&sp10, p + 4, 1);
            if (D_8012b0c8[9] == 0xFFFF) {
                arg0 = 9;
                continue;
            }
            if (D_8012b0c8[10] == 0xFFFF) {
                arg0 = 10;
                continue;
            }
            if (D_8012b0c8[11] == 0xFFFF) {
                arg0 = 11;
                continue;
            }
            if (D_8012b0c8[12] == 0xFFFF) {
                arg0 = 12;
                continue;
            }
            break;
        }
        func_8000227c(buf);
    }
}
