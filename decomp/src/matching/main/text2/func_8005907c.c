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
    s32 f_0x0;
    u8 f_0x4;
    u8 f_0x5;
    u8 pad_6[2];
} UnkEntry;

typedef struct {
    UnkEntry *entries;
    u16 count;
} UnkTable;

u8 func_8005907c(UnkTable *arg0, s32 arg1) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->entries[i].f_0x0 == arg1) {
            return arg0->entries[i].f_0x5;
        }
    }
    return 0;
}
