/* @rodata_f32 0x41940000=ovl1_D_8009a144 */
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

extern void *func_800020c0(s32, s32);

typedef struct {
    u8 pad0[0x18];
    void *f18;
    void *f1C;
    void *arr[14];
    s32 f58;
    f32 f5C;
} Unk800bc158;

void ovl1_func_800bc158(Unk800bc158 *arg0) {
    u8 i;

    for (i = 0; i < 16; i++) {
        if (i >= 2) {
            arg0->arr[i - 2] = func_800020c0(0x80, 0);
        }
    }
    arg0->f18 = func_800020c0(0x1000, 0);
    arg0->f1C = func_800020c0(0x1000, 0);
    arg0->f58 = 0;
    arg0->f5C = 18.5f;
}
