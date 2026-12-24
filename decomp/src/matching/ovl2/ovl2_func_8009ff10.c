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
    u8 pad_0[0xB8];
    u16 f_0xB8;
    u8 pad_end[0x82];
} CutObj;

extern void func_80036498();
extern u16 func_800375e8();
extern s32 func_800390bc();
extern CutObj *ovl2_D_800a28e0;

void ovl2_func_8009ff10(u8 arg0) {
    u16 list = ovl2_D_800a28e0[arg0].f_0xB8;
    if (list != 0xFFFF) {
        u16 id = func_800375e8(ovl2_D_800a28e0[arg0].f_0xB8);
        if (id != 0xFFFF) {
            func_800390bc(id);
        }
        func_80036498(list);
        ovl2_D_800a28e0[arg0].f_0xB8 = 0xFFFF;
    }
}
