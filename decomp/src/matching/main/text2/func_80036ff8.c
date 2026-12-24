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

typedef struct { u16 f0; u16 f2; u16 f4; } Iter_80036ff8;
typedef struct { void *ptr; u16 next; u16 unk6; } Ref_80036ff8;
extern Ref_80036ff8 *D_80121780;
u16 func_80036ff8(u16 arg0, Iter_80036ff8 *arg1) {
    while (arg0 != 0xFFFF) {
        if (D_80121780[arg0].ptr != NULL) {
            if (arg1 != NULL) {
                arg1->f0 = arg0;
                arg1->f2 = D_80121780[arg0].next;
                if (arg1->f2 != 0xFFFF) {
                    arg1->f4 = D_80121780[arg1->f2].next;
                } else {
                    arg1->f4 = 0xFFFF;
                }
            }
            return *(u16 *)((u8 *)D_80121780[arg0].ptr + 0x16);
        }
        arg0 = D_80121780[arg0].next;
    }
    return 0xFFFF;
}
