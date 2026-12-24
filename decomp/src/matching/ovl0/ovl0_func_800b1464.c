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

extern u8 D_801216e2;
extern s32 D_8012171c;
void ovl0_func_800b1464(void *arg0) {
    s8 var_v0;
    s8 var_v1;

    switch (D_801216e2) {
    case 2:
        var_v1 = 0;
        var_v0 = ((u32) D_8012171c >> 0xA) & 1;
        break;
    case 3:
        var_v1 = 0;
        var_v0 = 2;
        break;
    case 7:
        var_v1 = 1;
        var_v0 = ((u32) D_8012171c >> 0xE) & 1;
        break;
    case 9:
        var_v1 = 1;
        var_v0 = 2;
        break;
    case 5:
        var_v1 = 2;
        if (!(D_8012171c & 0x1000)) {
            var_v0 = ((D_8012171c & 0x2000) != 0) * 2;
        } else {
            var_v0 = 1;
        }
        break;
    case 8:
        var_v1 = 2;
        var_v0 = 2;
        break;
    case 4:
        var_v1 = 3;
        var_v0 = ((u32) D_8012171c >> 0xF) & 1;
        break;
    default:
        var_v1 = 0;
        var_v0 = 0;
        break;
    }
    (*(s8 *)((s8 *)(arg0) + (0xF7D))) = var_v1;
    (*(s8 *)((s8 *)(arg0) + (0xF7E))) = var_v0;
}
