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
    u8 pad[0x27];
    s8 f27;
} Unk8009fb48Item;

typedef struct {
    u8 pad[8];
    Unk8009fb48Item *items;
    u32 count;
} Unk8009fb48;

void ovl1_func_8009fb48(Unk8009fb48 *arg0, s8 arg1) {
    Unk8009fb48Item *p = arg0->items;
    u32 i = 0;

    while (i < arg0->count) {
        p->f27 = arg1;
        p++;
        i++;
    }
}
