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

typedef struct { s32 id; u8 unk4; s8 unk5; u16 unk6; } Entry_800590cc;
typedef struct { Entry_800590cc *arr; u16 count; } List_800590cc;
void func_800590cc(List_800590cc *arg0, s32 arg1, s8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->arr[i].id == arg1) {
            arg0->arr[i].unk5 = arg2;
            return;
        }
    }
}
