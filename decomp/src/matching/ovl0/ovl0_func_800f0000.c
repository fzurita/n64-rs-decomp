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
    u8 type;
    u8 pad1[9];
    u16 sounds[10];
    u8 pad1E[0x1F2];
    u8 f210;
    u8 pad211;
    u16 f212;
    u8 pad214[0x1C];
    u8 f230[0x44];
    u8 f274;
    u8 pad275[3];
} Sec278;
extern void func_8001ca04(u16);
extern void func_80036498(u16);
extern void func_800868bc(void *);
extern Sec278 ovl0_D_800fe620[2];
void ovl0_func_800f0000(void) {
    u32 i;
    for (i = 0; i < 10; i++) {
        func_8001ca04(ovl0_D_800fe620[0].sounds[i]);
    }
    for (i = 0; i < 2; i++) {
        if ((ovl0_D_800fe620[i].type == 3 || ovl0_D_800fe620[i].type == 8) && ovl0_D_800fe620[i].f210 != 0) {
            func_80036498(ovl0_D_800fe620[i].f212);
        }
        if (ovl0_D_800fe620[i].f274 != 0) {
            func_800868bc(ovl0_D_800fe620[i].f230);
        }
    }
}
