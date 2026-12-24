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

typedef struct { u8 pad0[0x2C]; u16 count; u8 pad2E[6]; void *layers[20]; u8 pad84[0x70]; void *pool; } Font_800799e0;
extern void func_80058cc0(void *, void *, u8);
extern Font_800799e0 *D_80094ff0[];
void func_800799e0(u32 arg0, u8 arg1) {
    Font_800799e0 *f = D_80094ff0[arg0 & 0xFFFF];
    u32 i;
    if (f->pool != NULL) {
        for (i = 0; i < f->count; i++) {
            func_80058cc0(f->pool, f->layers[i], arg1);
        }
    }
}
