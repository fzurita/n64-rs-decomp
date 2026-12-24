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

typedef struct { s32 id; u8 unk4; u8 vis; u16 unk6; } Entry_80059118;
typedef struct { Entry_80059118 *arr; u16 count; } Pool_80059118;
extern void func_80058cc0(Pool_80059118 *, s32, u8);
extern void func_80058de4(Pool_80059118 *, s32);
void func_80059118(Pool_80059118 *arg0, s32 arg1, u8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->arr[i].id == arg1) {
            u8 vis = arg0->arr[i].vis;
            func_80058de4(arg0, arg1);
            func_80058cc0(arg0, arg1, arg2);
            for (i = 0; i < arg0->count; i++) {
                if (arg0->arr[i].id == arg1) {
                    arg0->arr[i].vis = vis;
                    return;
                }
            }
            return;
        }
    }
}
