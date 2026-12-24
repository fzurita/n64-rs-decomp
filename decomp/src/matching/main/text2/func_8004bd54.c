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
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
} Entry8;

extern s16 func_80003b60(void);

void func_8004bd54(Entry8 *arg0, Entry8 *arg1, u16 arg2) {
    s32 mod = arg2;
    Entry8 *src = arg1;
    Entry8 *dst = arg0;
    u16 cur = src->unk4;

    do {
        src++;
        dst->unk4 = cur - (func_80003b60() % mod);
        cur = src->unk4;
        dst++;
    } while ((src->unk4 - arg1->unk4) < 0x10);
}
