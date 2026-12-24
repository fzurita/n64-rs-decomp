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

extern void func_8000227c(void *);
extern u16 func_8001d284(void *, void *, s32);
extern s32 func_8004cc88(void *, void *);
extern void *func_800592ac(void *);
extern s32 ovl1_D_800967dc;
extern u16 D_8012b0c8[];

typedef struct {
    s16 f00;
    u8 pad[0x22];
} UnkSp10;

void ovl1_func_8009fa68(void) {
    UnkSp10 sp10;
    s32 *temp_s0;
    s32 *temp_s4;
    s32 *var_s1;
    s32 i;
    s32 j;

    temp_s4 = (s32 *)func_800592ac(&ovl1_D_800967dc);
    for (i = 0; i < 14; i++) {
        var_s1 = temp_s4;
        for (j = 0; j < i; j++) {
            var_s1 = (s32 *)(((s32)((u8 *)var_s1 + *var_s1) + 7) & ~3);
        }
        temp_s0 = var_s1 + 1;
        func_8004cc88(temp_s0, temp_s0);
        (*(u16 *)((s8 *)var_s1 + 0x32)) |= 0x2000;
        sp10.f00 = 1;
        D_8012b0c8[i] = func_8001d284(&sp10, temp_s0, 1);
    }
    func_8000227c(temp_s4);
}
