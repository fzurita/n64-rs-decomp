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

extern u16 **D_8011aafc;

s32 func_8001d13c(u16 arg0, u8 *arg1, u8 arg2, u8 arg3, u8 arg4) {
    u16 *base = D_8011aafc[arg0] + arg2;
    s32 i;

    if (arg4 != 0) {
        for (i = 0; i < arg3; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *arg1++ = (r << 3) | (r >> 2);
            *arg1++ = (g << 3) | (g >> 2);
            *arg1++ = (b << 3) | (b >> 2);
            *arg1++ = (base[i] & 1) ? 0xFF : 0;
        }
    } else {
        for (i = 0; i < arg3; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *arg1++ = (r << 3) | (r >> 2);
            *arg1++ = (g << 3) | (g >> 2);
            *arg1++ = (b << 3) | (b >> 2);
        }
    }
    return 1;
}
