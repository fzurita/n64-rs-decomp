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
    void *rom[8];
    void *ram[8];
    u32 size[8];
    s32 count;
    void *bss;
    u32 bssSize;
} OvlLoad;

extern void func_80026140(void *, s32);
extern void func_8002cc30(void);
extern void osInvalDCache(void *, s32);
extern void func_80003ad0(OvlLoad *);

extern s32 D_8002e520;
extern u8 D_b0096ce0[];
extern u8 D_b00fdec0[];
extern u8 D_b0126660[];
extern u8 D_800960e0[];
extern u8 D_800fd2c0[];
extern u8 D_800be880[];
extern u8 D_800a1920[];
extern u8 D_80145d90[];
extern u8 D_000671e0[];
extern u8 D_00001b30[];
extern u8 D_000287a0[];
extern u8 D_00002f20[];
extern u8 D_0000b840[];
extern u8 D_000015b0[];

void func_800012d0(s32 ovl) {
    OvlLoad desc;
    if (ovl != D_8002e520) {
        switch (ovl) {
            case 0:
                desc.rom[0] = D_b0096ce0;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_000671e0;
                desc.count = 1;
                desc.bss = D_800fd2c0;
                desc.bssSize = (u32)D_00001b30;
                break;
            case 1:
                desc.rom[0] = D_b00fdec0;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_000287a0;
                desc.count = 1;
                desc.bss = D_800be880;
                desc.bssSize = (u32)D_00002f20;
                break;
            case 2:
                desc.rom[0] = D_b0126660;
                desc.ram[0] = D_800960e0;
                desc.size[0] = (u32)D_0000b840;
                desc.count = 1;
                desc.bss = D_800a1920;
                desc.bssSize = (u32)D_000015b0;
                break;
        }
        func_80026140(D_800960e0, D_80145d90 - D_800960e0);
        func_8002cc30();
        osInvalDCache(D_800960e0, D_80145d90 - D_800960e0);
        func_80003ad0(&desc);
        D_8002e520 = ovl;
    }
}
