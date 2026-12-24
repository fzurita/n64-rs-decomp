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
    u8 pad[0x30];
    u8 *locators;
} ModelDef;

typedef struct {
    ModelDef *def;
} ModelInst;

s32 ovl2_func_800a02b0(ModelInst *model, const u8 *name, s32 flag) {
    const u8 *rec = model->def->locators;

    while (*rec != 0) {
        s32 i = 0;
        while (i < 6) {
            if (rec[i] != name[i]) {
                goto next;
            }
            if (rec[i] == 0) {
                break;
            }
            i++;
        }
        if (rec[i] == name[i] && rec[i] == 0) {
            return flag < (s32)rec[7];
        }
next:
        rec = rec + (u32)rec[7] * 0x24 + 8;
    }
    return 0;
}
