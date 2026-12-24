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

extern s32 func_80003b60();
extern s32 func_80065b64();
extern s32 D_80033a4c;
extern s32 D_80033a54;
extern s32 D_80033a5c;
s32 func_80065e08(u8 *arg0, void **arg1) {
    s32 temp_a0;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0;
    temp_v0 = func_80003b60();
    *arg0 = 0xFF;
    temp_a0 = (*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18)));
    temp_s3 = temp_v0 & 0x7FF;
    if (temp_a0 & 0xFFFFF) {
        if (temp_a0 & 1) {
            var_s1 = func_80065b64(arg0, arg1, &D_80033a4c, 0, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x200) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xB, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x20) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 5, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x4000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xF, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 2) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 3, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x400) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 0xC, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 4) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0x81, -1, temp_s3) & 0xFF;
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 0x81, -1, temp_s3) & 0xFF;
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a5c, 0x81, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 8) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 4, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x10) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 6, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x40) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 7, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x80) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 0, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x100) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0x8A, -1, temp_s3) & 0xFF;
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 0xC9, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x800) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xC, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x1000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xD, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x2000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xE, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x8000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0x50, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x10000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 2, -1, temp_s3) & 0xFF;
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0xC, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x20000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0x11, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x40000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a4c, 0x12, -1, temp_s3) & 0xFF;
        }
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(*arg1) + (0x10)))) + (0x18))) & 0x80000) {
            var_s1 |= func_80065b64(arg0, arg1, &D_80033a54, 0x12, -1, temp_s3) & 0xFF;
        }
        return var_s1 > 0;
    }
    return 0;
}
