/* @rodata_f64 0x3f847ae147ae147c=ovl0_D_800961a0 */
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

typedef struct { u8 pad[0x3C]; u8 **f3C; } World_801281a8;
extern void func_8005a3a0(void *, s32);
extern World_801281a8 *D_801281a8;
s32 ovl0_func_8009b9b0(u8 *arg0, f32 arg1, u16 *arg2) {
    u16 *p = arg2;
    if (*p != 0xFFFF) {
        f32 px = *(f32 *)(arg0 + 0) + *(f32 *)(arg0 + 0x24) * arg1;
        f32 py = *(f32 *)(arg0 + 4) + *(f32 *)(arg0 + 0x28) * arg1;
        f32 pz = *(f32 *)(arg0 + 8) + *(f32 *)(arg0 + 0x2C) * arg1;
        u8 **arr = D_801281a8->f3C;
        while (*p != 0xFFFF) {
            u16 v = *p;
            u8 *obj = arr[v & 0xFFF];
            f32 dist2;
            f32 rad, rad2;
            if (v & 0x4000) {
                f32 d2, t;
                dist2 = px - *(f32 *)(obj + 0x10);
                d2 = dist2 * dist2;
                t = pz - *(f32 *)(obj + 0x18);
                dist2 = d2 + t * t;
            } else {
                f32 d2, t;
                dist2 = px - *(f32 *)(obj + 0x10);
                d2 = dist2 * dist2;
                t = py - *(f32 *)(obj + 0x14);
                d2 += t * t;
                t = pz - *(f32 *)(obj + 0x18);
                dist2 = d2 + t * t;
            }
            rad = *(f32 *)(obj + 0x1C);
            rad2 = rad * rad;
            if (v & 0x8000) {
                if (dist2 > (f32)(rad2 + 0.010000000000000002)) {
                    s32 type;
                    *p = v & 0x7FFF;
                    type = *(u16 *)obj;
                    if (type <= 0x19) {
                        if (type >= 0x18) {
                            func_8005a3a0(obj, 0);
                        }
                    }
                }
            } else if (dist2 < rad2) {
                s32 type;
                *p = v | 0x8000;
                type = *(u16 *)obj;
                if (type <= 0x19) {
                    if (type >= 0x18) {
                        func_8005a3a0(obj, 1);
                    }
                }
            }
            p++;
        }
    }
    do { return 0; } while (0);
}
