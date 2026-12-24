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

typedef struct { u16 flags; u8 pad[0xF2]; u16 list; } Target_8004a3b0;
typedef struct { u32 f0; Target_8004a3b0 *target; u8 pad[0x13C]; } Cam_8004a3b0;
typedef struct { u8 pad0[8]; u8 pos[0xB0]; u16 craft; u8 padBA[0x112]; s32 f1CC; u8 pad1D0[0xD0]; } Player_8004a3b0;
extern void func_80036498(u16);
extern void func_80048540(void *, s32, void *, f32, s32);
extern void *D_80092c68[];
extern Player_8004a3b0 D_80128988[];
extern Cam_8004a3b0 D_801298e8[];
void func_8004a3b0(s32 arg0) {
    Target_8004a3b0 *t;
    D_801298e8[arg0].target->flags &= 0xFFFE;
    t = D_801298e8[arg0].target;
    if (t->list != 0xFFFF) {
        func_80036498(t->list);
        t->list = 0xFFFF;
    }
    func_80048540(D_80092c68[D_80128988[arg0].craft], arg0, &D_80128988[arg0].pos, 0.046875f, D_80128988[arg0].f1CC);
}
